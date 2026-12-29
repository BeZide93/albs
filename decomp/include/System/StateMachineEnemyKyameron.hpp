#pragma once

#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyLikeLikeStateBase;

void exitState(StateMachine<EnemyLikeLikeStateBase>* machine, s32 next); // 0065DF0C
void enterState(StateMachine<EnemyLikeLikeStateBase>* machine); // 0065DF78
