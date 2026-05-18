#ifndef RAYLIB_H
#define RAYLIB_H

#include <iostream>
#include <vector>
#include <windows.h>
#include <conio.h>

struct Color {
    int r;
    int g;
    int b;
};

static Color RAYWHITE = {255, 255, 255};
static Color RED = {255, 0, 0};
static Color BLUE = {0, 0, 255};

struct Vector2 {
    int x;
    int y;
};

static int screenWidth = 40;
static int screenHeight = 20;
static int targetFPS = 60;

class GameObject {
public:

    Vector2 position;
    char icon;

    GameObject(Vector2 p, char i) {
        position = p;
        icon = i;
    }

    virtual void Update() {
    }

    virtual void Draw(std::vector<std::vector<char>>& screen) {

        if(position.x >= 0 && position.x < screenWidth &&
           position.y >= 0 && position.y < screenHeight) {

            screen[position.y][position.x] = icon;
        }
    }

    virtual ~GameObject() {
    }
};

class Player : public GameObject {
public:

    int speed;

    Player(Vector2 p, char i, int s)
        : GameObject(p, i) {

        speed = s;
    }

    void Update() override {

        if(GetAsyncKeyState('W') & 0x8000) {
            position.y -= speed;
        }

        if(GetAsyncKeyState('S') & 0x8000) {
            position.y += speed;
        }

        if(GetAsyncKeyState('A') & 0x8000) {
            position.x -= speed;
        }

        if(GetAsyncKeyState('D') & 0x8000) {
            position.x += speed;
        }

        if(position.x < 0) {
            position.x = 0;
        }

        if(position.x >= screenWidth) {
            position.x = screenWidth - 1;
        }

        if(position.y < 0) {
            position.y = 0;
        }

        if(position.y >= screenHeight) {
            position.y = screenHeight - 1;
        }
    }
};

class ObjectCreator {
public:

    virtual GameObject* CreateObject() = 0;
};

class PlayerCreator : public ObjectCreator {
public:

    GameObject* CreateObject() override {

        return new Player({5, 5}, 'P', 1);
    }
};

class BoxCreator : public ObjectCreator {
public:

    GameObject* CreateObject() override {

        return new GameObject({20, 10}, '#');
    }
};

class GameManager {
public:

    std::vector<GameObject*> objects;

    std::vector<std::vector<char>> screen;

    void Init() {

        screen.resize(screenHeight,
            std::vector<char>(screenWidth, '.'));

        ObjectCreator* creator;

        creator = new PlayerCreator();
        objects.push_back(creator->CreateObject());

        creator = new BoxCreator();
        objects.push_back(creator->CreateObject());
    }

    void Update() {

        for(int i = 0; i < objects.size(); i++) {
            objects[i]->Update();
        }
    }

    void Draw() {

        for(int y = 0; y < screenHeight; y++) {
            for(int x = 0; x < screenWidth; x++) {
                screen[y][x] = '.';
            }
        }

        for(int i = 0; i < objects.size(); i++) {
            objects[i]->Draw(screen);
        }

        system("cls");

        for(int y = 0; y < screenHeight; y++) {
            for(int x = 0; x < screenWidth; x++) {
                std::cout << screen[y][x];
            }

            std::cout << std::endl;
        }
    }
};

static GameManager game;

void InitWindow(int width, int height, const char* title) {

    game.Init();
}

void SetTargetFPS(int fps) {

    targetFPS = fps;
}

bool WindowShouldClose() {

    if(GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
        return true;
    }

    game.Update();

    return false;
}

void BeginDrawing() {
}

void ClearBackground(Color color) {
}

void EndDrawing() {

    game.Draw();

    Sleep(1000 / targetFPS);
}

void CloseWindow() {
}

#endif