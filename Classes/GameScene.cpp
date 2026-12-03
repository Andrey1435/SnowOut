#include "GameScene.h"
#include "Background.h"
#include "Campfire.h"
#include "CameraController.h"
#include "Config.h"
#include "DebugTools.h"
#include "LevelBuilder.h"
#include "HUD.h"
#include "InputController.h"
#include "IceWall.h"
#include <algorithm>
#include "MainMenuScene.h"
#include "Player.h"
#include "Pickup.h"
#include "PlayerAnimations.h"
#include "SnowEffect.h"
#include "Strings.h"
#include "Vehicle.h"

USING_NS_CC;

static constexpr const char* RESPAWN_KEY = "respawn";

static void pauseSubtree(Node* node, bool paused)
{
    if (paused) node->pause();
    else node->resume();
    for (auto child : node->getChildren()) pauseSubtree(child, paused);
}

Scene* GameScene::createScene(const SaveData& save)
{
    auto scene = new GameScene();
    if (scene->init(save))
    {
        scene->autorelease();
        return scene;
    }
    delete scene;
    return nullptr;
}

GameScene::~GameScene()
{
    CC_SAFE_RELEASE(_input);
    delete _camera;
    delete _level;
}

bool GameScene::init(const SaveData& save)
{
    if (!Scene::initWithPhysics()) return false;

    getPhysicsWorld()->setGravity(Vec2(0, Config::GRAVITY));

    _world = Node::create();
    addChild(_world);

    _level = new LevelContext();
    _level->world = _world;
    LevelBuilder::build(*_level, save);

    if (save.exists)
    {
        if (save.checkpoint == Config::DRIVING_CHECKPOINT) _activeCheckpoint = save.checkpoint;
        else if (auto campfire = _level->getCheckpoint(save.checkpoint))
        {
            _activeCheckpoint = campfire->getIndex();
            campfire->activate();
        }
    }
    _camera = new CameraController(getDefaultCamera());
    _camera->setBounds(_level->worldBounds);

    PlayerAnimations::preload();
    _player = Player::create();
    if (!_player) return false;
    _player->respawnAt(checkpointPosition());
    if (save.exists) _player->setGear(save.hasAxe, save.hasCrampons);
    _world->addChild(_player);
    _camera->setTarget(_player);
    _camera->snapTo();

    _background = Background::create();
    addChild(_background, -100);

    _snow = SnowEffect::create();
    addChild(_snow, 50);

    _hud = HUD::create();
    addChild(_hud, Config::HUD_Z);
    _hud->onPause = [this]() { setPaused(true); };
    _hud->onResume = [this]() { setPaused(false); };
    _hud->onRestart = [this]() { onRestartPressed(); };
    _hud->onMainMenu = []() {
        Director::getInstance()->replaceScene(MainMenuScene::createScene());
    };
    _level->onDeathZoneTouched = [this]() { killPlayer(); };
    _level->onCampfireTouched = [this](Campfire* campfire) { onCheckpointTouched(campfire); };
    _level->onPickupTouched = [this](Pickup* pickup) { onPickupTouched(pickup); };
    _player->onLanded = [this](float fallHeight) {
        if (fallHeight > Config::SAFE_FALL_HEIGHT)
            _player->takeDamage((fallHeight - Config::SAFE_FALL_HEIGHT) * Config::FALL_DAMAGE_PER_PX);
    };
    _player->onDied = [this]() {
        _hud->setHealth(_player->healthRatio());
        _world->scheduleOnce([this](float) { respawn(); }, Config::RESPAWN_DELAY, RESPAWN_KEY);
    };

    _input = new InputController();
    _input->attach(this);

#if COCOS2D_DEBUG > 0
    _debug = DebugTools::create(this, _camera, _level->worldBounds, _input, _player);
    _debug->onStartDriving = [this]() { startDrivingAtRoadStart(); };
    addChild(_debug);
#endif

    if (_activeCheckpoint == Config::DRIVING_CHECKPOINT) startDrivingAtRoadStart();
    _hud->updateView(_camera->getViewOrigin());
    updateView(true);
    scheduleUpdate();
    return true;
}

void GameScene::update(float dt)
{
    if (_input->wasPressed(Key::Pause) && !_hud->cancelConfirmation() && !_hud->closeHint())
        setPaused(!_paused);

#if COCOS2D_DEBUG > 0
    if (_input->wasPressed(Key::DebugHint))
    {
        if (!_hud->closeHint() && !_paused)
            _hud->openHint(Str::HINT_PAUSE);
    }
#endif

    if (!_paused)
    {
#if COCOS2D_DEBUG > 0
        _debug->update(dt);
#endif
        if (_mode == GameMode::Driving)
        {
            _vehicle->update(dt);
            if (_vehicle->getPositionX() > _level->roadEndX)
            {
                _vehicle->setPositionX(_level->roadEndX);
                _vehicle->stop();
            }
        }
        else if (!_player->isDead())
        {
            const auto climbWall = _level->findClimbWall(_player->getBodyRect());
            _player->updateMovement(dt, *_input, *getPhysicsWorld(), climbWall);
            if (!_player->isDead()) _level->updateTriggers(_player->getBodyRect(), dt);
            _hud->setHealth(_player->healthRatio());
            _hud->setEnergy(_player->energyRatio());
        }
        updateWallInteraction();
        _camera->update(dt);
        updateView(false);
        _hud->updateView(_camera->getViewOrigin());
    }
    _input->endFrame();
}

void GameScene::updateWallInteraction()
{
    IceWall* nearest = nullptr;
    bool nearClimbWall = false;
    if (_mode == GameMode::OnFoot && !_player->isDead())
    {
        const auto player = _player->getBodyRect();
        nearClimbWall = _player->isClimbing() || _level->findClimbWall(player);
        float closest = Config::INTERACT_DISTANCE * Config::INTERACT_DISTANCE;
        for (auto wall : _level->iceWalls)
        {
            if (wall->isClimbable() || wall->isBroken()) continue;

            const auto bounds = wall->getWorldRect();
            const float dx = std::max({0.0f, bounds.getMinX() - player.getMaxX(),
                                       player.getMinX() - bounds.getMaxX()});
            const float dy = std::max({0.0f, bounds.getMinY() - player.getMaxY(),
                                       player.getMinY() - bounds.getMaxY()});
            const float distance = dx * dx + dy * dy;
            if (distance <= closest)
            {
                closest = distance;
                nearest = wall;
            }
        }
    }

    if (nearest && _player->hasAxe() && _input->wasPressed(Key::Action))
    {
        nearest->breakWall();
        nearest = nullptr;
    }

    if (nearClimbWall)
        _hud->setPrompt(_player->hasCrampons() ? Str::HINT_CLIMB : Str::HINT_NEED_CRAMPONS);
    else
        _hud->setPrompt(nearest ? (_player->hasAxe() ? Str::HINT_BREAK_WALL : Str::HINT_NEED_AXE) : "");
}

void GameScene::updateView(bool instant)
{
    Vec2 viewOrigin = _camera->getViewOrigin();
    Vec2 viewCenter = viewOrigin + Vec2(Config::DESIGN_W / 2, Config::DESIGN_H / 2);

    _currentZone = _level->zoneAt(viewCenter);
    _background->setZone(_currentZone, instant);
    _background->updateView(viewOrigin);
    _snow->updateView(viewOrigin);
}

void GameScene::setPaused(bool paused)
{
    if (_paused == paused) return;
    _paused = paused;
    _input->reset();
    getPhysicsWorld()->setSpeed(paused ? 0.0f : 1.0f);
    pauseSubtree(_world, paused);
    pauseSubtree(_snow, paused);
    pauseSubtree(_background, paused);
    _hud->setPausedView(paused);
}

Vec2 GameScene::checkpointPosition() const
{
    auto campfire = _level->getCheckpoint(_activeCheckpoint);
    if (campfire && campfire->isActivated()) return campfire->getSpawnPoint();
    return _level->zoneBounds[0].origin + Vec2(Config::PLAYER_START_X, Config::PLAYER_START_Y);
}

void GameScene::killPlayer()
{
    _player->die();
}

void GameScene::respawn()
{
    _level->resetAll();
    if (_activeCheckpoint == Config::DRIVING_CHECKPOINT)
    {
        startDrivingAtRoadStart();
        return;
    }

    if (_vehicle)
    {
        _vehicle->stop();
        _vehicle->setVisible(false);
    }
    _mode = GameMode::OnFoot;
    _player->respawnAt(checkpointPosition());
    _hud->setInCar(false);
    _hud->setHealth(_player->healthRatio());
    _hud->setEnergy(_player->energyRatio());
#if COCOS2D_DEBUG > 0
    _debug->stopFreeCamera();
#endif
    _camera->setTarget(_player);
    _camera->snapTo();
}

void GameScene::onRestartPressed()
{
    setPaused(false);
    _world->unschedule(RESPAWN_KEY);
    respawn();
}

void GameScene::onCheckpointTouched(Campfire* campfire)
{
    if (campfire->getIndex() < _activeCheckpoint || campfire->isActivated()) return;

    _activeCheckpoint = campfire->getIndex();
    campfire->activate();
    _player->healFull();
    saveProgress(Str::PROGRESS_SAVED);
}

void GameScene::onPickupTouched(Pickup* pickup)
{
    const auto type = pickup->getType();
    if (type == PickupType::Fuel) return;

    const bool isAxe = type == PickupType::Axe;
    pickup->collect();
    _player->setGear(isAxe || _player->hasAxe(), !isAxe || _player->hasCrampons());
    saveProgress(isAxe ? Str::FOUND_AXE : Str::FOUND_CRAMPONS);
}

void GameScene::saveProgress(const char* message) const
{
    SaveData save;
    save.exists = true;
    save.checkpoint = _activeCheckpoint;
    save.hasAxe = _player->hasAxe();
    save.hasCrampons = _player->hasCrampons();
    SaveSystem::save(save);
    const auto stored = SaveSystem::load();
    const bool saved = stored.exists && stored.checkpoint == save.checkpoint
        && stored.hasAxe == save.hasAxe && stored.hasCrampons == save.hasCrampons;
    _hud->showMessage(saved ? message : Str::SAVE_FAILED, Config::HUD_MESSAGE_TIME);
}

void GameScene::startDrivingAtRoadStart()
{
    if (!_vehicle)
    {
        _vehicle = Vehicle::create();
        if (!_vehicle) return;
        _world->addChild(_vehicle);
    }

    _world->unschedule(RESPAWN_KEY);
    _player->setInCar(true);
    _vehicle->setVisible(true);
    _vehicle->placeAt(_level->roadStart, 0);
    _vehicle->startDriving(Config::CAR_SPEED);
    _mode = GameMode::Driving;
    _hud->setInCar(true);
    _hud->setHealth(1.0f);
#if COCOS2D_DEBUG > 0
    _debug->stopFreeCamera();
#endif
    _camera->setTarget(_vehicle);
    _camera->snapTo();
}
