#include "Scene/MosaicOutWhiteFader.hpp"

#include "Gfx/MosaicCapture.hpp"
#include "Heap/ExpHeap.hpp"
#include "Scene/MosaicFader.hpp"
#include "System/Startup.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void MosaicOutWhiteFader::onFadeChange(s32* change)
{
    s32 change2 = *change;
    if (change2 != 2) {
        if (change2 != 3) return;
        mCapture->sleep();
        return;
    }
    MosaicCapture* capture = mCapture;
    sead::ExpHeap* expHeap = capture->start(1, 1, true);
    expHeap->adjust();
    mCapture->mIsFadeIn = *change != 0 ? 0 : 1;
    mCapture->mStepNum = 5;
    setFadeFrames(mCapture->getFrameNum(), 2, 0xF);
}

MosaicOutWhiteFader::MosaicOutWhiteFader(sead::TaskConstructArg* arg) : MosaicFader(arg)
{
    mCapture->mFadesToBlack = false;
}

MosaicOutWhiteFader::~MosaicOutWhiteFader()
{

}
