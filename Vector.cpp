#include "Vector.h"
#include <cmath>
#include <algorithm>
#include <numbers>

// ---------- Operadores ----------

Vec2 operator+(Vec2 a, Vec2 b)
{
    return {a.x + b.x, a.y + b.y};
}

Vec2 operator-(Vec2 a, Vec2 b)
{
    return {a.x - b.x, a.y - b.y};
}

Vec2 operator*(Vec2 v, float s)
{
    return {v.x * s, v.y * s};
}

Vec2 operator/(Vec2 v, float s)
{
    return {v.x / s, v.y / s};
}

Vec2& operator+=(Vec2& a, Vec2 b)
{
    a.x += b.x;
    a.y += b.y;
    return a;
}

// ---------- Básicas ----------

// La flecha que va de a hasta b (destino - origen)
Vec2 GetVector(Vec2 a, Vec2 b)
{
    return b - a;
}

Vec2 GetZeroVector()
{
    return {0.0f, 0.0f};
}

float LengthSquared(Vec2 a)
{
    return (a.x * a.x) + (a.y * a.y);
}

float Length(Vec2 a)
{
    return std::sqrt(LengthSquared(a));
}

// Deja la flecha midiendo 1, apuntando igual
Vec2 Normalize(Vec2 A)
{
    const float SquaredLength = LengthSquared(A);

    if (SquaredLength < SmallNumber) return GetZeroVector();

    // Una división y dos multiplicaciones en vez de dos divisiones
    const float InvLength = 1.0f / std::sqrt(SquaredLength);

    return A * InvLength;
}

// Si la flecha mide más que maxLength, la recorta a maxLength apuntando igual
Vec2 ClampLength(Vec2 v, float maxLength)
{
    float lengthSquared = LengthSquared(v);

    if (lengthSquared <= maxLength * maxLength) return v;

    float length = std::sqrt(lengthSquared);

    // La parte de la flecha que nos quedamos
    float scale = maxLength / length;

    return v * scale;
}

float Dot(Vec2 A, Vec2 B)
{
    return A.x * B.x + A.y * B.y;
}

float Cross(Vec2 A, Vec2 B)
{
    return A.x * B.y - A.y * B.x;
}

// ---------- Herramientas ----------

float Dist(Vec2 a, Vec2 b)
{
    return Length(GetVector(a, b));
}

// Distancia al cuadrado: sin raíz, para comparar con un radio al cuadrado
float DistSquared(Vec2 a, Vec2 b)
{
    return LengthSquared(GetVector(a, b));
}

// Acerca current a target un paso de speed * deltaTime, sin pasarse
Vec2 MoveTowards(Vec2 current, Vec2 target, float speed, float deltaTime)
{
    float maxStepPerFrame = speed * deltaTime;

    Vec2 vector = GetVector(current, target);

    float distance = Length(vector);

    // Si este frame llegaríamos o nos pasaríamos, nos quedamos justo en el target
    if (distance <= maxStepPerFrame) return target;

    // La parte del camino que recorremos este frame (reaprovecha distance: sin segunda raíz)
    float scale = maxStepPerFrame / distance;

    return current + vector * scale;
}

// ---------- Ángulos ----------

float RadiansToDegrees(float Radians)
{
    return Radians * 180.0f / std::numbers::pi_v<float>;
}

float DegreesToRadians(float Degrees)
{
    return Degrees * std::numbers::pi_v<float> / 180.0f;
}

Vec2 GetDirectionFromYaw(float Yaw)
{
    const float YawRadians = DegreesToRadians(Yaw);
    
    return { std::cos(YawRadians), std::sin(YawRadians) };
}

Vec2 GetPointInFrontOf(Vec2 Origin, float Yaw, float Distance)
{
    return Origin + GetDirectionFromYaw(Yaw) * Distance;
}

float GetLookAtYaw(Vec2 Origin, Vec2 Target)
{
    Vec2 Direction = GetVector(Origin, Target);
    
    const float YawRadians = std::atan2(Direction.y, Direction.x);

    return RadiansToDegrees(YawRadians);
}

float NormalizeYaw(float Yaw)
{
    if (Yaw > 180.0f)
    {
        Yaw -= 360.0f;
    } 
    else if (Yaw < -180.0f)
    {
        Yaw += 360.0f;
    }
    
    return Yaw;
}

float GetYawDelta(float CurrentYaw, float TargetYaw)
{
    float DeltaYaw = TargetYaw - CurrentYaw;
    
    float NormalizedYaw = NormalizeYaw(DeltaYaw);
    
    return NormalizedYaw;
}

float RotateTowards(float CurrentYaw, float TargetYaw, float Speed, float DeltaTime)
{
    const float MaxStepPerFrame = Speed * DeltaTime;
    
    const float DeltaYaw = GetYawDelta(CurrentYaw, TargetYaw);
    
    if (std::abs(DeltaYaw) <= MaxStepPerFrame)
    {
        return TargetYaw;
    }
    
    const float Step = DeltaYaw > 0.0f ? MaxStepPerFrame : -MaxStepPerFrame;

    return NormalizeYaw(CurrentYaw + Step);
}

// ---------- Mecánicas ----------

bool IsOnSight(Vec2 enemyPos, Vec2 playerPos, float detectionRadius)
{
    return DistSquared(enemyPos, playerPos) < detectionRadius * detectionRadius;
}

bool IsInViewCone(Vec2 ViewerPosition, Vec2 ViewerForward, Vec2 TargetPosition, float MinDot)
{
    const Vec2 DirectionToTarget = Normalize(GetVector(ViewerPosition, TargetPosition));

    return Dot(DirectionToTarget, ViewerForward) >= MinDot;
}

Vec2 WorldToLocal(Vec2 Origin, Vec2 Forward, Vec2 Right, Vec2 Target)
{
    Vec2 ToTarget = Target - Origin;
    
    float ForwardDot = Dot(ToTarget, Forward);
    
    float RightDot = Dot(ToTarget, Right);
    
    return Vec2{ForwardDot, RightDot};
}

bool CanBlock(Vec2 DefenderPosition, Vec2 DefenderForward, Vec2 AttackerPosition)
{
    constexpr float BlockMinDot = 0.2f;
    
    return IsInViewCone(DefenderPosition, DefenderForward, AttackerPosition, BlockMinDot);
}

bool IsOnRightSide(Vec2 ViewerPosition, Vec2 ViewerForward, Vec2 TargetPosition)
{
    const Vec2 DirectionToTarget = GetVector(ViewerPosition, TargetPosition);
    
    return Cross(ViewerForward, DirectionToTarget) > 0.0f;
}

EHitDirection GetHitDirection(Vec2 DefenderPosition, Vec2 DefenderForward, Vec2 AttackerPosition)
{
    constexpr float FrontBackMinDot = 0.71f;
    
    const Vec2 DirectionToAttacker = Normalize(GetVector(DefenderPosition, AttackerPosition));
    
    const float DotProduct = Dot(DirectionToAttacker, DefenderForward);
    
    if (DotProduct >= FrontBackMinDot) return EHitDirection::Front;
    if (DotProduct <= -FrontBackMinDot) return EHitDirection::Back;
    
    return IsOnRightSide(DefenderPosition, DefenderForward, AttackerPosition) ? EHitDirection::Right : EHitDirection::Left;
}

bool AreCirclesOverlapping(Vec2 CenterA, float RadiusA, Vec2 CenterB, float RadiusB)
{
    const float RadiiSum = RadiusA + RadiusB;
    return DistSquared(CenterA, CenterB) <= RadiiSum * RadiiSum;
}

bool AreBoxesOverlapping(Box BoxA, Box BoxB)
{
    bool OverlapX = BoxB.Min.x <= BoxA.Max.x && BoxA.Min.x <= BoxB.Max.x;
    bool OverlapY = BoxB.Min.y <= BoxA.Max.y && BoxA.Min.y <= BoxB.Max.y;
    
    return OverlapX && OverlapY;
}

Vec2 Reflect(Vec2 Velocity, Vec2 WallNormal)
{
    const float IntoWallAmount = Dot(Velocity, WallNormal);
    
    const Vec2 VelocityIntoWall = WallNormal * IntoWallAmount;
    
    return Velocity - VelocityIntoWall * 2.0f;
}

// ---------- Interpolación ----------

float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

Vec2 Lerp2D(Vec2 a, Vec2 b, float t)
{
    return a + (b - a) * t;
}

float InterpTo(float current, float target, float speed, float deltaTime)
{
    float t = speed * deltaTime;
    
    t = std::clamp(t, 0.0f, 1.0f);
    
    return Lerp(current, target, t);
}

Vec2 InterpTo2D(Vec2 current, Vec2 target, float speed, float deltaTime)
{
    float t = speed * deltaTime;
    
    t = std::clamp(t, 0.0f, 1.0f);
    
    return Lerp2D(current, target, t);
}

// ---------- Movimiento 1D ----------

float Accelerate(float velocity, float direction, float acceleration, float maxSpeed, float deltaTime)
{
    velocity += direction * acceleration * deltaTime;

    return std::clamp(velocity, -maxSpeed, maxSpeed);
}

float ApplyFriction(float velocity, float friction, float deltaTime)
{
    float frictionStep = friction * deltaTime;

    if (std::abs(velocity) <= frictionStep) return 0.0f;

    if (velocity > 0.0f) return velocity - frictionStep;

    return velocity + frictionStep;
}

float UpdateVelocity(float velocity, float direction, float deltaTime)
{
    float acceleration = 600.0f;
    float friction = 900.0f;
    float maxSpeed = 300.0f;

    if (direction != 0.0f)
    {
        return Accelerate(velocity, direction, acceleration, maxSpeed, deltaTime);
    }

    return ApplyFriction(velocity, friction, deltaTime);
}

bool IsOnGround(float positionY, float groundY)
{
    return positionY >= groundY;
}

void ClampToGround(float& positionY, float& velocityY, float groundY)
{
    if (IsOnGround(positionY, groundY))
    {
        positionY = groundY;
        velocityY = 0.0f;
    }
}

// ---------- Movimiento 2D ----------

Vec2 Accelerate2D(Vec2 velocity, Vec2 input, float acceleration, float maxSpeed, float deltaTime)
{
    Vec2 clampedInput = ClampLength(input, 1.0f);

    velocity += clampedInput * acceleration * deltaTime;

    return ClampLength(velocity, maxSpeed);
}

// La fricción en 2D: acercar la velocidad al cero sin pasarse
Vec2 ApplyFriction2D(Vec2 velocity, float friction, float deltaTime)
{
    return MoveTowards(velocity, GetZeroVector(), friction, deltaTime);
}

Vec2 UpdateVelocity2D(Vec2 velocity, Vec2 input, float deltaTime)
{
    float acceleration = 600.0f;
    float friction = 900.0f;
    float maxSpeed = 300.0f;

    // Equivalente 2D de "direction != 0": hay input si la flecha mide algo
    if (LengthSquared(input) > 0.0f)
    {
        return Accelerate2D(velocity, input, acceleration, maxSpeed, deltaTime);
    }

    return ApplyFriction2D(velocity, friction, deltaTime);
}
