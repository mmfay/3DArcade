// pong.cpp
#include "pong.h"
#include <string>

// width, height, depth
static const Vector3 PADDLE_SIZE = { 0.5f, 2.0f, 0.5f };
static const Vector3 WALL_SIZE = { 8.0f, 0.5f, 0.5f };
static const float   BALL_RADIUS = 0.3f;

// checks if up key is pressed for left paddle (W)
static bool IsUpPressedLeft() {
    return IsKeyDown(KEY_W);
}
// checks if down key is pressed for left paddle (S)
static bool IsDownPressedLeft() {
    return IsKeyDown(KEY_S);
}
// checks if up key is pressed for right paddle (Up Arrow)
static bool IsUpPressedRight() {
    return IsKeyDown(KEY_UP);
}
// checks if down key is pressed for right paddle (Down Arrow)
static bool IsDownPressedRight() {
    return IsKeyDown(KEY_DOWN);
}
// checks if ball is scored, meaning it made it past a paddle
static bool IsBallScored(PongState &pong) {
	return pong.ballPos.x > 4.0f || pong.ballPos.x < -4.0f;
}
// makes a Paddle Box
static BoundingBox MakePaddleBox(const Vector3& center) {
    Vector3 half = {
        PADDLE_SIZE.x * 0.5f,
        PADDLE_SIZE.y * 0.5f,
        PADDLE_SIZE.z * 0.5f
    };

    BoundingBox box;
    box.min = {
        center.x - half.x,
        center.y - half.y,
        center.z - half.z
    };
    box.max = {
        center.x + half.x,
        center.y + half.y,
        center.z + half.z
    };
    return box;
}
// makes a Wall
static BoundingBox MakeWall(const Vector3& center) {
    Vector3 half = {
        WALL_SIZE.x * 0.5f,
        WALL_SIZE.y * 0.5f,
        WALL_SIZE.z * 0.5f
    };

    BoundingBox box;
    box.min = {
        center.x - half.x,
        center.y - half.y,
        center.z - half.z
    };
    box.max = {
        center.x + half.x,
        center.y + half.y,
        center.z + half.z
    };
    return box;
}

// checks for intersection w/ left paddle
static bool IsIntersectionLeft(PongState &pong) {
    BoundingBox leftBox = MakePaddleBox(pong.leftPaddlePos);
    return CheckCollisionBoxSphere(leftBox, pong.ballPos, BALL_RADIUS);
}
// checks for intersection w/ right paddle
static bool IsIntersectionRight(PongState &pong) {
    BoundingBox rightBox = MakePaddleBox(pong.rightPaddlePos);
    return CheckCollisionBoxSphere(rightBox, pong.ballPos, BALL_RADIUS);
}
// reset game after a point
static void resetGame(PongState &pong) {
	pong.leftPaddlePos  = { -4.0f, 1.0f, 0.0f }; // left side
    pong.rightPaddlePos = {  4.0f, 1.0f, 0.0f }; // right side
	pong.ballPos = { 0.0f, 1.0f, 0.0f }; // middle pos
}
// checks for intersection w/ top wall
static bool IsIntersectionTopWall(PongState &pong) {
	BoundingBox topWall = MakeWall(pong.topWallPos);
	return CheckCollisionBoxSphere(topWall, pong.ballPos, BALL_RADIUS);
}
// checks for intersection w/ bottom wall
static bool IsIntersectionBottomWall(PongState &pong) {
	return true;
}
// init pong game, positions of paddles/ball, speed, score
void InitPong(PongState &pong, int screenWidth, int screenHeight) {
    (void)screenWidth;
    (void)screenHeight;

    // Center paddles vertically at y = 1.0 (half of height = 2.0)
	// (x,y,z)
    pong.leftPaddlePos  = { -4.0f, 1.0f, 0.0f }; // left side
    pong.rightPaddlePos = {  4.0f, 1.0f, 0.0f }; // right side
	pong.ballPos = { 0.0f, 1.0f, 0.0f }; // middle pos

    pong.leftPaddleSpeed  = 3.0f;  // units per second
    pong.rightPaddleSpeed = 3.0f;  // units per second
	pong.ballSpeed = 2.0f;

	pong.topWallPos = { 0.0f, 4.0f, 0.0f };
	//pong.bottomWallPos = { 1.0f, 8.0f, 0.0f };

	pong.leftScore = 0;
	pong.rightScore = 0;
}

// each frame checks for updates to be made, basically the game logic
void UpdatePong(PongState &pong, GameScreen &currentScreen, int screenWidth, int screenHeight) {
    (void)screenWidth;
    (void)screenHeight;

    if (IsKeyPressed(KEY_ESCAPE)) {
        currentScreen = SCREEN_MENU;
        return;
    }

    float dt = GetFrameTime();
	pong.ballPos.x += pong.ballSpeed * dt;
	pong.ballPos.y += pong.ballSpeed * dt;
	if (IsIntersectionLeft(pong)) {
		pong.ballSpeed = -(pong.ballSpeed);
	}
	if (IsIntersectionRight(pong)) {
		pong.ballSpeed = -(pong.ballSpeed);
	}
	if (IsIntersectionTopWall(pong)) {
		pong.ballSpeed = -(pong.ballSpeed);
	}

    // Move LEFT paddle up/down along Y axis
    if (IsUpPressedLeft()) {
        pong.leftPaddlePos.y += pong.leftPaddleSpeed * dt;
    }
    if (IsDownPressedLeft()) {
        pong.leftPaddlePos.y -= pong.leftPaddleSpeed * dt;
    }

	// Move RIGHT paddle up/down along Y axis
    if (IsUpPressedRight()) {
        pong.rightPaddlePos.y += pong.rightPaddleSpeed * dt;
    }
    if (IsDownPressedRight()) {
        pong.rightPaddlePos.y -= pong.rightPaddleSpeed * dt;
    }

    // Clamp vertical position
    const float minY = 0.0f;  // just above ground
    const float maxY = 4.0f;  // arbitrary top
    if (pong.leftPaddlePos.y < minY) pong.leftPaddlePos.y = minY;
    if (pong.leftPaddlePos.y > maxY) pong.leftPaddlePos.y = maxY;
	if (pong.rightPaddlePos.y < minY) pong.rightPaddlePos.y = minY;
    if (pong.rightPaddlePos.y > maxY) pong.rightPaddlePos.y = maxY;

	if (IsBallScored(pong)) {
		if (pong.ballPos.x > 4.0f) pong.leftScore++;
		if (pong.ballPos.x < -4.0f) pong.rightScore++;
		resetGame(pong);
	}
	
	
}

// draws the pong game based on the state of everything specified so far. Redraws every frame.
void DrawPong(const PongState &pong, int screenWidth, int screenHeight) {
    ClearBackground(BLACK);

    Camera3D camera = { 0 };
    camera.position   = { 6.0f, 4.0f, 6.0f };
    camera.target     = { 0.0f, 1.0f, 0.0f };
    camera.up         = { 0.0f, 1.0f, 0.0f };
    camera.fovy       = 90.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    BeginMode3D(camera);
        DrawGrid(20, 1.0f);

        // Left paddle
        DrawCube(pong.leftPaddlePos,
                 PADDLE_SIZE.x,
                 PADDLE_SIZE.y,
                 PADDLE_SIZE.z,
                 RAYWHITE);

        DrawCubeWires(pong.leftPaddlePos,
                      PADDLE_SIZE.x,
                      PADDLE_SIZE.y,
                      PADDLE_SIZE.z,
                      BLACK);

        // Right paddle (static)
        DrawCube(pong.rightPaddlePos,
                 PADDLE_SIZE.x,
                 PADDLE_SIZE.y,
                 PADDLE_SIZE.z,
                 RAYWHITE);

        DrawCubeWires(pong.rightPaddlePos,
                      PADDLE_SIZE.x,
                      PADDLE_SIZE.y,
                      PADDLE_SIZE.z,
                      BLACK);

		DrawCube(pong.topWallPos,
				 WALL_SIZE.x,
				 WALL_SIZE.y,
				 WALL_SIZE.z,
				 RAYWHITE);

		DrawCubeWires(pong.topWallPos,
				 WALL_SIZE.x,
				 WALL_SIZE.y,
				 WALL_SIZE.z,
				 BLACK);

		float ballRadius = 0.3f;
		DrawSphere(pong.ballPos, BALL_RADIUS, YELLOW);
		DrawSphereWires(pong.ballPos, BALL_RADIUS, 8, 8, BLACK);
    EndMode3D();
	std::string score = std::to_string(pong.leftScore) + "-" + std::to_string(pong.rightScore);
	DrawText(score.c_str(),20,20,24, RAYWHITE);
    DrawText("Left paddle: W/S", 20, 70, 20, LIGHTGRAY);
    DrawText("Right paddle: Up/Down", 20, 90, 20, LIGHTGRAY);

}
