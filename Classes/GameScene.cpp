#include "GameScene.h"
#include "Background.h"
#include "CameraController.h"
#include "Config.h"
#include "DebugTools.h"
#include "LevelBuilder.h"
#include "HUD.h"
#include "MainMenuScene.h"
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

    auto listener = EventListenerKeyboard::create();
    listener->onKeyPressed = CC_CALLBACK_2(GameScene::onKeyPressed, this);
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);

#if COCOS2D_DEBUG > 0
    _debug = DebugTools::create(this, _camera, _level->worldBounds);
    addChild(_debug);
#endif

    scheduleUpdate();
    return true;
}

void GameScene::update(float dt)
{
    if (_paused) return;
    _camera->update(dt);
    updateView(false);
    _hud->updateView(_camera->getViewOrigin());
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

void GameScene::onKeyPressed(EventKeyboard::KeyCode keyCode, Event* event)
{
    if (keyCode == EventKeyboard::KeyCode::KEY_ESCAPE && !_hud->cancelConfirmation())
        setPaused(!_paused);
#if COCOS2D_DEBUG > 0
    if (!_paused && keyCode == EventKeyboard::KeyCode::KEY_H)
        _hud->showMessage(Str::HINT_PAUSE, Config::HUD_MESSAGE_TIME);
#endif
}

void GameScene::setPaused(bool paused)
{
    if (_paused == paused) return;
    _paused = paused;
    getPhysicsWorld()->setSpeed(paused ? 0.0f : 1.0f);
    pauseSubtree(_world, paused);
    pauseSubtree(_snow, paused);
    pauseSubtree(_background, paused);
#if COCOS2D_DEBUG > 0
    pauseSubtree(_debug, paused);
#endif
    _hud->setPausedView(paused);
}
