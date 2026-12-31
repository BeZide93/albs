#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/RupeeBase.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Minigame/TagMiniGameTowerGoal.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TagMiniGameTowerGoal::executeRupee()
{
    sead::Vector3f velocity;
    sead::Vector3f target;
    sead::Vector3f rupeePosition;
    sead::Vector3f toTarget;
    f32 x;
    if (!sEventMgr->mCurrent) {
        s32 frames = mFrames;
        if (frames >= 0xF && (frames & 3) == 0 && mRupeesLeft > 0) {
            u32 angle = sPadMgr->mRandom.getU32();
            makeVector(&rupeePosition, angle, sPadMgr->mRandom.getF32() * 0.5f + 10.5f);
            rupeePosition.setAdd(rupeePosition, mStartPosition);
            target = mStartPosition;
            f32 x9 = sPadMgr->mRandom.getF32() * 2.0f;
            u32 v5 = sPadMgr->mRandom.getU32();
            target.x = target.x + x9 * (f32)(s32)((s32)(v5 & 2) - 1);
            f32 x10 = sPadMgr->mRandom.getF32() * 2.0f;
            u32 v7 = sPadMgr->mRandom.getU32();
            target.z = target.z + x10 * (f32)(s32)((s32)(v7 & 2) - 1);
            toTarget.setSub(target, rupeePosition);
            velocity = toTarget;
            velocity.normalize();
            velocity.setMul(velocity, sPadMgr->mRandom.getF32() * 0.010000005f + 0.125f);
            s32 maxKind = 5;
            s32 minKind = 0;
            velocity.y = sPadMgr->mRandom.getF32() * 0.049999952f + 0.6f;
            s16 args = mArgs[0];
            if (args == 0) {
                maxKind = 2;
            } else if (args == 1) {
                maxKind = 4;
            } else if (args == 2) {
                minKind = 3;
            }
            s32 rupeeKind = (u8)(sPadMgr->mRandom.getU32(maxKind - minKind + 1) + minKind);
            s32 rupeeValue = getRupeeValue(rupeeKind);
            if (rupeeValue <= mRupeesLeft && spawnRupee(&rupeePosition, rupeeKind, 6, &velocity, -1)) mRupeesLeft -= rupeeValue;
        }
    }
}

void TagMiniGameTowerGoal::executeFinish()
{
    if (!sEventMgr->mCurrent) {
        mStateMachine.change(cState_Rupee);
        sSoundMgr->stopSound(sead::SafeString("SE_ENV_ENEMY_ATTACK_AUDIENCE"), 0);
        s16 args = mArgs[0];
        if (args == 1) {
            sSoundMgr->playEnvSound("SE_ENV_ENEMY_ATTACK_AUDIENCE_LAST_M", NULL);
            return;
        }
        if (args == 2) {
            sSoundMgr->playEnvSound("SE_ENV_ENEMY_ATTACK_AUDIENCE_LAST_L", NULL);
            return;
        }
        sSoundMgr->playEnvSound("SE_ENV_ENEMY_ATTACK_AUDIENCE_LAST_S", NULL);
    }
}
