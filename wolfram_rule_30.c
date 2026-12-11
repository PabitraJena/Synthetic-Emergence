#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "raylib.h"

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 720
#define CELL 12

#define ROWS (SCREEN_WIDTH / CELL)
#define COLS (SCREEN_HEIGHT / CELL)

enum Board{
    DEAD = 0,
    ALIVE
};
typedef enum Board Board;

Board Gen[ROWS];
Board nextGen[ROWS];

Board History[COLS][ROWS];
int curr = 0;

void InitGen(){
    for (int x = 0; x < ROWS; x++){
        Gen[x] = DEAD;
    }

    // only center alive cell;
    Gen[ROWS / 2] = ALIVE;

    for (int x = 0; x < ROWS; x++){
        History[curr][x] = Gen[x];
    }

    curr++;
}

void UpdateGen(){
    for (int x = 0; x < ROWS; x++){
        int left = (x > 0) ? Gen[x - 1] : DEAD;
        int center = Gen[x];
        int right = (x < ROWS - 1) ? Gen[x + 1] : DEAD;

        nextGen[x] = left ^ (center | right);
    }

    for (int x = 0; x < ROWS; x++){
        Gen[x] = nextGen[x];
    }

    if (curr < COLS){
        for (int x = 0; x < ROWS; x++){
            History[curr][x] = Gen[x];
        }
        curr++;
    }
}

void DrawGen(){
    for (int y = 0; y < curr; y++){
        for (int x = 0; x < ROWS; x++){
            if (History[y][x] == ALIVE){
                DrawRectangle(x * CELL, y * CELL, CELL, CELL, BLACK);
            }
        }
    }
}

void DrawGrid2D(int width, int height, int size){
    for (int x = 0; x < width; x += size){
        DrawLine(x, 0, x, height, LIGHTGRAY);
    }
    
    for (int y = 0; y < height; y += size){
        DrawLine(0, y, width, y, LIGHTGRAY);
    }
}

int main(){
    srand(time(NULL));
    SetConfigFlags(FLAG_BORDERLESS_WINDOWED_MODE | FLAG_WINDOW_UNDECORATED);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Wolfram's Elementary rule: 30");

    InitGen();

    float timer = 0.0f;
    float interval = 0.1f;

    SetTargetFPS(144);
    while (!WindowShouldClose()){
        timer += GetFrameTime();
        if (timer >= interval){
            UpdateGen();
            if (curr < COLS){
                timer = 0.0f;
            }
        }

        BeginDrawing();
        ClearBackground(WHITE);

        DrawGen();
        DrawGrid2D(SCREEN_WIDTH, SCREEN_HEIGHT, CELL);

        DrawFPS(10, 10);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}