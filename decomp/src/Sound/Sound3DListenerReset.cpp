#include "Sound/Sound3DListener.hpp"

void nw::snd::Sound3DListener::reset()
{
    mMatrix.m[2][3] = 0.0f;
    mMatrix.m[2][2] = 0.0f;
    mMatrix.m[2][1] = 0.0f;
    mMatrix.m[2][0] = 0.0f;
    mMatrix.m[1][3] = 0.0f;
    mMatrix.m[1][2] = 0.0f;
    mMatrix.m[1][1] = 0.0f;
    mMatrix.m[1][0] = 0.0f;
    mMatrix.m[0][3] = 0.0f;
    mMatrix.m[0][2] = 0.0f;
    mMatrix.m[0][1] = 0.0f;
    mMatrix.m[0][0] = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsReset = true;
}
