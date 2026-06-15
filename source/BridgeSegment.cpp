#include "BridgeSegment.h"

BridgeSegment::BridgeSegment(b2World* world, float x, float y, float w, float h) {
    width = w;
    height = h;

    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(x, y);
    body = world->CreateBody(&bodyDef);

    b2PolygonShape shape;
    shape.SetAsBox(width / 2.0f, height / 2.0f);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = 1.0f;
    fixtureDef.friction = 0.5f;
    fixtureDef.restitution = 0.1f;

    body->CreateFixture(&fixtureDef);
}

b2Body* BridgeSegment::GetBody() const {
    return body;
}

void BridgeSegment::Draw() {
    b2Vec2 pos = body->GetPosition();
    float angle = body->GetAngle() * RAD2DEG;

    Rectangle rect = { pos.x, pos.y, width, height };
    Vector2 origin = { width / 2.0f, height / 2.0f };

    DrawRectanglePro(rect, origin, angle, BROWN);

    //Dibujado de bordes
    b2Fixture* fixture = body->GetFixtureList();
    b2PolygonShape* shape = (b2PolygonShape*)fixture->GetShape();
    b2Transform transform = body->GetTransform();

    for (int i = 0; i < 4; i++) {
        b2Vec2 v1 = b2Mul(transform, shape->m_vertices[i]);
        b2Vec2 v2 = b2Mul(transform, shape->m_vertices[(i + 1) % 4]);
        DrawLineEx({ v1.x, v1.y }, { v2.x, v2.y }, 1.5f, BLACK);
    }
}