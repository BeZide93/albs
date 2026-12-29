#include "Cutscene/DemoSetStereoParamCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetStereoParamCommand::execute(DemoMgr* demoMgr)
{
    f32 factor = mFactor;
    bool isReal = mIsReal;
    demoMgr->mCameraAnim.mParam.mStereoParam.mLevelDistance = mLevelDistance;
    demoMgr->mCameraAnim.mParam.mStereoParam.mFactor = factor;
    field<s32>(demoMgr, 0x2190) = isReal;
}
