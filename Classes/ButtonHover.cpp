#include "ButtonHover.h"
#include "Config.h"
#include "cocos2d.h"
#include "ui/UIScale9Sprite.h"

USING_NS_CC;

void enableButtonHover(ui::Button* button)
{
    const Size size = button->getContentSize();
    const float radius = Config::BUTTON_OUTLINE_WIDTH / 2;
    const float left = -radius, right = size.width + radius;
    const float bottom = -radius, top = size.height + radius;
    const float corner = size.height * Config::BUTTON_CORNER_RATIO;
    const Vec2 points[] = {
        {left + corner, bottom}, {right - corner, bottom}, {right, bottom + corner},
        {right, top - corner}, {right - corner, top}, {left + corner, top},
        {left, top - corner}, {left, bottom + corner}
    };
    auto outline = DrawNode::create();
    for (int i = 0; i < 8; ++i)
        outline->drawSegment(points[i], points[(i + 1) % 8], radius, Color4F::WHITE);
    outline->setVisible(false);
    button->getRendererNormal()->addChild(outline, -1);

    // A scene change can put another button under a stationary cursor.
    static Vec2 lastCursor(-1, -1);
    auto refresh = [button, outline](const Camera* camera) {
        outline->setVisible(button->isEnabled() && button->hitTest(lastCursor, camera, nullptr));
    };
    outline->setOnEnterCallback([button, refresh]() { refresh(button->getScene()->getDefaultCamera()); });
    auto mouse = EventListenerMouse::create();
    mouse->onMouseMove = [refresh](EventMouse* event) {
        lastCursor.set(event->getCursorX(), event->getCursorY());
        refresh(Camera::getVisitingCamera());
    };
    button->getEventDispatcher()->addEventListenerWithSceneGraphPriority(mouse, button);
}
