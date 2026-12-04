#ifndef HUD_H
#define HUD_H

#include "cocos2d.h"
#include "ui/UIButton.h"
#include <functional>
#include <string>

class HUD : public cocos2d::Layer
{
public:
    CREATE_FUNC(HUD);
    bool init() override;
    void setHealth(float ratio);
    void setEnergy(float ratio);
    void setFuel(float ratio);
    void setInCar(bool inCar);
    void setPausedView(bool paused);
    bool cancelConfirmation();
    void openHint(const std::string& text);
    bool closeHint();
    void setPrompt(const std::string& text);
    void showMessage(const std::string& text, float seconds);
    void updateView(cocos2d::Vec2 viewOrigin);

    std::function<void()> onPause, onResume, onRestart, onMainMenu;

private:
    enum class Confirmation { None, Restart, MainMenu };

    void showConfirmation(Confirmation action);
    void confirmAction();
    cocos2d::ProgressTimer* addBar(cocos2d::Node* parent, float y, cocos2d::Node* icon,
                                   const cocos2d::Color3B& color);
    cocos2d::ui::Button* addButton(cocos2d::Node* parent, const char* path, const char* symbol,
                                  cocos2d::Vec2 center, const char* hoverPath = nullptr);
    cocos2d::ProgressTimer* _healthBar = nullptr;
    cocos2d::ProgressTimer* _energyBar = nullptr;
    cocos2d::ProgressTimer* _fuelBar = nullptr;
    cocos2d::Node* _energyRow = nullptr;
    cocos2d::Node* _fuelRow = nullptr;
    cocos2d::Node* _gameControls = nullptr;
    cocos2d::LayerColor* _pauseOverlay = nullptr;
    cocos2d::LayerColor* _confirmationOverlay = nullptr;
    cocos2d::LayerColor* _hintOverlay = nullptr;
    cocos2d::Label* _hint = nullptr;
    cocos2d::Label* _hintModalLabel = nullptr;
    std::string _prompt;
    bool _showingMessage = false;
    bool _restorePause = false;
    Confirmation _confirmation = Confirmation::None;
};

#endif
