#ifndef BRIDGE_SEGMENT_H
#define BRIDGE_SEGMENT_H

#include "raylib.h"
#include <box2d.h>

class BridgeSegment {
public:
    BridgeSegment(b2World* world, float x, float y, float w, float h);
    void Draw();
    b2Body* GetBody() const;

private:
    b2Body* body;
    float width;
    float height;
};

#endif