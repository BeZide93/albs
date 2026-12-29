#include "Actor/Player/PlayerCollidersParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerColliders.hpp"
#include "Actor/Player/PlayerCollidersDelegate.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/Player/PlayerTalker.hpp"
#include "Actor/Player/PlayerTarget.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/HitKind.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// False while the player's shield has just stopped the actor.
bool startShieldCooldown(s32* actorId)
{
    s32 v = (s32)sActorMgr->mTable.findById(*actorId);
    if (v != 0) {
        s32 v2 = v;
        if (field<u8>(v, 0x396) == 0) {
            v = 1;
            field<u8>(v2, 0x396) = 0x16;
        } else {
            v = 0;
        }
    }
    return v;
}

bool PlayerColliders::onBodyContact(ContactInfo* contact)
{
    bool v;
    if ((mIsGroundBody || (contact->mOtherFlags & 0x10000) == 0) && !mHasHardHit) {
        PlayerStateMgr* stateMgr = mPlayer->mStateMgr;
        if ((u16)stateMgr->mState == 0x45) {
            v = stateMgr->isHitDuringDash(contact->mOtherFlags, contact->mOtherAttr);
            if (!v) return v;
        }
        mIsHit = true;
        mHitPosition = contact->mPosition;
        mAttackerId = contact->mOtherId;
        mHitAttr = contact->mOtherAttr;
        mHitAttribute = contact->mAttribute;
        mHitCodes = contact->mOtherFlags;
        mHasHardHit = true;
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr) {
            mAttackDirection = otherAttr->mAttackDirection;
            if (contact->mOtherAttr->mDamageKind == -1) mHasHardHit = false;
        }
        return true;
    }
    v = false;
    return v;
}

bool PlayerColliders::onShieldContact(ContactInfo* contact)
{
    bool v;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mDamageKind == -1) {
        v = false;
    } else {
        v = startShieldCooldown(&contact->mOtherId);
        if (v) {
            mPlayer->onShieldGuard();
            v = true;
        }
    }
    return v;
}

void PlayerColliders::update()
{
    s32 b68[16];
    f32 x;
    f32 m;
    sead::Vector3f* position = mPosition;
    s32 y = bits(position->y);
    s32 z = bits(position->z);
    s32 isUnmerged = bits(mPlayer->mWallInfo.mScale) == 0x3F800000 ? 1 : 0;
    field<s32>(b68, 0x18) = bits(position->x);
    field<s32>(b68, 0x1C) = y;
    field<s32>(b68, 0x20) = z;
    sead::Matrix34f* headMatrix = mPlayer->mModel->getHeadMatrix();
    field<s32>(b68, 0x24) = bits(headMatrix->m[0][3]);
    field<s32>(b68, 0x28) = bits(headMatrix->m[1][3]);
    field<s32>(b68, 0x2C) = bits(headMatrix->m[2][3]);
    ((sead::Vector3f*)((s32)b68 + 0x30))->setMul(*(sead::Vector3f*)((s32)b68 + 0x18), 1.0f);
    copy<3>(b68, (void*)((s32)b68 + 0x30));
    ((sead::Vector3f*)((s32)b68 + 0x30))->setMul(*(sead::Vector3f*)((s32)b68 + 0x24), 0.0f);
    copy<3>((void*)((s32)b68 + 0xC), (void*)((s32)b68 + 0x30));
    ((sead::Vector3f*)((s32)b68 + 0x30))->setAdd(*(sead::Vector3f*)b68, *(sead::Vector3f*)((s32)b68 + 0xC));
    f32 x11 = field<f32>(b68, 0x30);
    f32 x12 = field<f32>(b68, 0x38);
    f32 x13 = mPosition->y + 0.4f;
    mBodyShape.mRadius = mPlayer->getBodyScale() * 0.4f;
    mBodyShape.mPosition.x = x11;
    mBodyShape.mPosition.y = x13;
    mBodyShape.mPosition.z = x12;
    PlayerObject* player = mPlayer;
    if ((u16)player->mStateMgr->mState == 0x42) {
        sead::Matrix34f* centerMatrix = player->mModel->getCenterMatrix();
        m = centerMatrix->m[1][3];
        f32 m2 = centerMatrix->m[2][3];
        mBodyShape.mPosition.x = centerMatrix->m[0][3];
        mBodyShape.mPosition.y = m;
        mBodyShape.mPosition.z = m2;
    }
    if ((u16)mPlayer->mStateMgr->mState == 0x46) {
        sead::Vector3f* position2 = mPosition;
        field<f32>(b68, 0x0) = 0.0f;
        field<f32>(b68, 0x4) = 0.4f;
        field<f32>(b68, 0x8) = 0.0f;
        ((sead::Vector3f*)((s32)b68 + 0xC))->setAdd(*position2, *(sead::Vector3f*)b68);
        copy<3>(&mBodyShape.mPosition, (void*)((s32)b68 + 0xC));
    }
    sead::Matrix34f* headMatrix3 = mPlayer->mModel->getHeadMatrix();
    field<s32>(b68, 0x0) = bits(headMatrix3->m[0][3]);
    field<s32>(b68, 0x4) = bits(headMatrix3->m[1][3]);
    field<s32>(b68, 0x8) = bits(headMatrix3->m[2][3]);
    field<f32>(b68, 0xC) = 0.0f;
    field<f32>(b68, 0x10) = 0.4f;
    field<f32>(b68, 0x14) = 0.0f;
    ((sead::Vector3f*)b68)->setAdd(*(sead::Vector3f*)b68, *(sead::Vector3f*)((s32)b68 + 0xC));
    mBodyCheckShape.mPosition.x = field<f32>(b68, 0x0);
    mBodyCheckShape.mPosition.y = field<f32>(b68, 0x4);
    mBodyCheckShape.mPosition.z = field<f32>(b68, 0x8);
    sead::Vector3f* position3 = mPosition;
    f32 z2 = position3->z;
    f32 x22 = position3->y + 0.5f;
    mTargetShape.mPosition.x = position3->x;
    mTargetShape.mPosition.y = x22;
    mTargetShape.mPosition.z = z2;
    moveByAngle(&mTargetShape.mPosition, *mAngle, 0.5f);
    sead::Vector3f* position4 = mPosition;
    f32 z3 = position4->z;
    f32 x27 = position4->y + 1.0f;
    mMoveCheckShape.mPosition.x = position4->x;
    mMoveCheckShape.mPosition.y = x27;
    mMoveCheckShape.mPosition.z = z3;
    sead::Matrix34f* centerMatrix3 = mPlayer->mModel->getCenterMatrix();
    field<s32>(b68, 0x0) = bits(centerMatrix3->m[0][3]);
    field<s32>(b68, 0x4) = bits(centerMatrix3->m[1][3]);
    field<s32>(b68, 0x8) = bits(centerMatrix3->m[2][3]);
    moveByAngle((sead::Vector3f*)b68, *mAngle, 0.3f);
    field<f32>(b68, 0x4) = mPosition->y + 0.75f;
    mShieldShape.mPosition.x = field<f32>(b68, 0x0);
    mShieldShape.mPosition.y = field<f32>(b68, 0x4);
    mShieldShape.mPosition.z = field<f32>(b68, 0x8);
    mPlayer->isLifeLow();
    mShieldShape.mSize.y = 1.5f;
    mShieldShape.mSize.x = 1.0f;
    mShieldShape.mSize.z = 1.0f;
    if (isUnmerged == 0) {
        s32 angle = *mAngle;
        f32 speed = mPlayer->mMover->unk54;
        if (!(speed > 0.0f)) speed = -speed;
        makeVector((sead::Vector3f*)b68, angle, speed * 2.0f);
        field<f32>(b68, 0x4) = 0.0f;
        ((sead::Vector3f*)((s32)b68 + 0xC))->setAdd(*mPosition, *(sead::Vector3f*)b68);
        f32 x41 = field<f32>(b68, 0x10);
        f32 x42 = field<f32>(b68, 0x14);
        mMoveShape.mPosition.x = field<f32>(b68, 0xC);
        mMoveShape.mPosition.y = x41;
        mMoveShape.mPosition.z = x42;
        mMoveShape.mPosition.y = x41 + 0.75f;
        mMoveShape.mSize.x = 1.0f;
        mMoveShape.mSize.y = 1.5f;
        mMoveShape.mSize.z = 1.0f;
    }
    mBodyShape.update();
    mBodyCheckShape.update();
    mTargetShape.update();
    mMoveCheckShape.update();
    mShieldShape.update();
    mMoveShape.update();
    mBodyCollider.mIsEnabled = mPlayer->mStateMgr->hasBodyCollider();
    mMoveCollider.mIsEnabled = isUnmerged ^ 1;
}

bool PlayerColliders::onTargetContact(ContactInfo* contact)
{
    sead::Vector3f vector2;
    sead::Vector3f direction;
    sead::Vector3f forward;
    sead::Vector3f vector;
    f32 x;
    f32 otherId = flt(contact->mOtherId);
    vector.setSub(mTargetShape.mPosition, *mPosition);
    forward = vector;
    vector2.setSub(contact->mPosition, *mPosition);
    direction = vector2;
    forward.normalize();
    direction.normalize();
    f32 x17 = forward.x * direction.x + forward.y * direction.y + forward.z * direction.z;
    if (x17 < 0.0f) {
        x17 = 0.0f;
    } else if (x17 > 1.0f) {
        x17 = 1.0f;
    }
    f32 x18 = mTargetShape.mPosition.x - contact->mPosition.x;
    f32 x19 = mTargetShape.mPosition.y - contact->mPosition.y;
    f32 x20 = mTargetShape.mPosition.z - contact->mPosition.z;
    f32 otherUserData = flt(contact->mOtherUserData);
    f32 distance = (x18 * x18 + x19 * x19 + x20 * x20) * (1.0f - x17);
    if (mTargets.mPtrNum < mTargets.mPtrNumMax) {
        PlayerTarget* freeTarget = mFreeTarget;
        if (freeTarget) {
            mFreeTarget = (PlayerTarget*)freeTarget->mActorId;
            (f32&)freeTarget->mActorId = otherId;
            freeTarget->mDistance = distance;
            (f32&)freeTarget->mUserData = otherUserData;
        }
        mTargets.pushBack(freeTarget);
    }
    return false;
}

bool PlayerColliders::filterShieldContact(ContactInfo* contact)
{
    sead::Vector3f toAttacker;
    s32 attackerAngle;
    s32 otherFlags;
    bool flags;
    f32 x;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    Actor* actor2 = sead::DynamicCast<Actor>(actor);
    if (actor2) {
        toAttacker.setSub(contact->mOtherPosition, *mPosition);
        f32 z = toAttacker.z;
        f32 x5 = toAttacker.x;
        if (z == 0.0f && x5 == 0.0f) {
            attackerAngle = 0;
        } else if (!(z >= 0.0f)) {
            if (!(x5 >= 0.0f)) {
                if (!(z <= x5)) {
                    attackerAngle = (s32)(s32)0xC0000000 - atanTable(z / x5);
                } else {
                    attackerAngle = atanTable(x5 / z) + (s32)(s32)0x80000000;
                }
            } else if (!(-z >= x5)) {
                attackerAngle = atanTable(-z / x5) + 0x40000000;
            } else {
                attackerAngle = (s32)(s32)0x80000000 - atanTable(x5 / -z);
            }
        } else if (!(x5 >= 0.0f)) {
            if (!(z >= -x5)) {
                attackerAngle = atanTable(z / -x5) + (s32)(s32)0xC0000000;
            } else {
                attackerAngle = -atanTable(-x5 / z);
            }
        } else if (!(z >= x5)) {
            attackerAngle = 0x40000000 - atanTable(z / x5);
        } else {
            attackerAngle = atanTable(x5 / z);
        }
        if (isAngleBehind(attackerAngle, mPlayer->mAngle)) goto L7D;
    }
    otherFlags = contact->mOtherFlags;
    if ((otherFlags & 8) == 0 || ((otherFlags & 0x80000) != 0 && (u32)mPlayer->mItems.mLevels[1] >= 3)) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr) {
            flags = mPlayer->mStateMgr->isGuarded(&otherAttr->mAttackDirection, &contact->mPosition, otherFlags, otherAttr);
            if (!flags) return flags;
        }
        return true;
    }
L7D:;
    flags = false;
    return flags;
}

bool PlayerColliders::onMoveContact(ContactInfo* contact)
{
    mHasMoveContact = true;
    return false;
}

static inline sead::Vector3f above(const sead::Vector3f& position, f32 height)
{
    sead::Vector3f result;
    result.x = position.x;
    result.y = position.y + height;
    result.z = position.z;
    return result;
}

PlayerColliders::PlayerColliders(PlayerObject* player)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap),
      mPlayer(player),
      mPosition(&player->mPosition),
      mAngle(&player->mAngle),
      mBodyShape(above(*mPosition, 0.4f), 0.4f),
      mBodyCheckShape(*mPosition, 0.4f),
      mTargetShape(above(*mPosition, 0.5f), 0.5f),
      mMoveCheckShape(above(*mPosition, 0.5f), 1.0f),
      mBodyDelegate(NULL, NULL),
      mIsHit(false),
      mAttackerId(0),
      mHitAttr(NULL),
      mHitAttribute(0x1F),
      mHitCodes(0),
      mTargetDelegate(NULL, NULL),
      mMoveDelegate(NULL, NULL),
      mShieldDelegate(NULL, NULL),
      mShieldFilterDelegate(NULL, NULL),
      mShieldHitAttr(NULL),
      mBodyHitAttr(NULL),
      mIsGroundBody(false),
      mHasHardHit(false),
      mHasMoveContact(false)
{
    mHitPosition.x = 0.0f;
    mHitPosition.y = 0.0f;
    mHitPosition.z = 0.0f;
    mHitCorrection.x = 0.0f;
    mHitCorrection.y = 0.0f;
    mHitCorrection.z = 0.0f;
    mAttackDirection.x = 0.0f;
    mAttackDirection.y = 0.0f;
    mAttackDirection.z = 0.0f;

    // The free targets are a list: each has the next one's address.
    for (s32 i = 0; i < 31; i++) *(PlayerTarget**)&mTargetBuffer[i] = &mTargetBuffer[i + 1];
    *(PlayerTarget**)&mTargetBuffer[31] = NULL;
    mFreeTarget = &mTargetBuffer[0];
    mTargetBufferStart = &mTargetBuffer[0];
    ((sead::PtrArrayImpl*)&mTargets)->setBuffer(32, (void*)mTargetPtrs);

    mBodyShape.update();
    mBodyCollider.mShape = &mBodyShape;
    s32 id = player->mId;
    mBodyCollider.setOwner(&id);
    mBodyCollider.mAttr.mHitKind = cHitKind_Body;
    mBodyCollider.mAttr.mDamageKind = 0;
    mBodyCollider.mAttr.mDamage = 0;
    sCollisionMgr->addGlobalCollider(&mBodyCollider, 8);

    mMoveShape.update();
    mMoveCollider.mShape = &mMoveShape;
    id = player->mId;
    mMoveCollider.setOwner(&id);
    mMoveCollider.mAttr.mHitKind = cHitKind_Body;
    mMoveCollider.mAttr.mDamageKind = 0;
    mMoveCollider.mAttr.mDamage = 0;
    sCollisionMgr->addGlobalCollider(&mMoveCollider, 0xE);

    mBodyCheckShape.mFlags |= 0x400000;
    mBodyDelegate = PlayerCollidersDelegate(this, &PlayerColliders::onBodyContact);
    mTargetDelegate = PlayerCollidersDelegate(this, &PlayerColliders::onTargetContact);
    mMoveDelegate = PlayerCollidersDelegate(this, &PlayerColliders::onMoveContact);
    mShieldDelegate = PlayerCollidersDelegate(this, &PlayerColliders::onShieldContact);
    mShieldFilterDelegate = PlayerCollidersDelegate(this, &PlayerColliders::filterShieldContact);
}

PlayerColliders::~PlayerColliders()
{

}

f32 PlayerObject::getBodyScale()
{
    f32 x = 1.25f;
    s16 state = mStateMgr->mState;
    if (state != 0x2C) {
        if (state == 0x45) {
            x = 1.2f;
        } else if (state != 0x97 && state != 0x96) {
            x = 1.0f;
        }
    }
    return x;
}

bool PlayerStateMgr::isHitDuringDash(s32 codes, ColliderAttr* attr)
{
    s32 v;
    if (attr) {
        s8 damageKind = attr->mDamageKind;
        if (attr->mLayer == 3 || damageKind == 6 || damageKind == 7 || damageKind == 8 || damageKind == 9) goto LD;
    }
    v = codes & 0x100000;
    if (v == 0) return v;
LD:;
    v = 1;
    return v;
}

bool PlayerStateMgr::hasBodyCollider()
{
    if (bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
        if ((u16)mState == 0x46) {
            PlayerState* currentState = mCurrentState;
            f32 x = field<f32>(currentState, 0x78);
            if (!(x > field<f32>(currentState, 0x80)) && !(currentState->mPosition->y + 1.0f < x) && (u32)mStateTimer >= 2) return false;
        }
        return true;
    }
    return false;
}
