#include "EnemyState.h"

const float AttackRange = 150.0f;
const float LoseAttackRange = 200.0f;

EEnemyState EnemyState::GetNextState(EEnemyState CurrentState, bool bHasTarget, float Distance)
{
    if (!bHasTarget)
    {
        return EEnemyState::Idle;
    }

    if (Distance <= AttackRange)
    {
        return EEnemyState::Attack;
    }

    if (CurrentState == EEnemyState::Attack && Distance <= LoseAttackRange)
    {
        return EEnemyState::Attack;
    }

    return EEnemyState::Chase;
}
