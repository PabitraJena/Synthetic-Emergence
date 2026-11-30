#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "raylib/raylib.h"

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 720
#define CELL 12

#define ROWS (SCREEN_WIDTH / CELL)
#define COLS (SCREEN_HEIGHT / CELL)

enum Board{
    OFF = 0,
    ON,
    DYING
};
typedef enum Board Board;

Board Gen[ROWS][COLS];
Board nextGen[ROWS][COLS];

int randomVal(int min, int max){
    return (min + rand()% (max - min + 1));
}

int countNeighbours(int x, int y){
    int count = 0;

    for (int i = -1; i <= 1; i++){
        for (int j = -1; j <= 1; j++){
            if (i == 0 && j == 0){
                continue;
            }

            int xw = x + i;
            int yw = y + j;

            if (xw >= 0 && xw <= ROWS && yw >= 0 && yw < COLS){
                if (Gen[xw][yw] == ON){
                    count++;
                }
            }
        }
    }

    return count;
}

void InitGen(){
    for (int x = 0; x < ROWS; x++){
        for (int y = 0; y < COLS; y++){
            int a = randomVal(0,9);

            if (a < 8){
                Gen[x][y] = OFF;
            }else if (a == 8){
                Gen[x][y] = ON;
            }else{
                Gen[x][y] = DYING;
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

void DrawGen(){
    for (int x = 0; x < ROWS; x++){
        for (int y = 0; y < COLS; y++){
            if (Gen[x][y] == ON){
                DrawRectangle(x * CELL, y * CELL, CELL, CELL, BLACK);
            }else if (Gen[x][y] == DYING){
                DrawRectangle(x * CELL, y * CELL, CELL, CELL, GRAY);
            }
        }
    }
}

void UpdateGen(){
    for (int x = 0; x < ROWS; x++){
        for (int y = 0; y < COLS; y++){
            if (Gen[x][y] == ON){
                nextGen[x][y] = DYING;
            }else if (Gen[x][y] == DYING){
                nextGen[x][y] = OFF;
            }else{
                int n = countNeighbours(x, y);
                if (n == 2){
                    nextGen[x][y] = ON;
                }else{
                    nextGen[x][y] = OFF;
                }
            }
        }
    }

    for (int x = 0; x < ROWS; x++){
        for (int y = 0; y < COLS; y++){
            Gen[x][y] = nextGen[x][y];
        }
    }
}

int main(){
    SetConfigFlags(FLAG_BORDERLESS_WINDOWED_MODE | FLAG_WINDOW_UNDECORATED);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Brian's Brain");

    float timer = 0.0f;
    float interval = 0.1f;

    InitGen();

    SetTargetFPS(144);
    while (!WindowShouldClose()){
        timer += GetFrameTime();
        if (timer >= interval){
            UpdateGen();
            timer = 0.0f;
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