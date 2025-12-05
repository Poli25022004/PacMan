#include "raylib.h"
#include <string.h>
#include <stdio.h>

#define NPALLINE 9
typedef struct Pallina
{
    int centerX, centerY;
    float radius;
}Pallina;

int main(void)
{
    const int screenHeight = 550;
    const int screenWidth = 800;
    int score = 0;

    InitWindow(screenWidth, screenHeight, "PACKMAN");
    SetTargetFPS(150);

    int CX = 200;
    int CY = 200;
    float r = 30;
    char scoreString[64];

    Pallina palline[NPALLINE];
    bool pallineMangiate[NPALLINE];

    for (int i = 0; i < NPALLINE; i++)
    {
        Pallina nuova;
        if (i == 0) { nuova.centerX = 500; nuova.centerY = 78; nuova.radius = 10; }
        else if (i == 1) { nuova.centerX = 300; nuova.centerY = 200; nuova.radius = 10; }
        else if (i == 2) { nuova.centerX = 450; nuova.centerY = 300; nuova.radius = 10; }
        else if (i == 3) { nuova.centerX = 530; nuova.centerY = 440; nuova.radius = 10; }
        else if (i == 4) { nuova.centerX = 100; nuova.centerY = 390; nuova.radius = 10; }
        else if (i == 5) { nuova.centerX = 590; nuova.centerY = 120; nuova.radius = 10; }
        else if (i == 6) { nuova.centerX = 390; nuova.centerY = 450; nuova.radius = 10; }
        else if (i == 7) { nuova.centerX = 280; nuova.centerY =280; nuova.radius = 10; }
        else if(score==7) {}
        else { nuova.centerX = 200; nuova.centerY = 150; nuova.radius = 10; }
        palline[i] = nuova;
        pallineMangiate[i] = false;
    }

    while (!WindowShouldClose())
    {
        if (IsKeyDown(KEY_D) && CX < screenWidth - r) CX++;
        if (IsKeyDown(KEY_A) && CX > r)            CX--;
        if (IsKeyDown(KEY_S) && CY < screenHeight - r) CY++;
        if (IsKeyDown(KEY_W) && CY > r)            CY--;


        for (int i = 0; i < NPALLINE; i++)
        {
            if (pallineMangiate[i]) continue;

            float eatx = (float)CX - (float)palline[i].centerX;
            float eaty = (float)CY - (float)palline[i].centerY;
            float dist = eatx * eatx + eaty * eaty;
            float sumR = r + palline[i].radius;

            if (dist <= sumR * sumR)
            {
                pallineMangiate[i] = true;
                score++;
            }

        }
  
      
        BeginDrawing();
        ClearBackground(DARKBLUE);

        DrawCircle(CX, CY, r, YELLOW);
        DrawText("Packman move: W A S D", 20, 20, 20, YELLOW);

        sprintf_s(scoreString, 60, "SCORE: %d", score);

       
        for (int i = 0; i < NPALLINE; i++)
        {
            if (!pallineMangiate[i])
            {
                DrawCircle(palline[i].centerX, palline[i].centerY, palline[i].radius, RED);
            }
        }
        if (score == NPALLINE)
        {
            DrawText("YOU WIN!!", screenWidth / 2-190 , screenHeight / 2-40 ,90, PINK);
            DrawText("SPACE to stop the game", 290,370, 20, RAYWHITE);
            DrawText(" ENTER to RESTART", 290, 200, 20, GOLD);
            if (IsKeyDown(KEY_SPACE)) {
                break;
            } 
            
        } 
        
        if (IsKeyPressed(KEY_ENTER)) {
         
            for (int i = 0; i < NPALLINE; i++) {
                score = 0;
                CX = 200;
                CY = 200;
                pallineMangiate[i] = false;

             
            }
           
        }
        DrawText(scoreString, 40, 60, 30,LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
} 