#include "Scene/StageMosaicOutWhiteFader.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/MosaicCapture.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StageMosaicFader.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Startup.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void StageMosaicOutWhiteFader::onFadeChange(s32* change)
{
    s32 state = *change;
    if (state == 0) {
        mCapture->sleep();
        return;
    }
    if (state != 2) return;
    sead::Heap* captureHeap = sStageMgr->mCaptureHeap;
    captureHeap->freeAll();
    mCapture->mMosaicHeap = captureHeap;
    MosaicCapture* capture = mCapture;
    sead::ExpHeap* expHeap = capture->start(1, 1, true);
    expHeap->adjust();
    mCapture->mIsFadeIn = false;
    mCapture->mStepNum = 5;
    mCapture->getFrameNum();
    setFadeFrames(0xF, 2, 0x1E);
}

StageMosaicOutWhiteFader::StageMosaicOutWhiteFader(sead::TaskConstructArg* arg) : StageMosaicFader(arg)
{
    mCapture->mFadesToBlack = false;
}

StageMosaicOutWhiteFader::~StageMosaicOutWhiteFader()
{

}
