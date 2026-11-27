#ifndef SNOW_EFFECT_H
#define SNOW_EFFECT_H

#include "cocos2d.h"

USING_NS_CC;

class SnowEffect : public Node
{
public:
    virtual bool init() override;
    void updateView(Vec2 viewOrigin) { setPosition(viewOrigin); }

    CREATE_FUNC(SnowEffect);

private:
    void setupParticles();
    void setupTexture();
    void prewarm();

    ParticleSnow* _particles = nullptr;
};

#endif
