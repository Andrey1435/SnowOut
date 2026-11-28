#ifndef GAME_SCENE_H
#define GAME_SCENE_H

#include "cocos2d.h"
#include "SaveSystem.h"

USING_NS_CC;

class Background;
class CameraController;
class DebugTools;
class HUD;
class LevelContext;
class SnowEffect;

class GameScene : public Scene
{
public:
    static Scene* createScene(const SaveData& save);
    virtual ~GameScene();
    bool init(const SaveData& save);
    virtual void update(float dt) override;

private:
    void onKeyPressed(EventKeyboard::KeyCode keyCode, Event* event);
    void updateView(bool instant);
    void setPaused(bool paused);

    Node* _world = nullptr;
    LevelContext* _level = nullptr;
    CameraController* _camera = nullptr;
    Background* _background = nullptr;
    SnowEffect* _snow = nullptr;
    HUD* _hud = nullptr;
    bool _paused = false;
    int _activeCheckpoint = 0;
    int _currentZone = 0;

#if COCOS2D_DEBUG > 0
    DebugTools* _debug = nullptr;
#endif
};

#endif
