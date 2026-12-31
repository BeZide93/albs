#include "Menu/SRCResultGauge.hpp"

#include "Event/MessageFlowPlayer.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void SRCResultGauge::updateWait()
{
    f32 nextValue;
    f32 value = mValue;
    u32 targetValue = mTargetValue;
    if (toUInt(value) == (s32)targetValue) return;
    f32 sSRCResultGaugeSpeed2 = sSRCResultGaugeSpeed;
    if (!(value < (f32)(u32)targetValue)) {
        if (!(value > (f32)(u32)targetValue)) goto L26;
        nextValue = value - sSRCResultGaugeSpeed2;
        if (!(nextValue <= (f32)(u32)targetValue) && !(nextValue > value)) goto L25;
    } else {
        nextValue = value + sSRCResultGaugeSpeed2;
        if (!((f32)(u32)targetValue <= nextValue) && !(value > nextValue)) goto L25;
    }
    mValue = (f32)(u32)targetValue;
    goto L26;
L25:;
    mValue = nextValue;
L26:;
    f32 remaining = mValue - (f32)(u32)targetValue;
    if (-(sSRCResultGaugeSpeed2 * 0.5f) <= remaining && remaining <= sSRCResultGaugeSpeed2 * 0.5f) {
        mValue = (f32)(u32)targetValue;
        sSoundMgr->playSE(sead::SafeString("SE_S_CROSS_RESULT_GAUGE_FIN"), NULL);
    }
    u32 targetValue2 = mTargetValue;
    if ((f32)(u32)targetValue2 <= mValue) {
        mValue = (f32)(u32)targetValue2;
        ((u32)mAnims.mPtrNum > 1 ? (LayoutAnim*)mAnims.mPtrs[1] : NULL)->play(1.0f);
    }
    MessageWriter* messageWriter = mMessageWriter;
    if (messageWriter && mTextPane) {
        messageWriter->mNumbers[0] = toInt(mValue);
        mMessageWriter->start(mMessageInfo);
        MessageWriter* messageWriter2 = mMessageWriter;
        nw::lyt::Pane* textPane = mTextPane;
        messageWriter2->mDrawnLineNum = 0;
        messageWriter2->mDrawnPauseNum = 0;
        MessageWriter* messageWriter3 = mMessageWriter;
        vcall<void>(textPane, 0x60, (s32)messageWriter3->mText, 0, messageWriter3->mTextSize >> 1);
    }
    void* firstAnim = (void*)mAnims.mPtrNum;
    void* p = firstAnim;
    s32 frame = toInt(mValue);
    if (p) firstAnim = *mAnims.mPtrs;
    if (!p) firstAnim = NULL;
    ((LayoutAnim*)firstAnim)->setFrame(frame);
}

void SRCResultGauge::startIn()
{
    mValue = 0.0f;
    mTargetValue = 0;
    ((u32)mAnims.mPtrNum > 1 ? (LayoutAnim*)mAnims.mPtrs[1] : NULL)->showFirstFrame();
    (mAnims.mPtrNum != 0 ? (LayoutAnim*)*mAnims.mPtrs : NULL)->showFirstFrame();
    MessageWriter* messageWriter = mMessageWriter;
    if (messageWriter && mTextPane) {
        messageWriter->mNumbers[0] = toInt(mValue);
        mMessageWriter->start(mMessageInfo);
        MessageWriter* messageWriter2 = mMessageWriter;
        nw::lyt::Pane* textPane = mTextPane;
        messageWriter2->mDrawnLineNum = 0;
        messageWriter2->mDrawnPauseNum = 0;
        MessageWriter* messageWriter3 = mMessageWriter;
        vcall<void>(textPane, 0x60, (s32)messageWriter3->mText, 0, messageWriter3->mTextSize >> 1);
    }
    void* firstAnim = (void*)mAnims.mPtrNum;
    s32 frame = toInt(mValue);
    void* p = firstAnim;
    if (p) firstAnim = *mAnims.mPtrs;
    if (!p) firstAnim = NULL;
    ((LayoutAnim*)firstAnim)->setFrame(frame);
}

// Both gauges count at the same speed, which depends on the larger of the two values.
void SRCResultGauge::start(u32 value)
{
    if (value >= 0x3E7) value = 0x3E7;
    mTargetValue = value;
    f32 speed = (f32)(u32)value * 0.0055555557f;
    f32 sSRCResultGaugeSpeed2 = sSRCResultGaugeSpeed;
    if (!(speed > 0.2f)) {
        if (sSRCResultGaugeSpeed2 < 0.2f) sSRCResultGaugeSpeed2 = 0.2f;
    } else if (speed > sSRCResultGaugeSpeed2) {
        sSRCResultGaugeSpeed2 = speed;
    }
    sSRCResultGaugeSpeed = sSRCResultGaugeSpeed2;
    if ((s32)value == 0) {
        ((u32)mAnims.mPtrNum > 1 ? (LayoutAnim*)mAnims.mPtrs[1] : NULL)->play(1.0f);
        sSoundMgr->playSE(sead::SafeString("SE_S_CROSS_RESULT_GAUGE_FIN_ZERO"), NULL);
    }
}

SRCResultGauge::SRCResultGauge()
{
    mAnims.mPtrNum = 0;
    mAnims.mPtrNumMax = 0;
    mAnims.mPtrs = NULL;
    mAnims.setBuffer(2, (void*)mAnimBuffer);
    mMessageWriter = NULL;
    mTextPane = NULL;
    void* p = operator new(16);
    if (p) {
        field<s32>(p, 0x0) = 0;
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0xC) = -1;
        field<s32>(p, 0x8) = 0;
    }
    mMessageInfo = (MessageInfo*)p;
    mValue = 0.0f;
    mTargetValue = 0;
}
