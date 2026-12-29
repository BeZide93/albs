#include "Actor/Object/PullSwitchBase.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

s32 PullSwitchBase::startAction(ActionInfo* info)
{
    return getAction(info);
}

bool PullSwitchBase::canPull()
{
    return true;
}

// Kind 1 is the water switch, which is held at its left or right end.
void PullSwitchBase::setup(u8 kind, f32 x, f32 y, f32 z, f32 length, f32 speed)
{
    unk475 = kind;
    mHandlePosition.x = x;
    mHandlePosition.y = y;
    mHandlePosition.z = z;
    mPrevHandlePosition.x = x;
    mPrevHandlePosition.y = y;
    mPrevHandlePosition.z = z;
    mHandleStartPosition.x = x;
    mHandleStartPosition.y = y;
    mHandleStartPosition.z = z;
    mEndPosition.x = x;
    mEndPosition.y = y;
    mEndPosition.z = z;
    mEndPosition.z = z + length;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = speed;
}

void PullSwitchBase::moveToEnd()
{
    mHandlePosition = mEndPosition;
    mPrevHandlePosition = mHandlePosition;
}

bool PullSwitchBase::onPullEnd()
{
    f32 startX = mHandleStartPosition.x;
    f32 startY = mHandleStartPosition.y;
    f32 startZ = mHandleStartPosition.z;
    f32 oldEndZ = mEndPosition.z;
    f32 speed = mVelocity.z;
    mHandlePosition.x = startX;
    mHandlePosition.y = startY;
    mHandlePosition.z = startZ;
    mPrevHandlePosition.x = startX;
    mPrevHandlePosition.y = startY;
    mPrevHandlePosition.z = startZ;
    mHandleStartPosition.x = startX;
    mHandleStartPosition.y = startY;
    mHandleStartPosition.z = startZ;
    mEndPosition.x = startX;
    mEndPosition.y = startY;
    mEndPosition.z = startZ + oldEndZ;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = speed;
    return true;
}

bool PullSwitchBase::isAtStart()
{
    return mHandlePosition.z == mHandleStartPosition.z && mHandlePosition.x == mHandleStartPosition.x ? 1 : 0;
}

PullSwitchBase::PullSwitchBase(ActorParam* param)
    : InteractActor(param)
{
    unk475 = 0;
    mHandlePosition = *&sead::Vector3f::zero;
    mPrevHandlePosition = *&sead::Vector3f::zero;
    mHandleStartPosition = *&sead::Vector3f::zero;
    f32 y = sead::Vector3f::zero.y;
    f32 x = sead::Vector3f::zero.x;
    mEndPosition.z = sead::Vector3f::zero.z;
    mEndPosition.y = y;
    mEndPosition.x = x;
    mMinFacingCos = 0.0f;
    mIsFixed = false;
}

void PullSwitchBase::getHandlePosition(sead::Vector3f* out)
{
    out->x = mHandlePosition.x;
    out->y = mHandlePosition.y;
    out->z = mHandlePosition.z;
}

bool PullSwitchBase::isHeldByPlayer()
{
    s32 isHeld;
    s32 id = mId;
    if (id == sPlayerMgr->getHeldActorId()) {
        isHeld = 1;
    } else {
        isHeld = 0;
    }
    return isHeld;
}

s32 PullSwitchBase::getHoldFrames()
{
    return 0xA;
}

void PullSwitchBase::getMove(sead::Vector3f* out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (!sEventMgr->mCurrent) out->z = mHandlePosition.z - mPrevHandlePosition.z;
}

s32 PullSwitchBase::getAction(ActionInfo* info)
{
    sead::Vector3f facing;
    sead::Vector3f direction;
    sead::Vector3f toHandle;
    f32 x;
    s32 action;
    f32 z = mHandlePosition.z;
    if (z != mEndPosition.z && z == mHandleStartPosition.z) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!(mPosition.z > sPlayerMgr2->mPlayerPosition->z)) {
            s32 playerAngle = *sPlayerMgr2->mPlayerAngle;
            facing = *&sead::Vector3f::ez;
            rotateY(&facing, playerAngle);
            toHandle.setSub(mHandlePosition, *sPlayerMgr->mPlayerPosition);
            direction = toHandle;
            direction.normalize();
            if (unk475 == 1) {
                f32 directionX = direction.x;
                f32 directionZ = direction.z;
                if (directionX * directionX + directionZ * directionZ < 4.0f) goto L49;
            }
            f32 directionY = direction.y;
            if (facing.x * direction.x + facing.y * directionY + facing.z * direction.z > mMinFacingCos) {
                if (!(directionY > 0.0f)) directionY = -directionY;
                if (directionY < 0.4f) {
                    action = 0x13;
                    return action;
                }
            }
        }
    }
L49:;
    action = 0;
    return action;
}

void PullSwitchBase::getPullPosition(sead::Vector3f* outPosition, s32* outAngle)
{
    f32 x;
    outPosition->x = mHandleStartPosition.x;
    outPosition->y = mHandleStartPosition.y;
    f32 z = mHandleStartPosition.z;
    outPosition->z = z;
    if (unk475 == 1) {
        x = outPosition->x;
        outPosition->x = sPlayerMgr->mPlayerPosition->x < mHandleStartPosition.x ? x - 1.35f : x + 1.35f;
        outPosition->z = z + 0.42f;
    } else {
        outPosition->z = z + 1.0f;
    }
    *outAngle = (s32)(s32)0x80000000;
}
