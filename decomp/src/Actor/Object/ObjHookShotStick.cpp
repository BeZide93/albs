#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void ObjHookShot::executeStick()
{
    sead::Vector3f toStart;
    sead::Vector3f prevStart;
    sead::Vector3f move;
    f32 x;
    f32 speed;
    f32 y;
    moveTip();
    prevStart = mChainStartPosition;
    f32 deltaX = mTipPosition.x - mChainStartPosition.x;
    f32 deltaZ = mTipPosition.z - mChainStartPosition.z;
    if (mShadowLinkId == 0 && sPlayerMgr->isOnRaft()) {
        speed = 0.08f;
    } else {
        speed = mIsLv2 ? 0.4f : 0.25f;
    }
    f32 length = __builtin_sqrtf(deltaX * deltaX + deltaZ * deltaZ) - speed;
    s32 isAtEnd = 0;
    if (length <= 0.0f) {
        length = 0.0f;
        isAtEnd = 1;
    }
    toStart.setSub(mChainStartPosition, mTipPosition);
    toStart.y = 0.0f;
    setLength(&toStart, length);
    y = mChainStartPosition.y;
    mChainStartPosition.setAdd(mTipPosition, toStart);
    mChainStartPosition.y = y;
    move.setSub(mChainStartPosition, prevStart);
    s32 shadowLinkId = mShadowLinkId;
    if (shadowLinkId == 0) {
        sPlayerMgr->moveByHookShot(&move);
    } else {
        Actor* owner = sActorMgr->mTable.findById(shadowLinkId);
        EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(owner);
        if (!enemyShadowLink) {
            mIsDead = true;
            return;
        }
        enemyShadowLink->moveByHookShot(&move);
    }
    if (isAtEnd == 0) {
        sSoundMgr->playPlayerSE("SE_PL_HookShot_RETURN", NULL);
        return;
    }
    mStateMachine.change(cState_StickLast);
}
