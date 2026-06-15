#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <box2d.h>
#include <vector>
#include "Bridge.h"
#include "InteractiveBox.h"

class Game {
public:
    Game();
    ~Game();
    void Run();

private:
    void InitPhysics();
    void CleanPhysics();
    void Update();
    void Draw();

    b2World* world;
    Bridge* bridge;
    std::vector<InteractiveBox*> boxes;
};

#endif