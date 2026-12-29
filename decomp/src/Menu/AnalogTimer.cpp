#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnalogTimer.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/C_006F8080.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "Types.hpp"

void AnalogTimer::executeMeter()
{
    s32 state;
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    if (sMiniGameMgr2->mKind != cMiniGameKind_Race) {
        state = mState;
        if (state != 1) {
            if (state != 3) return;
            state = (u8)mNextState;
            if (state != 3) return;
        }
        requestOut();
        return;
    }
    f32 x = sMiniGameMgr2->getProgress();
    mMeterAnim.setFrame(toInt(mMeterFrames * x));
    state = bits(x);
    if (state >= 0x3F400000) {
        state = bits(mAttentionAnim.getRate());
        if (state < 0x3F800000) mAttentionAnim.play(1.0f);
    }
}

void AnalogTimer::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void AnalogTimer::startIn()
{
    InOutWidget::startIn();
    mStateMachine.change(cState_Meter);
}

void AnalogTimer::executeTimeUp()
{
    if (mDisappearEffect.mEvent || (s32)mStateMachine.mTimer < 0x2D) return;
    requestOut();
}

void AnalogTimer::enterMeter()
{
    AnimLayout* layout = mLayout;
    s16 index = mAttentionAnim.mIndex;
    AnimLayoutTrack* tracks = layout->mTracks;
    if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
    tracks->mIsLoop = true;
    mAttentionAnim.showFirstFrame();
    mMeterAnim.showFirstFrame();
    mMeterAnim.setRate(0.0f);
}

void AnalogTimer::enterTimeUp()
{
    sead::Vector3f position;
    s32 effect[2];
    f32 x;
    AnimLayout* layout = mLayout;
    s16 index = mAttentionAnim.mIndex;
    AnimLayoutTrack* tracks = layout->mTracks;
    if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
    tracks->mIsLoop = false;
    mMeterAnim.showLastFrame();
    EventPlayer* eventPlayer = mEventPlayer;
    if (!eventPlayer->mEffects) {
        mDisappearEffect.mEvent = NULL;
        mDisappearEffect.mId = 0;
    } else {
        xlink::EventELink* event = mDisappearEffect.mEvent;
        if (event && event->mId == mDisappearEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), eventPlayer->mEffects, "DisappearTop");
        mDisappearEffect = (*(xlink::HandleELink*)effect);
    }
    nw::lyt::Pane* allPane = mAllPane;
    if (allPane) {
        f32 m = allPane->mGlobalMtx.m[0][3];
        f32 m2 = allPane->mGlobalMtx.m[1][3];
        position.z = allPane->mGlobalMtx.m[2][3];
        position.x = m;
        position.y = m2;
        xlink::EventELink* event2 = mDisappearEffect.mEvent;
        if (event2 && event2->mId == mDisappearEffect.mId) event2->setPosition(&position);
    }
}

void AnalogTimer::showTimeUp()
{
    mStateMachine.change(cState_TimeUp);
}

AnalogTimer::AnalogTimer()
    : LayoutWindow(0)
{
    s32 arg[9];
    mStateMachine.mOwner = NULL;
    mAttentionAnim.mMode = 0;
    mAttentionAnim.mIndex = -1;
    mAttentionAnim.mFrame = 0.0f;
    mAttentionAnim.mLayout = NULL;
    mMeterAnim.mMode = 0;
    mMeterAnim.mIndex = -1;
    mMeterAnim.mFrame = 0.0f;
    mMeterAnim.mLayout = NULL;
    mEventPlayer = new EventPlayer();
    mDisappearEffect.mEvent = NULL;
    mAllPane = NULL;
    mMeterFrames = 0.0f;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Meter, "cState_Meter", &AnalogTimer::enterMeter, &AnalogTimer::executeMeter, NULL);
    mStateMachine.registerState(cState_TimeUp, "cState_TimeUp", &AnalogTimer::enterTimeUp, &AnalogTimer::executeTimeUp, NULL);
    init(sAnalogTimerTLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    for (s32 i = 0; i < 4; i++) {
        layout->addTrack(i, sAnalogTimerTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mAttentionAnim.mLayout = layout;
    mAttentionAnim.mIndex = 3;
    mAttentionAnim.mMode = 0;
    mMeterAnim.mLayout = layout;
    mMeterAnim.mIndex = 2;
    mMeterAnim.mMode = 0;
    AnimLayoutTrack* tracks = layout->mTracks;
    if ((u32)layout->mTrackNum > 2) tracks = (AnimLayoutTrack*)((u8*)tracks + 0x70);
    mMeterFrames = tracks->mEndFrame;
    addToDrawList(2);
    if (sMiniGameMgr->mKind == cMiniGameKind_Race) {
        mNextState = 1;
        skipIn();
    }
    new (arg) EventPlayerArg("GameAnalogTimerTop", (EventPlayerHost*)&((C_006F8080&)*this));
    field<s32>(arg, 0xC) = (s32)&mEffectPosition;
    mEventPlayer->initialize((EventPlayerArg*)arg, NULL);
    mAllPane = layout->findPane("N_All_00");
}
