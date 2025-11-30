// pong.h
#pragma once

#include "raylib.h"
#include "game_screens.h"

// For now, PongState doesn't need to store anything
struct PongState { 
	Vector3 leftPaddlePos;
	Vector3 rightPaddlePos;
	float leftPaddleSpeed;
	float rightPaddleSpeed;

	Vector3 ballPos;
	float ballSpeed;

	Vector3 topWallPos;
	Vector3 bottomWallPos;

	int leftScore;
	int rightScore;
};

void InitPong(PongState &pong, int screenWidth, int screenHeight);
void UpdatePong(PongState &pong, GameScreen &currentScreen, int screenWidth, int screenHeight);
void DrawPong(const PongState &pong, int screenWidth, int screenHeight);
