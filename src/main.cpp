#include "raylib.h"
#include <iostream>
#include <queue>
#include <vector>

inline constexpr unsigned int WIDTH = 1500;
inline constexpr unsigned int HEIGHT = 1500;
inline constexpr unsigned int BLOCK_WIDTH = 30;
inline constexpr unsigned int BLOCK_HEIGHT = 30;
inline constexpr unsigned int COLS = WIDTH / BLOCK_WIDTH - 1;
inline constexpr unsigned int ROWS = HEIGHT / BLOCK_HEIGHT - 1;

enum Movement { NONE, UP, DOWN, LEFT, RIGHT };

struct Pos {
    int x;
    int y;
};

void DrawCell(Pos cell, Color c) {
    DrawRectangle(cell.x * BLOCK_WIDTH, cell.y * BLOCK_HEIGHT, BLOCK_WIDTH, BLOCK_HEIGHT, c);
}

struct Food {
    Pos p;
};

class Snake {
public:
    explicit Snake(Pos start) { body.push(start); }

    void Turn(Movement m) {
        switch (m) {
            case UP: if(movement != DOWN) movement = m; break;
            case DOWN: if(movement != UP) movement = m; break;
            case LEFT: if(movement != RIGHT) movement = m; break;
            case RIGHT: if(movement != LEFT) movement = m; break;
            case NONE: break;
        }
    }

    void Update(const Food& f, bool& is_taken) {
        Pos next = body.back();

        switch (movement) {
            case UP:    next.y -= 1; break;
            case DOWN:  next.y += 1; break;
            case LEFT:  next.x -= 1;  break;
            case RIGHT: next.x += 1;  break;
            case NONE:  break;
        }

        if (next.x < 0) next.x = COLS;
        else if(next.x > COLS) next.x = 0;
        else if(next.y < 0) next.y = ROWS;
        else if(next.y > ROWS) next.y = 0;

        body.push(next);
        if (f.p.x == next.x && f.p.y == next.y) {
            is_taken = true;
        } else {
            body.pop();
        }
    }

    void Draw() const {
        for (std::queue<Pos> temp = body; !temp.empty(); temp.pop()) {
            DrawCell(temp.front(), GREEN);
        }
    }

private:
    std::queue<Pos> body;
    Movement movement = NONE;
};

void SpawnFood(Food* f, bool* is_taken) {
    f->p.x = (rand() % COLS);
    f->p.y = (rand() % ROWS);

    *is_taken = false;
}

void DrawFood(Food* f) {
    DrawCell(Pos{f->p.x, f->p.y}, RED);
}

void GetMovement(Movement* m) {
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        *m = RIGHT;
    }
    if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) {
        *m = LEFT;
    }
    if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) {
        *m = DOWN;
    }
    if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W)) {
        *m = UP;
    }
}

int main() {
    srand(time(NULL));
    InitWindow(WIDTH, HEIGHT, "Cobrinha");
    SetTargetFPS(10);
    Snake snake({COLS / 2, ROWS / 2});
    Food f;
    bool is_taken = true;
    f.p = {0, 0};
    Movement m = NONE;
    while (!WindowShouldClose()) {
        BeginDrawing();
        GetMovement(&m);
        ClearBackground(BLACK);
        snake.Turn(m);
        snake.Update(f, is_taken);
        snake.Draw();
        if(is_taken) {
            SpawnFood(&f, &is_taken);
        }
        DrawFood(&f);
        EndDrawing();
    }

    CloseWindow();
}
