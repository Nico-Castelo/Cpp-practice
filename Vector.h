#pragma once

struct Vec2
{
    float x;
    float y;
};

struct Box
{
    Vec2 Min;
    Vec2 Max;
};

constexpr float SmallNumber = 1.e-8f;

enum class EHitDirection
{
    Front,
    Back,
    Left,
    Right
};

// ---------- Operadores ----------
Vec2 operator+(Vec2 a, Vec2 b);
Vec2 operator-(Vec2 a, Vec2 b);
Vec2 operator*(Vec2 v, float s);
Vec2 operator/(Vec2 v, float s);
Vec2& operator+=(Vec2& a, Vec2 b);

// ---------- Básicas ----------
Vec2 GetVector(Vec2 a, Vec2 b);
Vec2 GetZeroVector();
float LengthSquared(Vec2 a);
float Length(Vec2 a);
Vec2 Normalize(Vec2 A);
Vec2 ClampLength(Vec2 v, float maxLength);
float Dot(Vec2 A, Vec2 B);
float Cross(Vec2 A, Vec2 B);

// ---------- Herramientas ----------
float Dist(Vec2 a, Vec2 b);
float DistSquared(Vec2 a, Vec2 b);
Vec2 MoveTowards(Vec2 current, Vec2 target, float speed, float deltaTime);

// ---------- Ángulos ----------
float RadiansToDegrees(float Radians);
float DegreesToRadians(float Degrees);
Vec2 GetDirectionFromYaw(float Yaw);
Vec2 GetPointInFrontOf(Vec2 Origin, float Yaw, float Distance);
float GetLookAtYaw(Vec2 Origin, Vec2 Target);
float NormalizeYaw(float Yaw);
float GetYawDelta(float CurrentYaw, float TargetYaw);
float RotateTowards(float CurrentYaw, float TargetYaw, float Speed, float DeltaTime);

// ---------- Mecánicas ----------
bool IsOnSight(Vec2 enemyPos, Vec2 playerPos, float detectionRadius);
bool IsInViewCone(Vec2 ViewerPosition, Vec2 ViewerForward, Vec2 TargetPosition, float MinDot);
Vec2 WorldToLocal(Vec2 Origin, Vec2 Forward, Vec2 Right, Vec2 Target);
bool CanBlock(Vec2 DefenderPosition, Vec2 DefenderForward, Vec2 AttackerPosition);
bool IsOnRightSide(Vec2 ViewerPosition, Vec2 ViewerForward, Vec2 TargetPosition);
EHitDirection GetHitDirection(Vec2 DefenderPosition, Vec2 DefenderForward, Vec2 AttackerPosition);
bool AreCirclesOverlapping(Vec2 CenterA, float RadiusA, Vec2 CenterB, float RadiusB);
bool AreBoxesOverlapping(Box BoxA, Box BoxB);
Vec2 Reflect(Vec2 Velocity, Vec2 WallNormal);

// ---------- Interpolación ----------
float Lerp(float a, float b, float t);
Vec2 Lerp2D(Vec2 a, Vec2 b, float t);
float InterpTo(float current, float target, float speed, float deltaTime);
Vec2 InterpTo2D(Vec2 current, Vec2 target, float speed, float deltaTime);

// ---------- Movimiento 1D ----------
float Accelerate(float velocity, float direction, float acceleration, float maxSpeed, float deltaTime);
float ApplyFriction(float velocity, float friction, float deltaTime);
float UpdateVelocity(float velocity, float direction, float deltaTime);
bool IsOnGround(float positionY, float groundY);
void ClampToGround(float& positionY, float& velocityY, float groundY);

// ---------- Movimiento 2D ----------
Vec2 Accelerate2D(Vec2 velocity, Vec2 input, float acceleration, float maxSpeed, float deltaTime);
Vec2 ApplyFriction2D(Vec2 velocity, float friction, float deltaTime);
Vec2 UpdateVelocity2D(Vec2 velocity, Vec2 input, float deltaTime);
