#include "Scene/StageMosaicFader.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/MosaicCapture.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void StageMosaicFader::onFadeChange(s32* change)
{
    s32 state = *change;
    if (state == 0) {
        mCapture->request(1, 1);
        mCapture->mIsFadeIn = true;
        mCapture->mStepNum = 5;
    } else if (state == 2) {
        sead::Heap* captureHeap = sStageMgr->mCaptureHeap;
        captureHeap->freeAll();
        mCapture->mMosaicHeap = captureHeap;
        MosaicCapture* capture = mCapture;
        sead::ExpHeap* pictureHeap = capture->start(1, 1, true);
        pictureHeap->adjust();
        mCapture->mIsFadeIn = false;
        mCapture->mStepNum = 5;
        setFadeFrames(0xF, 2, mCapture->getFrameNum() + 8);
    }
}

StageMosaicFader::~StageMosaicFader()
{

}
