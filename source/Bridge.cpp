#include "Bridge.h"

Bridge::Bridge(b2World* world) {
    float segmentWidth = 80.0f;
    float segmentHeight = 15.0f;
    int numSegments = 10;
    float startX = 140.0f;
    float startY = 400.0f;

    //Creamos anclajes estaticos
    b2Body* leftAnchor = CreateStaticAnchor(world, 100.0f, 400.0f, 40.0f);
    b2Body* rightAnchor = CreateStaticAnchor(world, 900.0f, 400.0f, 40.0f);
    b2Body* topLeftAnchor = CreateStaticAnchor(world, 340.0f, 150.0f, 30.0f);
    b2Body* topRightAnchor = CreateStaticAnchor(world, 660.0f, 150.0f, 30.0f);

    anchors.push_back(leftAnchor);
    anchors.push_back(rightAnchor);
    anchors.push_back(topLeftAnchor);
    anchors.push_back(topRightAnchor);

    //Creamos segmentos del puente
    for (int i = 0; i < numSegments; i++) {
        segments.push_back(new BridgeSegment(world, startX + (i * segmentWidth), startY, segmentWidth, segmentHeight));
    }

    //Conectamos mediante Revolute Joints
    b2RevoluteJointDef revoluteDef;

    //Anclaje izquierdo al primer segmento
    revoluteDef.Initialize(leftAnchor, segments[0]->GetBody(), b2Vec2(100.0f, startY));
    revoluteJoints.push_back((b2RevoluteJoint*)world->CreateJoint(&revoluteDef));

    //Conectamos segmentos entre sí
    for (int i = 0; i < numSegments - 1; i++) {
        b2Vec2 jointPos(startX + (i * segmentWidth) + (segmentWidth / 2.0f), startY);
        revoluteDef.Initialize(segments[i]->GetBody(), segments[i + 1]->GetBody(), jointPos);
        revoluteJoints.push_back((b2RevoluteJoint*)world->CreateJoint(&revoluteDef));
    }

    //Ultimo segmento al anclaje derecho
    revoluteDef.Initialize(segments[numSegments - 1]->GetBody(), rightAnchor, b2Vec2(900.0f, startY));
    revoluteJoints.push_back((b2RevoluteJoint*)world->CreateJoint(&revoluteDef));

    //Conectamos cables tensores mediante Distance Joints
    b2DistanceJointDef distanceDef;

    distanceDef.Initialize(topLeftAnchor, segments[2]->GetBody(), topLeftAnchor->GetPosition(), segments[2]->GetBody()->GetPosition());
    distanceJoints.push_back((b2DistanceJoint*)world->CreateJoint(&distanceDef));

    distanceDef.Initialize(topRightAnchor, segments[7]->GetBody(), topRightAnchor->GetPosition(), segments[7]->GetBody()->GetPosition());
    distanceJoints.push_back((b2DistanceJoint*)world->CreateJoint(&distanceDef));
}

Bridge::~Bridge() {
    for (BridgeSegment* segment : segments) {
        delete segment;
    }
}

b2Body* Bridge::CreateStaticAnchor(b2World* world, float x, float y, float size) {
    b2BodyDef anchorDef;
    anchorDef.type = b2_staticBody;
    anchorDef.position.Set(x, y);
    b2Body* anchor = world->CreateBody(&anchorDef);

    b2PolygonShape shape;
    shape.SetAsBox(size / 2.0f, size / 2.0f);
    anchor->CreateFixture(&shape, 0.0f);
    return anchor;
}

void Bridge::Draw() {
    //Dibujamos cables (Distance Joints)
    for (b2DistanceJoint* joint : distanceJoints) {
        b2Vec2 posA = joint->GetAnchorA();
        b2Vec2 posB = joint->GetAnchorB();
        DrawLineEx({ posA.x, posA.y }, { posB.x, posB.y }, 3.0f, GRAY);
    }

    //Dibujamos anclajes estaticos
    for (b2Body* anchor : anchors) {
        b2Vec2 pos = anchor->GetPosition();
        b2Fixture* fixture = anchor->GetFixtureList();
        b2PolygonShape* shape = (b2PolygonShape*)fixture->GetShape();

        //Obtenemos ancho y alto aproximado del shape
        float w = shape->m_vertices[1].x - shape->m_vertices[0].x;
        float h = shape->m_vertices[2].y - shape->m_vertices[1].y;

        DrawRectangle(pos.x - w / 2.0f, pos.y - h / 2.0f, w, h, DARKGRAY);
    }

    //Dibujamos segmentos
    for (BridgeSegment* segment : segments) {
        segment->Draw();
    }

    //Dibujamos bisagras dinamicas (Revolute Joints)
    for (b2RevoluteJoint* joint : revoluteJoints) {
        b2Vec2 pos = joint->GetAnchorA();
        DrawCircle(pos.x, pos.y, 4.0f, RED);
    }
}