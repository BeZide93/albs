#include "Actor/Boss/MediumGanonBallRally.hpp"
#include "Actor/Boss/ObjMediumGanonBall.hpp"
#include "Types.hpp"

f32 ObjMediumGanonBall::getRallyRate()
{
    f32 rallyNum = (f32)mRallyNum;
    return rallyNum / (f32)getGanonBallRallyMax(mLevel);
}
