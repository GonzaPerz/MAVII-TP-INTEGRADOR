#include "Game.h"

Game::Game() {
    InitWindow(1000, 600, "MAVII - Trabajo Practico Integrador - Gonzalo Perez");
    SetTargetFPS(60);
    InitPhysics();
}

Game::~Game() {
    CleanPhysics();
    CloseWindow();
}

void Game::InitPhysics() {
    b2Vec2 gravity(0.0f, 25.0f); 
    world = new b2World(gravity);
    bridge = new Bridge(world);
    boxes.clear();
}

void Game::CleanPhysics() {
    for (InteractiveBox* box : boxes) {
        delete box;
    }
    boxes.clear();
    delete bridge;
    delete world;
}

void Game::Run() {
    while (!WindowShouldClose()) {
        Update();
        Draw();
    }
}

void Game::Update() {
    //Mover la ultima caja creada
    if (!boxes.empty()) {
        InteractiveBox* activeBox = boxes.back();
        if (IsKeyDown(KEY_RIGHT)) {
            activeBox->ApplyForce(64000.0f, 0.0f);
        }
        if (IsKeyDown(KEY_LEFT)) {
            activeBox->ApplyForce(-64000.0f, 0.0f);
        }
    }

    //Soltar una nueva caja
    if (IsKeyPressed(KEY_SPACE)) {
        boxes.push_back(new InteractiveBox(world, 500.0f, 100.0f));
    }

    //Reiniciar la escena
    if (IsKeyPressed(KEY_R)) {
        CleanPhysics();
        InitPhysics();
    }

    world->Step(1.0f / 60.0f, 8, 3);
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    bridge->Draw();

    for (InteractiveBox* box : boxes) {
        box->Draw();
    }

    //Info y controles
    DrawRectangle(10, 10, 480, 110, Fade(BLACK, 0.1f));
    DrawText("Mecanismo: Puente Colgante (Opcion B)", 20, 20, 20, DARKGRAY);
    DrawText("Joints: b2RevoluteJoint (rojos) y b2DistanceJoint (cables)", 20, 45, 16, GRAY);
    DrawText("ESPACIO: Soltar caja | FLECHAS IZQ/DER: Empujar caja | R: Reiniciar", 20, 80, 14, DARKBLUE);

    EndDrawing();
}