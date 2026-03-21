/**********************************************************************************************
*
*   raylib - Advance Game template
*
*   Gameplay Screen Functions Definitions (Init, Update, Draw, Unload)
*
*   Copyright (c) 2014-2022 Ramon Santamaria (@raysan5)
*
*   This software is provided "as-is", without any express or implied warranty. In no event
*   will the authors be held liable for any damages arising from the use of this software.
*
*   Permission is granted to anyone to use this software for any purpose, including commercial
*   applications, and to alter it and redistribute it freely, subject to the following restrictions:
*
*     1. The origin of this software must not be misrepresented; you must not claim that you
*     wrote the original software. If you use this software in a product, an acknowledgment
*     in the product documentation would be appreciated but is not required.
*
*     2. Altered source versions must be plainly marked as such, and must not be misrepresented
*     as being the original software.
*
*     3. This notice may not be removed or altered from any source distribution.
*
**********************************************************************************************/

#include "raylib.h"
#include "screens.h"

//----------------------------------------------------------------------------------
// Module Variables Definition (local)
//----------------------------------------------------------------------------------
static int framesCounter = 0;
static int finishScreen = 0;

static int speed = 0;

static struct paddle {
    int posX;
    int posY;
    int height;
} pad1, pad2;

typedef struct paddle paddle;

//----------------------------------------------------------------------------------
// Gameplay Screen Functions Definition
//----------------------------------------------------------------------------------

// Gameplay Screen Initialization logic
void InitGameplayScreen(void)
{
    framesCounter = 0;
    finishScreen = 0;

    speed = 5;

    // Initialize Paddles
    pad1.height = pad2.height = GetScreenHeight()/4;
    pad1.posY = pad2.posY = GetScreenHeight()/4;
    pad1.posX = 20;
    pad2.posX = GetScreenWidth() - 20;
}

// Gameplay Screen Update logic
void UpdateGameplayScreen(void)
{

    // Press enter or tap to change to ENDING screen
    if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
    {
        finishScreen = 1;
        PlaySound(fxCoin);
    }

    // Move Paddles Up/Down
    // W & S for paddle 1
    if (IsKeyDown(KEY_W)) {
        pad1.posY -= speed;
    } else if (IsKeyDown(KEY_S)) {
        pad1.posY += speed;
    }
    // Up & Down arrows for paddle 2
    if (IsKeyDown(KEY_UP)) {
        pad2.posY -= speed;
    } else if (IsKeyDown(KEY_DOWN)) {
        pad2.posY += speed;
    }
}

// Drawing Paddles
void DrawPaddle(paddle pad) {
    DrawRectangle(pad.posX, pad.posY, 10, pad.height, WHITE);
}

// Gameplay Screen Draw logic
void DrawGameplayScreen(void)
{
    float fontSize = font.baseSize * 3.0f;
    float fontSpacing = 4;

    Vector2 score1Pos = { GetScreenWidth()/2 - fontSize, 10 };
    Vector2 score2Pos = { GetScreenWidth()/2 + fontSpacing*2, 10 };

    char *score1Str = "XX";
    char *score2Str = "YY";
    
    // Draw Background
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), BLACK);
    DrawRectangle(GetScreenWidth()/2 - 2, 0, 4, GetScreenHeight(), WHITE);

    // Draw Top and Bottom Walls
    DrawRectangle(0, 0, GetScreenWidth(), 10, WHITE);
    DrawRectangle(0, GetScreenHeight() - 10, GetScreenWidth(), 10, WHITE);

    // Draw Paddles
    DrawPaddle(pad1);
    DrawPaddle(pad2);

    // TODO: Draw Ball

    // Draw Scores
    DrawTextEx(font, score1Str, score1Pos, fontSize, fontSpacing, WHITE);
    DrawTextEx(font, score2Str, score2Pos, fontSize, fontSpacing, WHITE);

    DrawText("PRESS ENTER or TAP to JUMP to ENDING SCREEN", 130, 220, 20, WHITE);
}

// Gameplay Screen Unload logic
void UnloadGameplayScreen(void)
{
    // TODO: Unload GAMEPLAY screen variables here!
}

// Gameplay Screen should finish?
int FinishGameplayScreen(void)
{
    return finishScreen;
}