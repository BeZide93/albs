#include "Actor/Object/ObjMeganeLava.hpp"
#include "Event/CameraEvent.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjMeganeLava::executeEvent()
{
    u32 frames = mFrames;
    if ((s32)frames == 0) {
        if (mCameraEvent->requestEnd(0x3C)) {
            mFrames = 0xF0;
            mStateMachine.change(cState_Eruption);
        }
    } else {
        mFrames = (s32)frames - 1;
        playSE2(sead::SafeString("SE_EVENT_VOLCANO"), NULL);
    }
}

void ObjMeganeLava::enterEvent()
{
    mFrames = 0xF0;
    mIsEventRequested = false;
    playAnim(1);
}
