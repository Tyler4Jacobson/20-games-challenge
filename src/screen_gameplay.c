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
#include <time.h>
#include <math.h>

//----------------------------------------------------------------------------------
// Module Variables Definition (local)
//----------------------------------------------------------------------------------
static int framesCounter = 0;
static int finishScreen = 0;

static int speed = 0;

static Rectangle pad1, pad2;

static struct Ball
{
    int x;
    int y;
    float r; // radius
    short velX;
    short velY;
} ball;

static struct Scores
{
    int s1;
    int s2;
} scores;

typedef struct Ball Ball;
typedef struct Scores Scores;

#define UP -1
#define DOWN 1

//----------------------------------------------------------------------------------
// Gameplay Screen Functions Definition
//----------------------------------------------------------------------------------

// Gameplay Screen Initialization logic
void InitGameplayScreen(void)
{
    SetRandomSeed((unsigned int)time(NULL));

    framesCounter = 0;
    finishScreen = 0;

    speed = 5;

    // Initialize Paddles
    pad1.height = pad2.height = GetScreenHeight() / 4;
    pad1.width = pad2.width = 10;
    pad1.y = pad2.y = GetScreenHeight() / 4;
    pad1.x = 20;
    pad2.x = GetScreenWidth() - 20;

    // Initialize Ball
    ball.x = GetScreenWidth() / 2;
    ball.y = GetScreenHeight() / 2;
    ball.r = 20.0f;
    ball.velX = speed;
    ball.velY = speed;

    // Initialize Scores
    scores.s1 = scores.s2 = 0;
}

void MovePaddle(Rectangle *pad, short dir)
{
    if (pad->y + (dir * speed) < 0)
    {
        // Off top of screen
        pad->y = 0;
    }
    else if (pad->y + (dir * speed) > GetScreenHeight() - pad->height)
    {
        // Off bottom of screen
        pad->y = GetScreenHeight() - pad->height;
    }
    else
    {
        pad->y += dir * speed;
    }
}

void MoveBall(Ball *ball)
{
    Vector2 center = {ball->x, ball->y};

    if (CheckCollisionCircleRec(center, ball->r, pad1) || CheckCollisionCircleRec(center, ball->r, pad2))
    {
        ball->velX *= -1;
    }

    if (center.y < ball->r || center.y > GetScreenHeight() - ball->r)
    {
        ball->velY *= -1;
    }

    if (center.x > GetScreenWidth())
    {
        scores.s1++;
        ball->x = GetScreenWidth()/2;
        ball->y = GetScreenHeight()/2;
    }
    else if (center.x < 0)
    {
        scores.s2++;
        ball->x = GetScreenWidth()/2;
        ball->y = GetScreenHeight()/2;
    }

    ball->x = ball->x + ball->velX;
    ball->y = ball->y + ball->velY;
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
    if (IsKeyDown(KEY_W))
    {
        MovePaddle(&pad1, UP);
    }
    else if (IsKeyDown(KEY_S))
    {
        MovePaddle(&pad1, DOWN);
    }
    // Up & Down arrows for paddle 2
    if (IsKeyDown(KEY_UP))
    {
        MovePaddle(&pad2, UP);
    }
    else if (IsKeyDown(KEY_DOWN))
    {
        MovePaddle(&pad2, DOWN);
    }

    // Move Ball
    MoveBall(&ball);
}

// Drawing Paddles
void DrawPaddle(Rectangle pad)
{
    DrawRectangle(pad.x, pad.y, pad.width, pad.height, WHITE);
}

// Drawing Pong Ball
void DrawBall(Ball ball)
{
    DrawCircle(ball.x, ball.y, ball.r, WHITE);
}

// Gameplay Screen Draw logic
void DrawGameplayScreen(void)
{
    float fontSize = font.baseSize * 3.0f;
    float fontSpacing = 4;

    Vector2 score1Pos = {GetScreenWidth() / 2 - fontSize, 10};
    Vector2 score2Pos = {GetScreenWidth() / 2 + fontSpacing * 2, 10};

    char score1Str[10];
    char score2Str[10];

    sprintf(score1Str, "%d%d", scores.s1/10, scores.s1%10);
    sprintf(score2Str, "%d%d", scores.s2/10, scores.s2%10);

    // Draw Background
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), BLACK);

    // Draw Middle Strip
    DrawRectangle(GetScreenWidth() / 2 - 2, 0, 4, GetScreenHeight(), WHITE);

    // Draw Paddles
    DrawPaddle(pad1);
    DrawPaddle(pad2);

    // TODO: Draw Ball
    DrawBall(ball);

    // Draw Scores
    DrawTextEx(font, score1Str, score1Pos, fontSize, fontSpacing, WHITE);
    DrawTextEx(font, score2Str, score2Pos, fontSize, fontSpacing, WHITE);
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