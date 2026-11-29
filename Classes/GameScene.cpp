#include "GameScene.h"
#include "Background.h"
#include "CameraController.h"
#include "Config.h"
#include "DebugTools.h"
#include "LevelBuilder.h"
#include "HUD.h"
#include "InputController.h"
#include "MainMenuScene.h"
#include "Player.h"
#include "PlayerAnimations.h"
#include "SnowEffect.h"
#include "Strings.h"

USING_NS_CC;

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

    const int zoneCount = static_cast<int>(_level->zoneBounds.size());
    _activeCheckpoint = save.checkpoint >= 0 && save.checkpoint < zoneCount ? save.checkpoint : 0;
    const Vec2 start = _level->zoneBounds[_activeCheckpoint].origin;
    getDefaultCamera()->setPosition(start + Vec2(Config::DESIGN_W / 2, Config::DESIGN_H / 2));
    _camera = new CameraController(getDefaultCamera());
    _camera->setBounds(_level->worldBounds);

    if (_activeCheckpoint == 0)
    {
        PlayerAnimations::preload();
        _player = Player::create();
        if (!_player) return false;
        _player->setPosition(start + Vec2(Config::PLAYER_START_X, Config::PLAYER_START_Y));
        _world->addChild(_player);
        _camera->setTarget(_player);
        _camera->snapTo();
    }

    _background = Background::create();
    addChild(_background, -100);

    _snow = SnowEffect::create();
    addChild(_snow, 50);

    _hud = HUD::create();
    _hud->setInCar(_activeCheckpoint == Config::DRIVING_CHECKPOINT);
    addChild(_hud, Config::HUD_Z);
    _hud->onPause = [this]() { setPaused(true); };
    _hud->onResume = [this]() { setPaused(false); };
    _hud->onRestart = []() {
        Director::getInstance()->replaceScene(GameScene::createScene(SaveSystem::load()));
    };
    _hud->onMainMenu = []() {
        Director::getInstance()->replaceScene(MainMenuScene::createScene());
    };
    _hud->updateView(_camera->getViewOrigin());
    updateView(true);

    _input = new InputController();
    _input->attach(this);

#if COCOS2D_DEBUG > 0
    _debug = DebugTools::create(this, _camera, _level->worldBounds, _input, _player);
    addChild(_debug);
#endif

    scheduleUpdate();
    return true;
}

void GameScene::update(float dt)
{
    if (_input->wasPressed(Key::Pause) && !_hud->cancelConfirmation())
        setPaused(!_paused);

    if (!_paused)
    {
#if COCOS2D_DEBUG > 0
        if (_input->wasPressed(Key::DebugHint))
            _hud->showMessage(Str::HINT_PAUSE, Config::HUD_MESSAGE_TIME);
        _debug->update(dt);
#endif
        if (_player)
        {
            _player->updateMovement(dt, *_input, *getPhysicsWorld());
            _hud->setEnergy(_player->energyRatio());
        }
        _camera->update(dt);
        updateView(false);
        _hud->updateView(_camera->getViewOrigin());
    }
    _input->endFrame();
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
