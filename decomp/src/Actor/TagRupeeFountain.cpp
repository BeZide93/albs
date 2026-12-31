#include "Actor/TagRupeeFountain.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

extern u8 data_00712764[];
extern u8 data_00712768[];
extern u8 data_0071276C[];

void TagRupeeFountain::init()
{
    u32 v = sPadMgr->mRandom.getU32(mIntervalMax - mIntervalMin);
    mInterval = v + mIntervalMin;
    s32 index = 0;
    mKindIndex = 0;
    do {
        s32 kindNums = mKindNums[0];
        if ((u32)kindNums > (u32)index) {
            mKinds[index] = 0;
        } else {
            s32 v3 = kindNums + mKindNums[1];
            if ((u32)v3 > (u32)index) {
                mKinds[index] = 1;
            } else {
                s32 kindNums2 = mKindNums[2];
                if ((u32)(v3 + kindNums2) > (u32)index) {
                    mKinds[index] = 2;
                } else {
                    s32 v4 = v3 + (kindNums2 + mKindNums[3]);
                    if ((u32)v4 > (u32)index) {
                        mKinds[index] = 3;
                    } else if ((u32)(v4 + mKindNums[4]) > (u32)index) {
                        mKinds[index] = 4;
                    } else {
                        s32 kindWeights = mKindWeights[0];
                        s32 weightSum1 = mKindWeights[1] + kindWeights;
                        s32 weightSum2 = weightSum1 + mKindWeights[2];
                        s32 weightSum3 = weightSum2 + mKindWeights[3];
                        s32 weightTotal = weightSum3 + mKindWeights[4];
                        s32 weight = (s32)(((s64)((u64)(u32)sPadMgr->mRandom.getU32() * (u32)weightTotal)) >> 32);
                        mKinds[index] = (u32)weight >= (u32)weightSum3 ? 4 : ((u32)weight >= (u32)weightSum2 ? 3 : ((u32)weight >= (u32)weightSum1 ? 2 : ((u32)weight >= (u32)kindWeights ? 1 : 0)));
                    }
                }
            }
        }
        index = (u16)(index + 1);
    } while ((u32)index < 0xC8);
    s32 swapNum = 0;
    do {
        u32 swapIndex = sPadMgr->mRandom.getU32(mListNum);
        u32 swapIndex2 = sPadMgr->mRandom.getU32(mListNum);
        u8 swappedKind = mKinds[(u16)swapIndex];
        mKinds[(u16)swapIndex] = mKinds[(u16)swapIndex2];
        mKinds[(u16)swapIndex2] = swappedKind;
        swapNum = (u16)(swapNum + 1);
    } while ((u32)swapNum < 0x1F4);
}

s32 TagRupeeFountain::onSignal(s32 signal)
{
    if (signal == 0 || signal == 1) mIsOn = signal;
    return 0;
}

void TagRupeeFountain::calc()
{
    s32 angleDifference;
    sead::Vector3f velocityArg;
    sead::Vector3f direction;
    sead::Vector3f velocity;
    f32 y;
    f32 z;
    u32 angle;
    if (mIsOn) {
        s32 timer = mTimer + 1;
        s32 interval = mInterval;
        mTimer = timer;
        if ((u32)interval <= (u32)timer) {
            u32 v3 = sPadMgr->mRandom.getU32(mIntervalMax - mIntervalMin);
            s32 newInterval = v3 + mIntervalMin;
            mTimer = 0;
            s32 tryNum = 0;
            mInterval = newInterval;
            do {
                angle = sPadMgr->mRandom.getU32();
                angleDifference = mLastAngle - angle;
                s32 difference = absAngle(&angleDifference);
                if ((f32)(u32)difference * 4.656613e-10f >= 0.1f) {
                    mLastAngle = angle;
                    break;
                }
                tryNum = (u16)(tryNum + 1);
            } while ((u32)tryNum < 0x14);
            s32 upwardAngleMin = mUpwardAngleMin;
            u32 v9 = sPadMgr->mRandom.getU32(mUpwardAngleMax - upwardAngleMin);
            f32 speedMin = mSpeedMin;
            f32 speedRange = mSpeedMax - speedMin;
            s32 upwardAngle = upwardAngleMin + v9;
            f32 x2 = sPadMgr->mRandom.getF32();
            f32* p = &sSinCosTable[(angle >> 0x18) * 4];
            f32* p2 = &sSinCosTable[((u32)upwardAngle >> 0x18) * 4];
            f32 p22 = p2[3];
            f32 speed = x2 * speedRange + speedMin;
            f32 p23 = p2[2];
            f32 x4 = (p[2] + p[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * (p23 + p22 * ((f32)(u32)(upwardAngle & 0xFFFFFF) * 5.9604645e-8f));
            f32 x5 = *p2 + p2[1] * ((f32)(u32)(upwardAngle & 0xFFFFFF) * 5.9604645e-8f);
            direction.z = (*p + p[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * (p23 + p22 * ((f32)(u32)(upwardAngle & 0xFFFFFF) * 5.9604645e-8f));
            direction.x = x4;
            direction.y = x5;
            s32 kindWeights = mKindWeights[0];
            s32 weightSum1 = kindWeights + mKindWeights[1];
            s32 weightSum2 = weightSum1 + mKindWeights[2];
            s32 weightSum3 = weightSum2 + mKindWeights[3];
            u32 weight = sPadMgr->mRandom.getU32(weightSum3 + mKindWeights[4]);
            s32 kind = (u32)weightSum3 > weight ? ((u32)weightSum2 > weight ? ((u32)weightSum1 > weight ? ((u32)kindWeights <= weight ? 1 : 0) : 2) : 3) : 4;
            u16 kindIndex = mKindIndex;
            if ((u32)mListNum > kindIndex) {
                kind = mKinds[kindIndex];
                mKindIndex = kindIndex + 1;
            }
            velocity.setMul(direction, speed);
            y = velocity.y;
            z = velocity.z;
            velocityArg.x = velocity.x;
            velocityArg.y = y;
            velocityArg.z = z;
            spawnRupee(&mSpawnPosition, kind, 0xB, &velocityArg, -1);
            sSoundMgr->playSEAt("SE_Rupee_APPEAR_WATER", &mSpawnPosition);
        }
    }
}

TagRupeeFountain::TagRupeeFountain(ActorParam* param)
    : ActorBase(param)
{
    mTimer = 0;
    mInterval = 0;
    mIsOn = false;
    mIsRich = false;
    mLastAngle = 0;
    mKindIndex = 0;
    mSpawnPosition = mStartPosition;
    s32 args = (u16)mArgs[0];
    if (args != 0) args = 1;
    mIsOn = args;
    s32 args2 = (u16)param->mArgs[1];
    if (args2 != 1) args2 = 0;
    mIsRich = args2;
    mIntervalMin = 0x5A;
    mIntervalMax = 0x78;
    mUpwardAngleMin = field<s32>(args2 != 0 ? (void*)data_00712768 : (void*)sTagRupeeFountainUpwardAngles, 0x0);
    mUpwardAngleMax = field<s32>(args2 != 0 ? (void*)data_0071276C : (void*)data_00712764, 0x0);
    mSpeedMin = 0.3f;
    mSpeedMax = 0.35f;
    mKindWeights[0] = args2 != 0 ? 0x5A : 0x64;
    mKindWeights[2] = 0;
    mKindWeights[1] = args2 != 0 ? 0xA : 0;
    mKindWeights[3] = 0;
    mKindWeights[4] = 0;
    mKindNums[0] = 0;
    mKindNums[1] = args2 != 0 ? 0 : 2;
    mKindNums[2] = args2 != 0 ? 2 : 1;
    mKindNums[3] = args2 != 0 ? 1 : 0;
    mKindNums[4] = 0;
    mListNum = 0xE;
}

TagRupeeFountain::~TagRupeeFountain()
{

}
