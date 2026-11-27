#include "GameScene.h"
#include "Background.h"
#include "CameraController.h"
#include "Config.h"
#include "DebugTools.h"
#include "LevelBuilder.h"
#include "MainMenuScene.h"
#include "SnowEffect.h"

USING_NS_CC;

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

    _activeCheckpoint = save.checkpoint;

    _world = Node::create();
    addChild(_world);

    _level = new LevelContext();
    _level->world = _world;
    LevelBuilder::build(*_level, save);

    _camera = new CameraController(getDefaultCamera());
    _camera->setBounds(_level->worldBounds);

    _background = Background::create();
    addChild(_background, -100);

    _snow = SnowEffect::create();
    addChild(_snow, 50);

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
    _camera->update(dt);
    updateView(false);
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
    if (keyCode == EventKeyboard::KeyCode::KEY_ESCAPE)
        Director::getInstance()->replaceScene(MainMenuScene::createScene());
}
