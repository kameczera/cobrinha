#include "raylib.h"
#include <iostream>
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

struct Food {
    bool is_taken;
    Pos p; 
};

void DrawPlayer(Player* p) {
    for(std::queue<Pos> temp = p->snake; !temp.empty(); temp.pop()) {
        DrawRectangle(temp.front().x, temp.front().y, BLOCK_WIDTH, BLOCK_HEIGHT, GREEN);
    }
}

void UpdatePlayer(Player* p, int x_diff, int y_diff, Food* f) {
    Pos* face = &p->snake.back();
    int new_x = face->x + x_diff;
    int new_y = face->y + y_diff;
    if(new_x < 0 || new_x > WIDTH || new_y < 0 || new_y > HEIGHT) return; // out of bound
    p->snake.push({new_x, new_y});
    if(f->p.x == new_x & f->p.y == new_y) {
        f->is_taken = true;
    } else {
        p->snake.pop();
    }
}

void SpawnFood(Food* f) {
    srand(time(NULL));
    int high_width = WIDTH / BLOCK_WIDTH;
    int high_height = HEIGHT / BLOCK_HEIGHT;

    f->p.x = (rand() % high_width) * BLOCK_WIDTH - BLOCK_WIDTH / 2;
    f->p.y = (rand() % high_height) * BLOCK_HEIGHT - BLOCK_HEIGHT / 2;
    
    f->is_taken = false;
}

void DrawFood(Food* f) {
    DrawRectangle(f->p.x, f->p.y, BLOCK_WIDTH, BLOCK_HEIGHT, RED);
}

int main() {
    InitWindow(WIDTH, HEIGHT, "Cobrinha");
    SetTargetFPS(10);
    Player p;
    Food f;
    f.is_taken = true;
    f.p = {0, 0};
    p.snake.push({SPAWN_X - BLOCK_WIDTH / 2, SPAWN_Y - BLOCK_HEIGHT / 2});
    int x = 0, y = 0;
    while (!WindowShouldClose()) {
        BeginDrawing();
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
            x = 1; y = 0;
        }
        if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) {
            x = -1; y = 0;
        }
        if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) {
            x = 0; y = 1;
        }
        if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W)) {
            x = 0; y = -1;
        }
        ClearBackground(BLACK);
        UpdatePlayer(&p, x * BLOCK_WIDTH, y * BLOCK_HEIGHT, &f);
        DrawPlayer(&p);
        if(f.is_taken) {
            SpawnFood(&f);
        }
        DrawFood(&f);
        EndDrawing();
    }

    CloseWindow();
}
