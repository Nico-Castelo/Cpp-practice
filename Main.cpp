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
    const float DashSecondsPerCharge = 2.0f;

    DashCharges Dash(MaxDashCharges, DashSecondsPerCharge);

    std::cout << std::boolalpha;
    std::cout << "1.  GetCharges(0)    = " << Dash.GetCharges(0.0f) << "    (expected 2)\n";
    std::cout << "2.  TryUse(1)        = " << Dash.TryUse(1.0f) << " (expected true)\n";
    std::cout << "3.  TryUse(1.5)      = " << Dash.TryUse(1.5f) << " (expected true)\n";
    std::cout << "4.  TryUse(2)        = " << Dash.TryUse(2.0f) << " (expected false)\n";
    std::cout << "5.  GetCharges(2.9)  = " << Dash.GetCharges(2.9f) << "    (expected 0)\n";
    std::cout << "6.  GetCharges(3)    = " << Dash.GetCharges(3.0f) << "    (expected 1)\n";
    std::cout << "7.  TryUse(4.9)      = " << Dash.TryUse(4.9f) << " (expected true)\n";
    std::cout << "8.  GetCharges(4.9)  = " << Dash.GetCharges(4.9f) << "    (expected 0)\n";
    std::cout << "9.  GetCharges(5)    = " << Dash.GetCharges(5.0f) << "    (expected 1)\n";
    std::cout << "10. GetCharges(20)   = " << Dash.GetCharges(20.0f) << "    (expected 2)\n";
    std::cout << "11. TryUse(20)       = " << Dash.TryUse(20.0f) << " (expected true)\n";
    std::cout << "12. GetCharges(21.9) = " << Dash.GetCharges(21.9f) << "    (expected 1)\n";
    std::cout << "13. GetCharges(22)   = " << Dash.GetCharges(22.0f) << "    (expected 2)\n";
}

void TestCanBlock()
{
    const Vec2 DefenderPosition = {0.0f, 0.0f};
    const Vec2 DefenderForward = {1.0f, 0.0f};

    std::cout << std::boolalpha;
    std::cout << "1. Attacker (3, 0)  = " << CanBlock(DefenderPosition, DefenderForward, {3.0f, 0.0f}) << " (expected true: straight ahead)\n";
    std::cout << "2. Attacker (-2, 0) = " << CanBlock(DefenderPosition, DefenderForward, {-2.0f, 0.0f}) << " (expected false: behind)\n";
    std::cout << "3. Attacker (0, 4)  = " << CanBlock(DefenderPosition, DefenderForward, {0.0f, 4.0f}) << " (expected false: exactly to the side)\n";
    std::cout << "4. Attacker (1, 4)  = " << CanBlock(DefenderPosition, DefenderForward, {1.0f, 4.0f}) << " (expected true: dot 0.24, just inside)\n";
    std::cout << "5. Attacker (1, 5)  = " << CanBlock(DefenderPosition, DefenderForward, {1.0f, 5.0f}) << " (expected false: dot 0.196, just outside)\n";
}

int main()
{
    TestCanBlock();
    
    return 0;
}
