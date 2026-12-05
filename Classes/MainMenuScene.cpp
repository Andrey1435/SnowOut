#include "MainMenuScene.h"
#include "Assets.h"
#include "Config.h"
#include "GameScene.h"
#include "SaveSystem.h"
#include "SoundManager.h"
#include "Strings.h"
USING_NS_CC;

Scene* MainMenuScene::createScene()
{
    return MainMenuScene::create();
}

bool MainMenuScene::init()
{
    if (!Scene::init()) return false;

    addBackground();
    addTitle();

    _continueButton = addButton(Str::CONTINUE, 540);
    _continueButton->addClickEventListener([this](Ref*) { onContinue(); });
    const bool canContinue = SaveSystem::hasSave();
    _continueButton->setEnabled(canContinue);
    _continueButton->setBright(canContinue);
    if (!canContinue) _continueButton->setTitleColor(Color3B::GRAY);

    auto newGameButton = addButton(Str::NEW_GAME, 420);
    newGameButton->addClickEventListener([this](Ref*) { onNewGame(); });

    auto exitButton = addButton(Str::EXIT, 300);
    exitButton->addClickEventListener([this](Ref*) { onExitGame(); });

    return true;
}

void MainMenuScene::addBackground()
{
    Vec2 center(Config::DESIGN_W / 2, Config::DESIGN_H / 2);

    auto sky = Sprite::create(Assets::BG_SKY[0]);
    sky->setPosition(center);
    addChild(sky);

    auto mountains = Sprite::create(Assets::BG_MOUNTAINS[0]);
    mountains->setPosition(center);
    addChild(mountains);
}

void MainMenuScene::addTitle()
{
    auto title = Label::createWithTTF(Str::GAME_TITLE, Assets::FONT, 160);
    title->setPosition(Config::DESIGN_W / 2, 800);
    title->enableOutline(Color4B(30, 50, 90, 255), 6);
    addChild(title);
}

ui::Button* MainMenuScene::addButton(const std::string& text, float y)
{
    auto button = ui::Button::create(Assets::UI_BAR_BG);
    button->setScale9Enabled(true);
    button->setContentSize(Size(480, 96));
    button->setTitleText(text);
    button->setTitleFontName(Assets::FONT);
    button->setTitleFontSize(48);
    button->setPosition(Vec2(Config::DESIGN_W / 2, y));
    addChild(button);
    return button;
}

void MainMenuScene::onNewGame()
{
    SoundManager::getInstance().playSfx(Assets::SFX_BUTTON);
    SaveSystem::clear();
    Director::getInstance()->replaceScene(GameScene::createScene(SaveData()));
}

void MainMenuScene::onContinue()
{
    SoundManager::getInstance().playSfx(Assets::SFX_BUTTON);
    Director::getInstance()->replaceScene(GameScene::createScene(SaveSystem::load()));
}

void MainMenuScene::onExitGame()
{
    SoundManager::getInstance().playSfx(Assets::SFX_BUTTON);
    Director::getInstance()->end();
}

void MainMenuScene::onEnter()
{
    Scene::onEnter();
    SoundManager::getInstance().playMusic(Assets::MUSIC_MENU);
}