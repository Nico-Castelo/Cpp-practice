#include <iostream>
#include <memory>
#include "Vector.h"
#include "DashCharges.h"

struct Player
{
    int Health = 100;
};

struct Enemy
{
    std::weak_ptr<Player> Target;
    
    void Attack()
    {
       if (std::shared_ptr<Player> Locked = Target.lock())
       {
           Locked->Health -= 10;
           std::cout << "Target health: " << Locked->Health << "\n";
       }
       else
       {
           std::cout << "Enemy has no target\n";
       }
    }
};

float ApplyGravity(float Velocity, float Gravity, float DeltaTime)
{
    return Velocity + Gravity * DeltaTime;
}

bool CanJump(bool bJumpPressed, float PositionY, float GroundY)
{
    return bJumpPressed && IsOnGround(PositionY, GroundY);
}

bool TryJump(float& Velocity, bool bJumpPressed, float PositionY, float GroundY, float JumpSpeed)
{
    if (!CanJump(bJumpPressed, PositionY, GroundY)) return false;

    Velocity = -JumpSpeed;
    return true;
}

float Move(float PositionY, float VelocityY, float DeltaTime)
{
    return PositionY + VelocityY * DeltaTime;
}

void PrintFrame(float PositionY, float VelocityY, int Frame)
{
    std::cout << "Frame: " << Frame << " " << PositionY << " and " << VelocityY << "\n";
}

void TestDashCharges()
{
    const int MaxDashCharges = 2;
    const float DashFullRefillDelay = 3.0f;

    DashCharges Dash(MaxDashCharges, DashFullRefillDelay);

    std::cout << std::boolalpha;
    std::cout << "1.  GetCharges(0)   = " << Dash.GetCharges(0.0f) << "    (expected 2)\n";
    std::cout << "2.  TryUse(1)       = " << Dash.TryUse(1.0f) << " (expected true)\n";
    std::cout << "3.  TryUse(2)       = " << Dash.TryUse(2.0f) << " (expected true)\n";
    std::cout << "4.  TryUse(3)       = " << Dash.TryUse(3.0f) << " (expected false)\n";
    std::cout << "5.  GetCharges(4)   = " << Dash.GetCharges(4.0f) << "    (expected 0)\n";
    std::cout << "6.  GetCharges(5)   = " << Dash.GetCharges(5.0f) << "    (expected 2)\n";
    std::cout << "7.  TryUse(5.5)     = " << Dash.TryUse(5.5f) << " (expected true)\n";
    std::cout << "8.  TryUse(6)       = " << Dash.TryUse(6.0f) << " (expected true)\n";
    std::cout << "9.  GetCharges(8.9) = " << Dash.GetCharges(8.9f) << "    (expected 0)\n";
    std::cout << "10. GetCharges(9)   = " << Dash.GetCharges(9.0f) << "    (expected 2)\n";
}

int main()
{
    const Vec2 EnemyPosition = {2.0f, 1.0f};
    const Vec2 EnemyForward = {1.0f, 0.0f};
    const float MinDot = 0.71f;

    std::cout << std::boolalpha;
    std::cout << IsInViewCone(EnemyPosition, EnemyForward, {5.0f, 1.0f}, MinDot) << "\n";   // expected true: straight ahead
    std::cout << IsInViewCone(EnemyPosition, EnemyForward, {5.0f, 5.0f}, MinDot) << "\n";   // expected false: ahead, but outside the cone
    std::cout << IsInViewCone(EnemyPosition, EnemyForward, {0.0f, 1.0f}, MinDot) << "\n";   // expected false: behind
    
    return 0;
}
