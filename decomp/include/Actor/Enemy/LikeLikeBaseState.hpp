#pragma once

#include "Types.hpp"

enum LikeLikeBaseState
{
    cLikeLikeBaseState_Walk = 0,
    cLikeLikeBaseState_GoHome = 1,
    cLikeLikeBaseState_ChasePlayer = 2,
    cLikeLikeBaseState_AttackPlayer = 3,
    cLikeLikeBaseState_EatStart = 4,
    cLikeLikeBaseState_Eat = 5,
    cLikeLikeBaseState_Spit = 6,
    cLikeLikeBaseState_Run = 7,
    cLikeLikeBaseState_Reaction = 8,
    cLikeLikeBaseState_Die = 9,
};
