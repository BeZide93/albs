#include "Menu/SRCResultParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Hud/NumberWidget.hpp"
#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/SRCResult.hpp"
#include "Message/MessageWriter.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkRewardRank.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

void NumberWidget::initialize(AnimLayout* parent, const sead::SafeString& name)
{
    s32 i;
    AnimLayout* p = new AnimLayout();
    void* layout = p;
    (p)->createPart(parent, name);
    mLayout = (AnimLayout*)layout;
    mFlags |= 16;
    for (i = 0; mDigitNum > i; i++) {
        sead::FormatFixedSafeString<32> paneName("P_Num_%02d", i);
        nw::lyt::Pane* pane_ = ((AnimLayout*)layout)->findPane(paneName.cstr());
        if (pane_) {
            s32 typeInfo = pane_->getRuntimeTypeInfo();
            do {
                if ((u32)typeInfo == (u32)(s32)&sPictureTypeInfo) goto L34;
                typeInfo = field<s32>(typeInfo, 0x0);
            } while (typeInfo != 0);
        }
        pane_ = NULL;
    L34:;
        nw::lyt::Pane* pane3 = pane_;
        if (mDigitNum <= i) {
            if (pane3) {
                u8 flags = pane3->mFlags;
                if ((flags & 1) != 0) pane_->mFlags = flags & 0xFE;
            }
        } else {
            nw::lyt::Material* material = pane3->getMaterial(0);
            s32 ptrNum = mMaterials.mPtrNum;
            if (ptrNum < mMaterials.mPtrNumMax) {
                mMaterials.mPtrs[ptrNum] = material;
                mMaterials.mPtrNum++;
            }
        }
    }
}

// Returns whether the number is reached.
bool NumberWidget::updateCount()
{
    s32 isDone;
    f32* p5;
    f32 x10;
    f32 textureY;
    f32 nextDigit;
    f32 x4;
    s32 framesLeft = mFramesLeft;
    if (framesLeft == 0) {
        isDone = 1;
    } else {
        s32 targetNumber = mTargetNumber;
        f32 shownNumber = mShownNumber;
        f32 step = 0.2f;
        s32 isUp = shownNumber < (f32)targetNumber ? 1 : 0;
        f32 distance = (f32)targetNumber - shownNumber;
        if (!(distance > 0.0f)) distance = -distance;
        f32 neededStep = distance / (f32)(u32)framesLeft;
        if (!(step > neededStep)) step = neededStep;
        if (!(shownNumber < (f32)targetNumber)) {
            if (!(shownNumber > (f32)targetNumber)) goto L33;
            x4 = shownNumber - step;
            if (!(x4 <= (f32)targetNumber) && !(x4 > shownNumber)) goto L32;
        } else {
            x4 = shownNumber + step;
            if (!((f32)targetNumber <= x4) && !(shownNumber > x4)) goto L32;
        }
        mShownNumber = (f32)targetNumber;
        goto L33;
    L32:;
        mShownNumber = x4;
    L33:;
        f32 number = 0.0f;
        f32 shownNumber2 = mShownNumber;
        s32 i = 0;
        if (!(number > shownNumber2)) number = shownNumber2;
        mShownNumber = number;
        mFramesLeft = framesLeft - 1;
        if (framesLeft != 1) {
            f32 rest = number - (f32)targetNumber;
            if ((!(-0.1f <= rest) || !(rest <= 0.1f)) && !((f32)mMaxNumber <= number)) {
                s32 whole = toInt(number);
                f32 x7 = (f32)whole;
                if (isUp == 0) {
                    if (x7 != number && !(0.0f <= number)) whole--;
                } else if (x7 != number && 0.0f <= number) {
                    whole++;
                }
                s32 shownDigitNum = mShownDigitNum;
                f32* shownDigits = mShownDigits;
                u8* digitModes = mDigitModes;
                s32 v4 = i;
                s32 j = 0;
                if (shownDigitNum != 0) {
                    do {
                        s32 v5 = (s32)(((s64)0x66666667 * whole) >> 32);
                        s32 nextWhole = (v5 >> 2) - (v5 >> 0x1F);
                        s32 digit = whole + -nextWhole * 0xA;
                        u8 mode = digitModes[v4];
                        if (mode == 0) {
                            if (digit == 0) {
                                f32* p = &shownDigits[i];
                                if (*p > 8.0f) *p = -1.0f;
                            } else if (digit == 9) {
                                f32* p2 = &shownDigits[i];
                                if (*p2 < 2.0f) *p2 = 10.0f;
                            }
                            f32* p3 = &shownDigits[i];
                            f32 p32 = *p3;
                            if (!(p32 < (f32)digit)) {
                                if (!(p32 > (f32)digit)) goto LEF;
                                nextDigit = p32 - 0.2f;
                                if (!(nextDigit <= (f32)digit) && !(nextDigit > p32)) goto LEE;
                            } else {
                                nextDigit = p32 + 0.2f;
                                if (!((f32)digit <= nextDigit) && !(p32 > nextDigit)) goto LEE;
                            }
                            *p3 = (f32)digit;
                            goto LEF;
                        LEE:;
                            *p3 = nextDigit;
                        LEF:;
                            f32* p4 = &shownDigits[i];
                            f32 x9 = *p4 - (f32)digit;
                            if (x9 >= -0.1f && x9 <= 0.1f) *p4 = (f32)digit;
                        } else {
                            if (mode == 1) {
                                s32 v8 = (s32)(((s64)0x66666667 * toInt(number)) >> 32);
                                s32 v9 = -((v8 >> 2) - (v8 >> 0x1F));
                                p5 = &shownDigits[i];
                                x10 = (f32)(toInt(number) + v9 * 0xA) + (number - (f32)toInt(number));
                            } else {
                                p5 = &shownDigits[i];
                                x10 = (f32)digit;
                            }
                            *p5 = x10;
                        }
                        s32 ptrNum = mMaterials.mPtrNum;
                        f32 shownDigits2 = shownDigits[i];
                        s32 shownDigit = toInt(shownDigits2);
                        if ((f32)shownDigit != shownDigits2 && !(0.0f <= shownDigits2)) shownDigit--;
                        s32 v11 = j;
                        f32 fraction = shownDigits2 - (f32)shownDigit;
                        if (ptrNum > v11) {
                            void* material = (u32)ptrNum > (u32)v11 ? mMaterials.mPtrs[j] : NULL;
                            if (shownDigit < 9) {
                                if (shownDigit < -1) shownDigit = -1;
                                f32 x12 = (f32)shownDigit;
                                if (fraction < 0.0f) {
                                    fraction = 0.0f;
                                } else if (fraction > 1.0f) {
                                    fraction = 1.0f;
                                }
                                textureY = 0.09f + (x12 + fraction) * 0.09f;
                            } else {
                                if (fraction < 0.0f) {
                                    fraction = 0.0f;
                                } else if (fraction > 1.0f) {
                                    fraction = 1.0f;
                                }
                                textureY = fraction * 0.09f;
                            }
                            field<f32>(field<s32>(material, 0x7C), ((u32)(field<s32>(material, 0x74) << 0x1E) >> 0x19) + 0x4) = textureY;
                            field<u8>(material, 0x9E) &= 0xFB;
                        }
                        number *= 0.1f;
                        i++;
                        j++;
                        v4++;
                        whole = nextWhole;
                    } while (i != shownDigitNum);
                }
                if (mPlaysSounds == 1) {
                    s32 soundIndex = *mDigitModes;
                    if (isUp == 0) {
                        soundIndex = soundIndex != 0 ? 4 : 3;
                    } else if (soundIndex != 0) {
                        soundIndex = 1;
                    }
                    holdSE(*((u32)mSoundIdNum > (u32)soundIndex ? &mSoundIds[soundIndex] : mSoundIds), NULL);
                }
                return false;
            }
        }
        f32 x18 = (f32)targetNumber;
        bool playsSounds = mPlaysSounds;
        f32 x19 = (f32)mMaxNumber;
        if (!(x18 < x19)) x18 = x19;
        mShownNumber = x18;
        mFramesLeft = i;
        if (playsSounds == 1) {
            s32 soundIdNum = mSoundIdNum;
            s32 v14 = isUp != 0 ? 2 : 5;
            playSE(*((u32)soundIdNum > (u32)v14 ? &mSoundIds[v14] : mSoundIds), NULL);
        }
        setNumber(mTargetNumber);
        isDone = 1;
    }
    return isDone;
}

void SRCResult::enterCounting()
{
    mRewardCounter->startCount(mReward, 0, 0x78);
    s32 rupeeNum = mRupeeNum;
    mRupeeCounter->startCount(rupeeNum, mReward + rupeeNum, 0x78);
}

void NumberWidget::startCount(s32 from, s32 to, s32 frames)
{
    mTargetNumber = to;
    s32 i = 0;
    s32 rest = from;
    mShownNumber = (f32)from;
    if (from == to) {
        mFramesLeft = i;
    } else {
        mFramesLeft = frames;
    }
    setNumber(from);
    s32 v4 = i;
    s32 shownDigitNum = mShownDigitNum;
    f32* shownDigits = mShownDigits;
    if (shownDigitNum != 0) {
        do {
            f32* shownDigit = &shownDigits[v4];
            s32 v5 = (s32)(((s64)0x66666667 * rest) >> 32);
            v4++;
            s32 v6 = (v5 >> 2) - (v5 >> 0x1F);
            s32 digit = rest + -v6 * 0xA;
            rest = v6;
            *shownDigit = (f32)digit;
        } while (v4 != shownDigitNum);
    }
    s32 digitModeNum = mDigitModeNum;
    u8* digitModes = mDigitModes;
    f32 distance = (f32)(to - from);
    if (!(distance > 0.0f)) distance = -distance;
    f32 speed = distance / (f32)(u32)frames;
    if (digitModeNum != 0) {
        s32 v8 = i;
        do {
            if (speed <= 0.2f) {
                digitModes[i] = v8;
            } else if (speed <= 0.5f) {
                digitModes[i] = 1;
            } else {
                digitModes[i] = 2;
            }
            speed *= 0.1f;
            i++;
        } while (i != digitModeNum);
    }
}

void SRCResult::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void SRCResult::startIn()
{
    InOutWidget::startIn();
    mRewardCounter->setNumber(mReward);
    mRupeeCounter->setNumber(mRupeeNum);
    s32 rank = getShadowLinkRewardRank(mReward);
    if (rank == 1 || rank == 2 || rank == 3) {
        mLevelAnim.mLayout = mLayout;
        mLevelAnim.mIndex = rank + 4;
        mLevelAnim.mMode = 0;
    } else {
        mLevelAnim.mLayout = mLayout;
        mLevelAnim.mIndex = 4;
        mLevelAnim.mMode = 0;
    }
    mLevelAnim.play(1.0f);
    mStateMachine.change(cState_Counting);
    mClothesAnim.setFrame((f32)(u32)(sPlayerMgr->getItemLevel(0x1F) - 2));
}

void SRCResult::executeCounting()
{
    s32 isRewardDone = mRewardCounter->updateCount();
    if ((mRupeeCounter->updateCount() & isRewardDone) != 0) mStateMachine.change(cState_Finished);
    sMenuMgr->mShownRupeeNum = toInt(mRupeeCounter->mShownNumber);
}

void SRCResult::executeFinished()
{
    if (!mFinishedAnim.isPlaying()) {
        if (mIsClosing) {
            requestOut();
            return;
        }
        mStateMachine.change(cState_Idle);
    }
}

void SRCResult::show(s32 reward, bool isClosing)
{
    mReward = reward;
    s32 rupeeNum = sPlayerMgr->getRupeeNum();
    mRupeeNum = rupeeNum;
    if (mPlusRupeePane) {
        s32 reward2 = mReward;
        MessageWriter* plusRupeeWriter = mPlusRupeeWriter;
        s32 addedRupees = mRupeeCounter->mMaxNumber - rupeeNum;
        if (reward2 < addedRupees) addedRupees = reward2;
        plusRupeeWriter->mNumbers[0] = addedRupees;
        mPlusRupeeWriter->start(mPlusRupeeMessage);
        MessageWriter* plusRupeeWriter2 = mPlusRupeeWriter;
        nw::lyt::Pane* plusRupeePane = mPlusRupeePane;
        plusRupeeWriter2->mDrawnLineNum = 0;
        plusRupeeWriter2->mDrawnPauseNum = 0;
        MessageWriter* plusRupeeWriter3 = mPlusRupeeWriter;
        vcall<void>(plusRupeePane, 0x60, (s32)plusRupeeWriter3->mText, 0, plusRupeeWriter3->mTextSize >> 1);
    }
    mIsClosing = isClosing;
    mNextState = 1;
}

void SRCResult::enterFinished()
{
    mFinishedAnim.play(1.0f);
}

void SRCResult::executeIdle()
{

}

SRCResult::SRCResult()
    : LayoutWindow(0)
{
    mStateMachine.mOwner = NULL;
    mRewardCounter = new NumberWidget(3);
    mRupeeCounter = new NumberWidget(4);
    mPlusRupeeWriter = new MessageWriter(0x400, NULL, false);
    mPlusRupeePane = NULL;
    void* p4 = operator new(16);
    if (p4) {
        field<s32>(p4, 0x0) = 0;
        field<s32>(p4, 0x4) = 0;
        field<s32>(p4, 0xC) = -1;
        field<s32>(p4, 0x8) = 0;
    } else {
        p4 = NULL;
    }
    mPlusRupeeMessage = (MessageInfo*)p4;
    mLevelAnim.mMode = 0;
    mLevelAnim.mIndex = -1;
    mLevelAnim.mFrame = 0.0f;
    mLevelAnim.mLayout = NULL;
    mFinishedAnim.mMode = 0;
    mFinishedAnim.mIndex = -1;
    mFinishedAnim.mFrame = 0.0f;
    mFinishedAnim.mLayout = NULL;
    mClothesAnim.mMode = 0;
    mClothesAnim.mIndex = -1;
    mClothesAnim.mFrame = 0.0f;
    mClothesAnim.mLayout = NULL;
    mIsClosing = false;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Counting, "cState_Counting", &SRCResult::enterCounting, &SRCResult::executeCounting, NULL);
    mStateMachine.registerState(cState_Finished, "cState_Finished", &SRCResult::enterFinished, &SRCResult::executeFinished, NULL);
    mStateMachine.registerState(cState_Idle, "cState_Idle", NULL, &SRCResult::executeIdle, NULL);
    init(sSRCResultTName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(8);
    for (s32 i = 0; i < 4; i++) {
        layout->addTrack(i, sSRCResultTAnimNames[i].cstr(), NULL);
    }
    for (s32 j = 0; j < 4; j++) {
        layout->addTrack(j + 4, sSRCResultTLevelAnimNames[j], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 2;
    mOutMode = 0;
    mFinishedAnim.mLayout = layout;
    mFinishedAnim.mIndex = 1;
    mFinishedAnim.mMode = 0;
    mClothesAnim.mLayout = layout;
    mClothesAnim.mIndex = 3;
    mClothesAnim.mMode = 0;
    mRewardCounter->initialize(layout, sSRCResultTRewardPartName);
    mRewardCounter->mPlaysSounds = false;
    addWidget(mRewardCounter);
    mRupeeCounter->initialize(layout, sSRCResultTRupeePartName);
    addWidget(mRupeeCounter);
    nw::lyt::Pane* pane = layout->findPane("T_PlusRupee_00");
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L18C;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L18C:;
    mPlusRupeePane = pane;
    if (pane) sMessageMgr->getMessage(mPlusRupeeMessage, sSRCResultTName, (const char*)field<s32>(pane, 0xA8));
    addToDrawList(2);
}
