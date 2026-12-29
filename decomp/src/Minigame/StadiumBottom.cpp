#include "Minigame/StadiumBottom.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

extern s32 data_006F27C4;

void StadiumBottom::updateWait()
{
    s8 isInvalid = mIsInvalid;
    if (!sEventMgr->mCurrent) {
        if (isInvalid == 0) {
            mValidAnim.mMode = 2;
            mValidAnim.play(1.0f);
            mIsInvalid = 1;
        }
    } else if (isInvalid == 1) {
        mValidAnim.mMode = 0;
        mValidAnim.play(1.0f);
        mIsInvalid = 0;
    }
}

StadiumBottom::StadiumBottom()
    : LayoutWindow(0)
{
    mValidAnim.mMode = 0;
    mValidAnim.mIndex = -1;
    mValidAnim.mFrame = 0.0f;
    mValidAnim.mLayout = NULL;
    mIsInvalid = 0;
    ((void (*)(s32, s32, s32))data_006F27C4)((s32)this, (s32)&sStadiumBLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(1);
    layout->addTrack(0, "Valid", NULL);
    mValidAnim.mLayout = layout;
    mValidAnim.mIndex = 0;
    mValidAnim.mMode = 0;
    mValidAnim.showLastFrame();
    mPriority = 64;
    addToDrawList(4);
}
