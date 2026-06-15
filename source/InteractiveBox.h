#ifndef INTERACTIVE_BOX_H
#define INTERACTIVE_BOX_H

#include "raylib.h"
#include <box2d.h>

class InteractiveBox {
public:
    InteractiveBox(b2World* world, float x, float y);
    void ApplyForce(float forceX, float forceY);
    void Draw();
    b2Body* GetBody() const;

private:
    b2Body* body;
    float width;
    float height;
};

#endif