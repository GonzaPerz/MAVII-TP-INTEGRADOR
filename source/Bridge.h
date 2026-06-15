#ifndef BRIDGE_H
#define BRIDGE_H

#include "raylib.h"
#include <box2d.h>
#include <vector>
#include "BridgeSegment.h"

class Bridge {
public:
    Bridge(b2World* world);
    ~Bridge();
    void Draw();

private:
    b2Body* CreateStaticAnchor(b2World* world, float x, float y, float size);

    std::vector<BridgeSegment*> segments;
    std::vector<b2Body*> anchors;
    std::vector<b2RevoluteJoint*> revoluteJoints;
    std::vector<b2DistanceJoint*> distanceJoints;
};

#endif