#ifndef COLLAPSING_BRIDGE_H
#define COLLAPSING_BRIDGE_H

#include <vector>
#include "GameObject.h"

using namespace std;

class CollapsingBridge : public GameObject
{
public:
    static CollapsingBridge* create(Vec2 leftTop, int planks);
    virtual void reset() override;
    void update(float dt, const Rect& feetRect);

private:
    enum class State { Intact, Triggered, Collapsing, Collapsed };

    bool init(Vec2 leftTop, int planks);
    void addPlank(int index);
    void dropPlank(int index);

    vector<Sprite*> _planks;
    Rect _area;
    State _state = State::Intact;
    float _timer = 0;
    int _nextPlank = 0;
};

#endif
