#include "Scene/SimpleFader.hpp"

#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Raw.hpp"
#include "Scene/FaderBase.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

SimpleFader::SimpleFader(sead::TaskConstructArg* arg, const char* name)
    : FaderBase(arg, ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(name))->cstr())
{
    f32 cColorElementMax2 = cColorElementMax;
    mColor.r = 0.0f;
    mColor.g = 0.0f;
    mColor.b = 0.0f;
    mColor.a = cColorElementMax2;
    mFadeOutFrames = 0x1E;
    mWaitFrames = 2;
    mFadeInFrames = 0x1E;
}

SimpleFader::~SimpleFader()
{

}
