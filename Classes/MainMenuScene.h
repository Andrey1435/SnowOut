#ifndef MAIN_MENU_SCENE_H
#define MAIN_MENU_SCENE_H
#include <string>
#include "cocos2d.h"
#include "ui/CocosGUI.h"
USING_NS_CC;

class MainMenuScene : public Scene
{
public:
    static Scene* createScene();
    virtual bool init() override;
    void onEnter() override;
    CREATE_FUNC(MainMenuScene);
private:
    void addBackground();
    void addTitle();
    ui::Button* addButton(const std::string& text, float y);
    void onNewGame();
    void onContinue();
    void onExitGame();
    ui::Button* _continueButton = nullptr;
};

#endif