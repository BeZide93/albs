#include "Actor/TagOverwriteRestart.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

void TagOverwriteRestart::calc()
{
    if (isFlagOn(1)) {
        mIsDead = true;
    } else if (isFlagOn(0)) {
        StageMgr* sStageMgr2 = sStageMgr;
        s32 entrance = (u16)mArgs[0] | (u32)field<s32>(sStageMgr2, 0x20) >> 16 << 16;
        f32 stage = flt(sStageMgr2->mLocation.mStage);
        field<f32>(sStageMgr2, 0x24) = field<f32>(sStageMgr2, 0x18);
        (f32&)sStageMgr2->mLastEntrance.mStage = stage;
        field<s32>(sStageMgr2, 0x2C) = entrance;
        mIsDead = true;
    }
}

TagOverwriteRestart::~TagOverwriteRestart()
{

}
