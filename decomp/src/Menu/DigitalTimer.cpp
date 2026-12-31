#include "Menu/DigitalTimer.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Message/MessageWriter.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays10.hpp"
#include "Types.hpp"

extern s32 data_006A5F2C;
extern s32 data_006A5F30;
extern s32 data_006A5F34;
extern s32 data_006A5F38;
extern u8 data_006A5F3C[];

s32 MiniGameMgr::toCentiseconds(s32 frames)
{
    s32 wholeSeconds = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)frames)) >> 32) >> 5;
    f32 exact = (f32)(u32)((frames + (wholeSeconds - (wholeSeconds << 4) << 2)) * 0x64) * 0.016666668f;
    s32 result = toInt(exact);
    if ((f32)result != exact && 0.0f <= exact) result++;
    return (s16)result;
}

s32 MiniGameMgr::toSeconds(s32 frames)
{
    return (s16)toInt((f32)(u32)frames * 0.016666668f);
}

void DigitalTimer::updateWait()
{
    s32 secondsBefore = (u32)((s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)mFrames)) >> 32) << 0x13) >> 0x18;
    updateText();
    if ((u32)secondsBefore <= 5 && (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)mFrames)) >> 32) >> 5 < (u32)secondsBefore) {
        mCountAnim.play(1.0f);
        sSoundMgr->playSE(sead::SafeString("SE_S_COUNT"), NULL);
    }
    s32 outTimer = mOutTimer;
    if (outTimer >= 0) {
        outTimer--;
        mOutTimer = outTimer;
        if (outTimer < 0) requestOut();
    }
}

void DigitalTimer::updateText()
{
    MessageInfo messageInfo;
    s32 frames;
    s32 seconds;
    s32 centiseconds;
    if (mTimerPane) {
        if (mGetTime[0] == 0) {
            s32 getTime = mGetTime[1];
            if ((getTime & 1) == 0 || getTime == 0) return;
        }
        MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
        if (sMiniGameMgr2->mKind != cMiniGameKind_Kokko) {
            frames = mFrames;
        } else {
            frames = pcall<s32>(sMiniGameMgr2, (void*)mGetTime);
            mFrames = frames;
        }
        if (0xEA60 <= (u32)frames) {
            seconds = 0x3E7;
            centiseconds = 0x63;
        } else {
            seconds = MiniGameMgr::toSeconds(frames);
            centiseconds = MiniGameMgr::toCentiseconds(mFrames);
        }
        messageInfo.mText = NULL;
        messageInfo.mFile = NULL;
        messageInfo.mIndex = -1;
        messageInfo.mSize = 0;
        sMessageMgr->getMessage(&messageInfo, sDigitalTimerLayoutName, (const char*)field<s32>(mTimerPane, 0xA8));
        if (messageInfo.mText) {
            mWriter->mNumbers[0] = seconds;
            mWriter->mNumbers[1] = centiseconds;
            mWriter->start(&messageInfo);
            nw::lyt::Pane* timerPane = mTimerPane;
            MessageWriter* writer = mWriter;
            writer->mDrawnLineNum = 0;
            writer->mDrawnPauseNum = 0;
            MessageWriter* writer2 = mWriter;
            vcall<void>(timerPane, 0x60, (s32)writer2->mText, 0, writer2->mTextSize >> 1);
        }
    }
}

// Chooses which function of MiniGameMgr gives the time.
void DigitalTimer::open(bool countsUp)
{
    s32 function;
    s32 adjust;
    mOutTimer = -1;
    if (countsUp) {
        function = data_006A5F2C;
        adjust = data_006A5F30;
    } else {
        function = data_006A5F34;
        adjust = data_006A5F38;
    }
    mGetTime[1] = adjust;
    mGetTime[0] = function;
    updateText();
    mNextState = 1;
}

DigitalTimer::DigitalTimer()
    : LayoutWindow(0)
{
    mCountAnim.mMode = 0;
    mCountAnim.mIndex = -1;
    mCountAnim.mFrame = 0.0f;
    mCountAnim.mLayout = NULL;
    mTimerPane = NULL;
    mWriter = new MessageWriter(0x400, NULL, false);
    copy<2>((void*)mGetTime, (void*)data_006A5F3C);
    mFrames = 0;
    mOutTimer = -1;
    init(sDigitalTimerLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    for (s32 i = 0; i < 3; i++) {
        layout->addTrack(i, sDigitalTimerTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 2;
    mCountAnim.mLayout = layout;
    mCountAnim.mIndex = 2;
    mCountAnim.mMode = 0;
    nw::lyt::Pane* pane = layout->findPane("T_Timer_00");
    if (pane) {
        s32 typeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L57;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    pane = NULL;
L57:;
    mTimerPane = pane;
    addToDrawList(2);
}

void DigitalTimer::leave()
{
    giveUpInput();
    removeFromDrawList();
}

s32 MiniGameMgr::getTime()
{
    return mTime;
}

s32 MiniGameMgr::getTimeLeft()
{
    MiniGameKind kind = mKind;
    if (kind != cMiniGameKind_None) {
        s32 timeLimit = mTimeLimit;
        if ((mTimeLimitHigh ^ (-1) | (-1) ^ timeLimit) != 0) {
            s32 time = mTime;
            if (timeLimit - time >= 0) return timeLimit - time;
        }
    }
    return 0;
}
