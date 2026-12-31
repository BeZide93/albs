#include "Actor/EventPlayer.hpp"
#include "Menu/EmptyFunction.hpp"
#include "Menu/SRCRecordPanel.hpp"
#include "Types.hpp"

void SRCRecordPanel::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void SRCRecordPanel::startWait()
{

}

void SRCRecordPanel::onHidden()
{
    mLoopAnim.stop();
    if (!mText) return;
    func_005452D4();
}

void SRCRecordPanel::executeOpen()
{
    if (!mOpenAnim.isPlaying()) {
        mLoopAnim.play(1.0f);
        mStateMachine.change(0);
    }
}

void SRCRecordPanel::executeWait()
{

}

SRCRecordPanel::SRCRecordPanel() : mText(NULL) {}
