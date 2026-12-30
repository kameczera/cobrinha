#include "raylib.h"
#include <queue>
#include <vector>

inline constexpr unsigned int WIDTH = 1500;
inline constexpr unsigned int HEIGHT = 1500;
inline constexpr unsigned int BLOCK_WIDTH = 30;
inline constexpr unsigned int BLOCK_HEIGHT = 30;
inline constexpr unsigned int SPAWN_X = WIDTH / 2;
inline constexpr unsigned int SPAWN_Y = HEIGHT / 2;

struct Pos {
    int x;
    int y;
};

struct Player {
    std::queue<Pos> snake;
};

void DrawPlayer(Player* p) {
    for(std::queue<Pos> temp = p->snake; !temp.empty(); temp.pop()) {
        DrawRectangle(temp.front().x, temp.front().y, BLOCK_WIDTH, BLOCK_HEIGHT, GREEN);
    }
}



void UpdatePlayer(Player* p, int x_diff, int y_diff) {
    Pos* face = &p->snake.front();
    p->snake.pop();
    if(face->x + x_diff < 0 || face->x + x_diff > WIDTH || face->y + y_diff < 0 || face->y + y_diff > HEIGHT) return; // out of bound
    p->snake.push({face->x + x_diff, face->y + y_diff});
}

int main() {
    InitWindow(WIDTH, HEIGHT, "Cobrinha");
    SetTargetFPS(20);
    Player p;
    p.snake.push({SPAWN_X - BLOCK_WIDTH / 2, SPAWN_Y - BLOCK_HEIGHT / 2});
    while (!WindowShouldClose()) {
        BeginDrawing();
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) UpdatePlayer(&p, 1 * BLOCK_WIDTH, 0);
        if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) UpdatePlayer(&p, -1 * BLOCK_WIDTH, 0);
        if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) UpdatePlayer(&p, 0, 1 * BLOCK_HEIGHT);
        if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W)) UpdatePlayer(&p, 0, -1 * BLOCK_HEIGHT);
        ClearBackground(BLACK);
        DrawPlayer(&p);
        EndDrawing();
    }

    CloseWindow();
}