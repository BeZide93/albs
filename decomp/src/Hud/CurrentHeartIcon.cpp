#include "Hud/CurrentHeartIcon.hpp"

#include "Actor/EventPlayer.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays3.hpp"
#include "Types.hpp"

bool CurrentHeartIcon::isInDone()
{
    if ((mHeartFlags & 2) != 0 && ((LayoutAnim*)&mInMode)->getFrame() < 16 && (((LayoutAnim*)&mInMode)->getFrame() & 3) == 0) playRecoverSE();
    return InOutWidget::isInDone();
}

void SoundMgr::playHeartRecover()
{
    mSEPlayer->playHeartRecover();
}

void CurrentHeartIcon::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void CurrentHeartIcon::setActive(bool isActive, f32 rate)
{
    if ((mHeartFlags & 1) == isActive) return;
    if (!isActive) {
        mActiveAnim.mLayout = mLayout;
        mActiveAnim.mIndex = 9;
        mActiveAnim.mMode = 0;
    } else {
        mActiveAnim.mLayout = mLayout;
        mActiveAnim.mIndex = 0xA;
        mActiveAnim.mMode = 0;
    }
    mWaitAnim.play(0.0f);
    mActiveAnim.play(rate);
    mHeartFlags |= 1;
}

void CurrentHeartIcon::startWait()
{
    LayoutWidget::startWait();
    s32 heartFlags = mHeartFlags & ~6;
    mHeartFlags = heartFlags;
    if ((heartFlags & 1) == 0) {
        mActiveAnim.mLayout = mLayout;
        mActiveAnim.mIndex = 9;
        mActiveAnim.mMode = 0;
        mWaitAnim.play(0.0f);
        mActiveAnim.play(1.0f);
        mHeartFlags |= 1;
        return;
    }
    mActiveAnim.mLayout = mLayout;
    mActiveAnim.mIndex = 0xA;
    mActiveAnim.mMode = 0;
    mActiveAnim.play(1.0f);
    mActiveAnim.finish();
    mWaitAnim.play(0.0f);
}

void CurrentHeartIcon::startIn()
{
    InOutWidget::startIn();
    mStateMachine.change(cState_Wait);
}

void CurrentHeartIcon::enterUp()
{
    mHeartFlags &= ~4;
    mLifeAnim.stop();
    s32 animIndex = mLife << 1;
    mLifeAnim.mLayout = mLayout;
    mLifeAnim.mIndex = animIndex;
    mLifeAnim.mMode = 2;
    mLifeAnim.play(mLifeAnimRate);
    playRecoverSE();
}

void CurrentHeartIcon::enterWait()
{

}

void CurrentHeartIcon::executeUp()
{
    if (mLifeAnim.isDone()) {
        mLife++;
        mStateMachine.change(cState_Wait);
    }
}

void CurrentHeartIcon::executeDown()
{
    if (mLifeAnim.isDone()) {
        mLife--;
        mStateMachine.change(cState_Wait);
    }
}

void CurrentHeartIcon::executeWait()
{
    f32 rate;
    if (mActiveAnim.isDone()) {
        rate = 1.0f;
    } else {
        rate = 0.0f;
    }
    mWaitAnim.setRate(rate);
}

CurrentHeartIcon::CurrentHeartIcon(AnimLayout* parent, const sead::SafeString& name)
{
    AnimLayout* layout;
    mActiveAnim.mMode = 0;
    mActiveAnim.mIndex = -1;
    mActiveAnim.mFrame = 0.0f;
    mActiveAnim.mLayout = NULL;
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    mLifeAnim.mMode = 0;
    mLifeAnim.mIndex = -1;
    mLifeAnim.mFrame = 0.0f;
    mLifeAnim.mLayout = NULL;
    unk80.mMode = 0;
    unk80.mIndex = -1;
    unk80.mFrame = 0.0f;
    unk80.mLayout = NULL;
    unk8C.mMode = 0;
    unk8C.mIndex = -1;
    unk8C.mFrame = 0.0f;
    unk8C.mLayout = NULL;
    mLifeAnimRate = 1.0f;
    mLife = 4;
    mHeartFlags = 1;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &CurrentHeartIcon::enterWait, &CurrentHeartIcon::executeWait, NULL);
    mStateMachine.registerState(cState_Down, "cState_Down", &CurrentHeartIcon::enterDown, &CurrentHeartIcon::executeDown, NULL);
    mStateMachine.registerState(cState_Up, "cState_Up", &CurrentHeartIcon::enterUp, &CurrentHeartIcon::executeUp, NULL);
    layout = new AnimLayout();
    (layout)->createPart(parent, name);
    mLayout = layout;
    mFlags |= 16;
    field<u8>(layout, 0x70) |= 8;
    (layout)->createTracks(0xC);
    for (s32 i = 0; i < 0xC; i++) {
        (layout)->addTrack(i, sHeartIconAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 8;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 0xB;
    mWaitAnim.mMode = 0;
}

void CurrentHeartIcon::playRecoverSE()
{
    sSoundMgr->playHeartRecover();
}
