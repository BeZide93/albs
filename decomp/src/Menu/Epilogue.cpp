#include "Menu/Epilogue.hpp"

#include "Actor/EventPlayer.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Epilogue::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void Epilogue::enterEnd()
{

}

void Epilogue::enterWait()
{
    mWaitFrames = 0;
}

void Epilogue::enterInput()
{
    takeInput();
}

void Epilogue::executeEnd()
{

}

void Epilogue::executeWait()
{
    s32 waitFrames = (u16)(mWaitFrames + 1);
    mWaitFrames = waitFrames;
    if ((u32)waitFrames < 0xB4) return;
    mStateMachine.change(cState_Input);
}

Epilogue::Epilogue()
    : LayoutWindow(1)
{
    s32 layoutName[3];
    mStateMachine.mOwner = NULL;
    mWaitFrames = 0;
    sAreTextCommandsDynamic = true;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Ed_EpilogueT");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(1);
    layout->addTrack(0, "In", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, layout);
    mTouchArea->mButtons = 0xF601B;
    TouchArea* touchArea2 = mTouchArea;
    s32 flags = touchArea2->mFlags & ~1;
    touchArea2->mFlags = flags;
    mTouchArea->mFlags = flags | 2;
    addTouchArea(mTouchArea);
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &Epilogue::enterWait, &Epilogue::executeWait, NULL);
    mStateMachine.registerState(cState_Input, "cState_Input", &Epilogue::enterInput, &Epilogue::executeInput, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &Epilogue::enterEnd, &Epilogue::executeEnd, NULL);
    mStateMachine.change(cState_Wait);
    sAreTextCommandsDynamic = false;
}
