#include <iostream>
#include <memory>
#include <vector>
#include <limits>

#include "Vector.h"
#include "DashCharges.h"
#include "EnemyState.h"
#include "Inventory.h"
#include "ActionSystem/Action.h"
#include "ActionSystem/ActionComponent.h"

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
const char* ToString(EHitDirection Direction)
{
    switch (Direction)
    {
    case EHitDirection::Front: return "Front";
    case EHitDirection::Back: return "Back";
    case EHitDirection::Left: return "Left";
    case EHitDirection::Right: return "Right";
    default: return "Unknown";
    }
}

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

void TestIsOnRightSide()
{
    const Vec2 ViewerPosition = {0.0f, 0.0f};
    const Vec2 LookingAlongX = {1.0f, 0.0f};
    const Vec2 LookingAlongY = {0.0f, 1.0f};

    std::cout << std::boolalpha;
    std::cout << "1. Looking +X, target (0, 4)   = " << IsOnRightSide(ViewerPosition, LookingAlongX, {0.0f, 4.0f}) << " (expected true: right)\n";
    std::cout << "2. Looking +X, target (0, -4)  = " << IsOnRightSide(ViewerPosition, LookingAlongX, {0.0f, -4.0f}) << " (expected false: left)\n";
    std::cout << "3. Looking +X, target (3, 2)   = " << IsOnRightSide(ViewerPosition, LookingAlongX, {3.0f, 2.0f}) << " (expected true: ahead and to the right)\n";
    std::cout << "4. Looking +X, target (-3, -1) = " << IsOnRightSide(ViewerPosition, LookingAlongX, {-3.0f, -1.0f}) << " (expected false: behind and to the left)\n";
    std::cout << "5. Looking +Y, target (-2, 0)  = " << IsOnRightSide(ViewerPosition, LookingAlongY, {-2.0f, 0.0f}) << " (expected true: right)\n";
    std::cout << "6. Looking +Y, target (2, 0)   = " << IsOnRightSide(ViewerPosition, LookingAlongY, {2.0f, 0.0f}) << " (expected false: left)\n";
}

void TestGetHitDirection()
{
    const Vec2 DefenderPosition = {0.0f, 0.0f};
    const Vec2 DefenderForward = {1.0f, 0.0f};

    std::cout << "1. Attacker (3, 0)   = " << ToString(GetHitDirection(DefenderPosition, DefenderForward, {3.0f, 0.0f})) << " (expected Front)\n";
    std::cout << "2. Attacker (-2, 0)  = " << ToString(GetHitDirection(DefenderPosition, DefenderForward, {-2.0f, 0.0f})) << " (expected Back)\n";
    std::cout << "3. Attacker (0, 4)   = " << ToString(GetHitDirection(DefenderPosition, DefenderForward, {0.0f, 4.0f})) << " (expected Right)\n";
    std::cout << "4. Attacker (0, -4)  = " << ToString(GetHitDirection(DefenderPosition, DefenderForward, {0.0f, -4.0f})) << " (expected Left)\n";
    std::cout << "5. Attacker (3, 1)   = " << ToString(GetHitDirection(DefenderPosition, DefenderForward, {3.0f, 1.0f})) << " (expected Front: dot 0.95)\n";
    std::cout << "6. Attacker (1, 3)   = " << ToString(GetHitDirection(DefenderPosition, DefenderForward, {1.0f, 3.0f})) << " (expected Right: dot 0.32)\n";
    std::cout << "7. Attacker (-1, -3) = " << ToString(GetHitDirection(DefenderPosition, DefenderForward, {-1.0f, -3.0f})) << " (expected Left: dot -0.32)\n";
}

struct Target
{
    Vec2 Position;
    bool bIsAlive;
};

int FindClosestAliveTarget(Vec2 PlayerPosition, const std::vector<Target>& Targets)
{
    int ClosestIndex = -1;
    float ClosestDistanceSquared = std::numeric_limits<float>::max();

    for (int i = 0; i < static_cast<int>(Targets.size()); ++i)
    {
        if (!Targets[i].bIsAlive) continue;

        const float DistanceSquared = DistSquared(PlayerPosition, Targets[i].Position);
        if (DistanceSquared < ClosestDistanceSquared)
        {
            ClosestDistanceSquared = DistanceSquared;
            ClosestIndex = i;
        }
    }

    return ClosestIndex;
}

void TestFindClosestAliveTarget()
{
    const Vec2 PlayerPosition = {0.0f, 0.0f};

    const std::vector<Target> Empty;
    const std::vector<Target> AllDead = {{{1.0f, 0.0f}, false}, {{2.0f, 0.0f}, false}};
    const std::vector<Target> OneAlive = {{{5.0f, 0.0f}, false}, {{3.0f, 4.0f}, true}};
    const std::vector<Target> ClosestIsDead = {{{1.0f, 0.0f}, false}, {{6.0f, 0.0f}, true}, {{0.0f, 4.0f}, true}};

    std::cout << "1. Empty list        = " << FindClosestAliveTarget(PlayerPosition, Empty) << " (expected -1)\n";
    std::cout << "2. All dead          = " << FindClosestAliveTarget(PlayerPosition, AllDead) << " (expected -1)\n";
    std::cout << "3. One alive         = " << FindClosestAliveTarget(PlayerPosition, OneAlive) << " (expected 1)\n";
    std::cout << "4. Closest is dead   = " << FindClosestAliveTarget(PlayerPosition, ClosestIsDead) << " (expected 2: distance 4, not the dead one at 1)\n";
}

void TestGetLookAtYaw()
{
    const Vec2 Origin = {2.0f, 2.0f};

    std::cout << "1. Target (2, 5)   = " << GetLookAtYaw(Origin, {2.0f, 5.0f}) << " (expected 90: right)\n";
    std::cout << "2. Target (-1, 2)  = " << GetLookAtYaw(Origin, {-1.0f, 2.0f}) << " (expected 180: behind)\n";
    std::cout << "3. Target (5, 5)   = " << GetLookAtYaw(Origin, {5.0f, 5.0f}) << " (expected 45: ahead and to the right)\n";
    std::cout << "4. Target (2, -1)  = " << GetLookAtYaw(Origin, {2.0f, -1.0f}) << " (expected -90: left)\n";
    std::cout << "5. Target (2, 2)   = " << GetLookAtYaw(Origin, {2.0f, 2.0f}) << " (expected 0: same point, no real direction)\n";
}

void TestGetYawDelta()
{
    std::cout << "1. 10 -> 60     = " << GetYawDelta(10.0f, 60.0f) << " (expected 50: right)\n";
    std::cout << "2. 170 -> -170  = " << GetYawDelta(170.0f, -170.0f) << " (expected 20: right, across the back)\n";
    std::cout << "3. -170 -> 170  = " << GetYawDelta(-170.0f, 170.0f) << " (expected -20: left, across the back)\n";
    std::cout << "4. 90 -> 90     = " << GetYawDelta(90.0f, 90.0f) << " (expected 0)\n";
    std::cout << "5. -90 -> 135   = " << GetYawDelta(-90.0f, 135.0f) << " (expected -135: left is shorter than 225 right)\n";
}

void TestRotateTowards()
{
    const float Speed = 90.0f;
    const float DeltaTime = 0.1f;

    std::cout << "1. 10 -> 60     = " << RotateTowards(10.0f, 60.0f, Speed, DeltaTime) << " (expected 19: one step right)\n";
    std::cout << "2. 55 -> 60     = " << RotateTowards(55.0f, 60.0f, Speed, DeltaTime) << " (expected 60: lands on the target)\n";
    std::cout << "3. 60 -> 10     = " << RotateTowards(60.0f, 10.0f, Speed, DeltaTime) << " (expected 51: one step left)\n";
    std::cout << "4. 175 -> -175  = " << RotateTowards(175.0f, -175.0f, Speed, DeltaTime) << " (expected -176: 184 written inside the range)\n";
    std::cout << "5. 184 -> -175  = " << RotateTowards(184.0f, -175.0f, Speed, DeltaTime) << " (expected -175: next frame lands on the target)\n";
}

void TestGetDirectionFromYaw()
{
    const Vec2 Ahead = GetDirectionFromYaw(0.0f);
    const Vec2 Right = GetDirectionFromYaw(90.0f);
    const Vec2 Behind = GetDirectionFromYaw(180.0f);
    const Vec2 Left = GetDirectionFromYaw(-90.0f);
    const Vec2 Diagonal = GetDirectionFromYaw(45.0f);

    std::cout << "1. Yaw 0    = (" << Ahead.x << ", " << Ahead.y << ") (expected (1, 0): ahead)\n";
    std::cout << "2. Yaw 90   = (" << Right.x << ", " << Right.y << ") (expected (0, 1): right)\n";
    std::cout << "3. Yaw 180  = (" << Behind.x << ", " << Behind.y << ") (expected (-1, 0): behind)\n";
    std::cout << "4. Yaw -90  = (" << Left.x << ", " << Left.y << ") (expected (0, -1): left)\n";
    std::cout << "5. Yaw 45   = (" << Diagonal.x << ", " << Diagonal.y << ") (expected (0.71, 0.71): ahead and to the right)\n";
    std::cout << "6. Yaw 37 there and back = " << GetLookAtYaw({0.0f, 0.0f}, GetDirectionFromYaw(37.0f)) << " (expected 37)\n";
}

void TestGetPointInFrontOf()
{
    const Vec2 First = GetPointInFrontOf({1.0f, 1.0f}, 90.0f, 2.0f);
    const Vec2 Second = GetPointInFrontOf({4.0f, 2.0f}, 180.0f, 3.0f);
    const Vec2 Third = GetPointInFrontOf({0.0f, 0.0f}, 45.0f, 2.0f);

    std::cout << "1. (1, 1) yaw 90, 2 ahead   = (" << First.x << ", " << First.y << ") (expected (1, 3))\n";
    std::cout << "2. (4, 2) yaw 180, 3 ahead  = (" << Second.x << ", " << Second.y << ") (expected (1, 2))\n";
    std::cout << "3. (0, 0) yaw 45, 2 ahead   = (" << Third.x << ", " << Third.y << ") (expected (1.41, 1.41))\n";
}

const char* ToString(EEnemyState State)
{
    switch (State)
    {
    case EEnemyState::Idle: return "Idle";
    case EEnemyState::Chase: return "Chase";
    case EEnemyState::Attack: return "Attack";
    default: return "Unknown";
    }
}

void TestGetNextState()
{
    EnemyState Brain;

    std::cout << "1. Idle,   no target, 100 = " << ToString(Brain.GetNextState(EEnemyState::Idle, false, 100.0f)) << " (expected Idle)\n";
    std::cout << "2. Idle,   target,    500 = " << ToString(Brain.GetNextState(EEnemyState::Idle, true, 500.0f)) << " (expected Chase)\n";
    std::cout << "3. Chase,  target,    150 = " << ToString(Brain.GetNextState(EEnemyState::Chase, true, 150.0f)) << " (expected Attack)\n";
    std::cout << "4. Chase,  target,    180 = " << ToString(Brain.GetNextState(EEnemyState::Chase, true, 180.0f)) << " (expected Chase)\n";
    std::cout << "5. Attack, target,    180 = " << ToString(Brain.GetNextState(EEnemyState::Attack, true, 180.0f)) << " (expected Attack)\n";
    std::cout << "6. Attack, target,    201 = " << ToString(Brain.GetNextState(EEnemyState::Attack, true, 201.0f)) << " (expected Chase)\n";
    std::cout << "7. Attack, no target, 50  = " << ToString(Brain.GetNextState(EEnemyState::Attack, false, 50.0f)) << " (expected Idle)\n";
}

void TestAreCirclesOverlapping()
{
    std::cout << std::boolalpha;
    std::cout << "1. A (0,0) r2, B (3,4) r1       = " << AreCirclesOverlapping({0.0f, 0.0f}, 2.0f, {3.0f, 4.0f}, 1.0f) << " (expected false: distance 5, radii 3)\n";
    std::cout << "2. A (1,1) r2, B (4,5) r3       = " << AreCirclesOverlapping({1.0f, 1.0f}, 2.0f, {4.0f, 5.0f}, 3.0f) << " (expected true: distance 5, radii 5, touching at one point)\n";
    std::cout << "3. A (0,0) r2, B (2.5,0) r1     = " << AreCirclesOverlapping({0.0f, 0.0f}, 2.0f, {2.5f, 0.0f}, 1.0f) << " (expected true: distance 2.5, radii 3)\n";
    std::cout << "4. A (0,0) r2, B (0,0) r1       = " << AreCirclesOverlapping({0.0f, 0.0f}, 2.0f, {0.0f, 0.0f}, 1.0f) << " (expected true: same center)\n";
    std::cout << "5. A (0,0) r0.2, B (0.5,0) r0.2 = " << AreCirclesOverlapping({0.0f, 0.0f}, 0.2f, {0.5f, 0.0f}, 0.2f) << " (expected false: distance 0.5, radii 0.4)\n";
}

void TestAreBoxesOverlapping()
{
    const Box A = {{0.0f, 0.0f}, {4.0f, 2.0f}};

    std::cout << std::boolalpha;
    std::cout << "1. B (3,5)-(6,7)     = " << AreBoxesOverlapping(A, {{3.0f, 5.0f}, {6.0f, 7.0f}}) << " (expected false: overlap in X, gap in Y)\n";
    std::cout << "2. B (3,1)-(6,3)     = " << AreBoxesOverlapping(A, {{3.0f, 1.0f}, {6.0f, 3.0f}}) << " (expected true: overlap in both)\n";
    std::cout << "3. B (5,1)-(6,3)     = " << AreBoxesOverlapping(A, {{5.0f, 1.0f}, {6.0f, 3.0f}}) << " (expected false: gap in X, overlap in Y)\n";
    std::cout << "4. B (-6,0)-(-4,2)   = " << AreBoxesOverlapping(A, {{-6.0f, 0.0f}, {-4.0f, 2.0f}}) << " (expected false: B entirely to the left)\n";
    std::cout << "5. B (4,2)-(6,3)     = " << AreBoxesOverlapping(A, {{4.0f, 2.0f}, {6.0f, 3.0f}}) << " (expected true: touching at one corner)\n";
    std::cout << "6. B (1,0.5)-(2,1)   = " << AreBoxesOverlapping(A, {{1.0f, 0.5f}, {2.0f, 1.0f}}) << " (expected true: B inside A)\n";
}

void TestWorldToLocal()
{
    const Vec2 Origin = {10.0f, 0.0f};
    const Vec2 Forward = {0.0f, 1.0f};
    const Vec2 Right = {-1.0f, 0.0f};

    const Vec2 Targets[] = {{8.0f, 3.0f}, {11.0f, -2.0f}, {9.0f, 0.0f}, {10.0f, 0.0f}};
    const char* Expected[] = {
        "(3, 2): 3 in front, 2 to the right",
        "(-2, -1): 2 behind, 1 to the left",
        "(0, 1): right beside, 1 to the right",
        "(0, 0): same position",
    };

    for (int i = 0; i < 4; i++)
    {
        const Vec2 Local = WorldToLocal(Origin, Forward, Right, Targets[i]);
        std::cout << i + 1 << ". Target (" << Targets[i].x << ", " << Targets[i].y << ") = ("
                  << Local.x << ", " << Local.y << ")  expected " << Expected[i] << "\n";
    }
}

void TestInventoryCopy()
{
    std::cout << "1. Create A with a Katana\n";
    Inventory A("Katana");

    std::cout << "2. Copy constructor: Inventory B = A\n";
    Inventory B = A;

    std::cout << "3. Create C with a Nodachi\n";
    Inventory C("Nodachi");

    std::cout << "4. Copy assignment: C = A (C's Nodachi should die here)\n";
    C = A;

    std::cout << "5. End of scope: the three Katanas die\n";
}

void TestAction()
{
    std::cout << std::boolalpha;
    Action Sprint("Sprint");

    std::cout << "1. TryStart = " << Sprint.TryStart() << " (expected true)\n";
    std::cout << "2. TryStart = " << Sprint.TryStart() << " (expected false: already running)\n";
    std::cout << "3. IsRunning = " << Sprint.IsRunning() << " (expected true)\n";
    Sprint.Stop();
    std::cout << "4. IsRunning = " << Sprint.IsRunning() << " (expected false)\n";
    Sprint.Stop();
    std::cout << "5. Stop again: nothing printed above (already stopped)\n";
}

void TestReflect()
{
    const Vec2 Cases[][2] = {
        {{3.0f, -2.0f}, {0.0f, 1.0f}},
        {{3.0f, -2.0f}, {-1.0f, 0.0f}},
        {{0.0f, -5.0f}, {0.0f, 1.0f}},
        {{3.0f, 0.0f}, {0.0f, 1.0f}},
    };
    const char* Expected[] = {
        "(3, 2): floor, bounces up",
        "(-3, -2): wall on the right, bounces left",
        "(0, 5): falls straight down, comes straight back up",
        "(3, 0): moves along the floor, nothing changes",
    };

    for (int i = 0; i < 4; i++)
    {
        const Vec2 Result = Reflect(Cases[i][0], Cases[i][1]);
        std::cout << i + 1 << ". (" << Result.x << ", " << Result.y << ")  expected " << Expected[i] << "\n";
    }
}

void TestActionComponent()
{
    std::cout << std::boolalpha;
    ActionComponent Component;
    Component.AddAction("Sprint");
    Component.AddAction("Attack");

    std::cout << "1. Start Sprint = " << Component.StartActionByName("Sprint") << " (expected true)\n";
    std::cout << "2. Start Sprint = " << Component.StartActionByName("Sprint") << " (expected false: already running)\n";
    std::cout << "3. Start Attack = " << Component.StartActionByName("Attack") << " (expected true: actions are independent)\n";
    std::cout << "4. Start Fly = " << Component.StartActionByName("Fly") << " (expected false: does not exist)\n";

    Component.StopActionByName("Sprint");
    std::cout << "5. Start Sprint after Stop = " << Component.StartActionByName("Sprint") << " (expected true)\n";

    const Action* Sprint = Component.GetAction("Sprint");
    std::cout << "6. GetAction Sprint running = " << (Sprint != nullptr && Sprint->IsRunning()) << " (expected true)\n";
    std::cout << "7. GetAction Fly is null = " << (Component.GetAction("Fly") == nullptr) << " (expected true)\n";

    Component.StopActionByName("Fly");
    std::cout << "8. Stop Fly: no crash, nothing printed above\n";
}

int main()
{
    TestActionComponent();

    return 0;
}
