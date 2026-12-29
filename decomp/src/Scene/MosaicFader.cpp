#include "Scene/MosaicFader.hpp"

#include "Gfx/MosaicCapture.hpp"
#include "Heap/ExpHeap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void MosaicFader::onFadeChange(s32* change)
{
    s32 state = *change;
    if (state != 0) {
        if (state != 1) {
            if (state == 2) goto LF;
            if (state != 3) return;
        }
        mCapture->sleep();
        return;
    }
LF:;
    MosaicCapture* capture = mCapture;
    sead::ExpHeap* captureHeap = capture->start(1, 1, true);
    captureHeap->adjust();
    mCapture->mIsFadeIn = *change == 0 ? 1 : 0;
    mCapture->mStepNum = 5;
    s32 mosaicFrames = mCapture->getFrameNum();
    setFadeFrames(mosaicFrames, 2, mosaicFrames + 8);
}

MosaicFader::~MosaicFader()
{

}
