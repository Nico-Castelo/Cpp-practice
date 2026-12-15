#pragma once

enum class EEnemyState
{
    Idle,
    Chase,
    Attack
};

class EnemyState
{
public:
    
    EEnemyState GetNextState(EEnemyState CurrentState, bool bHasTarget, float Distance);
};
