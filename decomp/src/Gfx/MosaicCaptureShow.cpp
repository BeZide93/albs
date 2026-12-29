#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MosaicCapture.hpp"
#include "Gfx/TaskRender.hpp"
#include "Types.hpp"

// Shows the step of the mosaic that is done and goes on to the next one.
void MosaicCapture::showStep()
{
    CaptureTexture* textures[2];
    if ((u8)mStateMachine.mState == 2 && (u8)mStripsLeft == 0) {
        u8 stepNum = mStepNum;
        u8 step = mStep;
        if (stepNum != step) {
            s32 nextStep = (u8)(step + 1);
            mStep = nextStep;
            if (nextStep == stepNum) sTaskRender->setWorldHidden(false, true);
            CaptureTexture* mosaicTextures = mMosaicTextures[0];
            mStripsLeft = 8;
            textures[0] = mosaicTextures;
            textures[1] = mMosaicTextures[1];
            convertTextures((CaptureTexture**)textures);
        }
    }
}
