#include "Actor/Object/MojDoorKey.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MojDoorKeyStep.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Event/Event.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays7.hpp"
#include "Types.hpp"

s32 MojDoorKey::startAction(ActionInfo* info)
{
    setFlag(1, true);
    mIsOpened = true;
    mStep = cDoorKeyStep_Opening;
    sCollisionMgr->removeBody(mCollisionBody);
    removeInteractCollider();
    mIsEventPending = true;
    playAnim(0);
    playSE(sead::SafeString("SE_DoorKey_OPEN"), NULL);
    sPlayerMgr->useSmallKey();
    return 2;
}

void MojDoorKey::onEventCalc(Event* event)
{
    if (mIsEventPending && ((SwitchDoorBase*)this)->requestEvent((u16)toUInt(getAnimEndFrame()))) mIsEventPending = false;
}

void MojDoorKey::calc()
{
    s32 nextStep;
    MojDoorKeyStep step = mStep;
    if (step != cDoorKeyStep_Closed) {
        if (step == cDoorKeyStep_Opening) {
            updateAnim();
            mModel->updateMatrix();
            if (!isAnimEnd()) return;
            mFlags |= 2;
            nextStep = 2;
        } else {
            if (step != cDoorKeyStep_EndEvent) {
                if (step != cDoorKeyStep_Opened) return;
                s32 currentRoom = sMapMgr->getCurrentRoom();
                if (mDoorRoom == currentRoom) return;
                u32 time = mVanishTimer.mTime;
                if (time < mVanishTimer.mDuration) {
                    mVanishTimer.mTime = (s32)time + 1;
                    return;
                }
                mIsDead = true;
                return;
            }
            requestEventEnd();
            nextStep = 3;
        }
        mStep = (MojDoorKeyStep)nextStep;
    }
}

MojDoorKey::MojDoorKey(ActorParam* param)
    : DoorBase(param)
{
    s32 bd8[2];
    s32 string[19];
    sead::Matrix33f rotation;
    sead::Matrix33f doorRotation;
    s32 ownerId[2];
    s32 isSameRotation;
    s32 rotationFlags;
    s32 isSameScale;
    f32 x;
    s32 scaleFlags;
    mStep = cDoorKeyStep_Closed;
    unk49C.mTime = 0;
    unk49C.mDuration = 0;
    unk49C.mRate = 1.0f;
    mVanishTimer.mTime = 0;
    mVanishTimer.mDuration = 0;
    mVanishTimer.mRate = 1.0f;
    mDoorRoom = 0;
    mIsEventPending = false;
    if (isFlagOn(1)) {
        mIsDead = true;
    } else {
        createInteractShape(0);
        registerInteractCollider();
        field<s32>(bd8, 0x0) = 1;
        field<s32>(bd8, 0x4) = 0;
        field<s32>(((sead::FixedSafeString<64>*)string), 0x0) = 0;
        mModel = createModel(1, 0, 0, field<s32>(bd8, 0x0), field<s32>(bd8, 0x4), field<s32>(((sead::FixedSafeString<64>*)string), 0x0));
        mDoorRoom = sMapMgr->getRoomAt(&mPosition);
        updateModelMatrix();
        CollisionBody* p = new CollisionBody();
        mCollisionBody = p;
        if (p) {
            new (((sead::FixedSafeString<64>*)string)) sead::FixedSafeString<64>("Actor/DoorKey.kcl");
            mCollisionBody->loadModel((*(sead::FixedSafeString<64>*)string));
            rotation.m[0][0] = 1.0f;
            rotation.m[0][1] = 0.0f;
            rotation.m[0][2] = 0.0f;
            rotation.m[1][0] = 0.0f;
            rotation.m[1][1] = 1.0f;
            rotation.m[1][2] = 0.0f;
            rotation.m[2][0] = 0.0f;
            rotation.m[2][1] = 0.0f;
            rotation.m[2][2] = 1.0f;
            makeRotationXYZ(&doorRotation, 0, mAngle, 0);
            multiplyMatrix(&rotation, &rotation, &doorRotation);
            CollisionModel* model = mCollisionBody->mModel;
            f32 x29 = rotation.m[0][0] - model->mRotation.m[0][0];
            if (-1.1920929e-7f <= x29 && x29 <= 1.1920929e-7f) {
                f32 x30 = rotation.m[0][1] - model->mRotation.m[0][1];
                if (-1.1920929e-7f <= x30 && x30 <= 1.1920929e-7f) {
                    f32 x31 = rotation.m[0][2] - model->mRotation.m[0][2];
                    if (-1.1920929e-7f <= x31 && x31 <= 1.1920929e-7f) {
                        f32 x32 = rotation.m[1][0] - model->mRotation.m[1][0];
                        if (-1.1920929e-7f <= x32 && x32 <= 1.1920929e-7f) {
                            f32 x33 = rotation.m[1][1] - model->mRotation.m[1][1];
                            if (-1.1920929e-7f <= x33 && x33 <= 1.1920929e-7f) {
                                f32 x34 = rotation.m[1][2] - model->mRotation.m[1][2];
                                if (-1.1920929e-7f <= x34 && x34 <= 1.1920929e-7f) {
                                    f32 x35 = rotation.m[2][0] - model->mRotation.m[2][0];
                                    if (-1.1920929e-7f <= x35 && x35 <= 1.1920929e-7f) {
                                        f32 x36 = rotation.m[2][1] - model->mRotation.m[2][1];
                                        if (-1.1920929e-7f <= x36 && x36 <= 1.1920929e-7f) {
                                            f32 x37 = rotation.m[2][2] - model->mRotation.m[2][2];
                                            if (-1.1920929e-7f <= x37 && x37 <= 1.1920929e-7f) {
                                                isSameRotation = 1;
                                                goto LD8;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            isSameRotation = 0;
        LD8:;
            if ((isSameRotation ^ 1) != 0) {
                s32 flags = model->mFlags | 8;
                model->mFlags = flags;
                if (bits(rotation.m[0][0]) == 0x3F800000 && rotation.m[0][1] == 0.0f && rotation.m[0][2] == 0.0f && rotation.m[1][0] == 0.0f && bits(rotation.m[1][1]) == 0x3F800000 && rotation.m[1][2] == 0.0f && rotation.m[2][0] == 0.0f && rotation.m[2][1] == 0.0f && bits(rotation.m[2][2]) == 0x3F800000) {
                    model->mRotation.m[0][0] = 1.0f;
                    model->mRotation.m[0][1] = 0.0f;
                    model->mRotation.m[0][2] = 0.0f;
                    rotationFlags = flags & ~4;
                    model->mRotation.m[1][0] = 0.0f;
                    model->mRotation.m[1][1] = 1.0f;
                    model->mRotation.m[1][2] = 0.0f;
                    model->mRotation.m[2][0] = 0.0f;
                    model->mRotation.m[2][1] = 0.0f;
                    model->mRotation.m[2][2] = 1.0f;
                } else {
                    copyMatrix(&model->mRotation, &rotation);
                    rotationFlags = model->mFlags | 4;
                }
                model->mFlags = rotationFlags;
            }
            mCollisionBody->mModel->setPosition(&mPosition);
            CollisionModel* model2 = mCollisionBody->mModel;
            f32 x42 = param->mScale.x - model2->mScale.x;
            if (-1.1920929e-7f <= x42 && x42 <= 1.1920929e-7f) {
                f32 x43 = param->mScale.y - model2->mScale.y;
                if (-1.1920929e-7f <= x43 && x43 <= 1.1920929e-7f) {
                    f32 x44 = param->mScale.z - model2->mScale.z;
                    if (-1.1920929e-7f <= x44 && x44 <= 1.1920929e-7f) {
                        isSameScale = 1;
                        goto L12F;
                    }
                }
            }
            isSameScale = 0;
        L12F:;
            if ((isSameScale ^ 1) != 0) {
                model2->mFlags |= 8;
                f32 scaleX = param->mScale.x;
                f32 x46 = scaleX - sead::Vector3f::ones.x;
                if (-1.1920929e-7f <= x46 && x46 <= 1.1920929e-7f) {
                    f32 x47 = param->mScale.y - flt((s32)data_007A9258);
                    if (-1.1920929e-7f <= x47 && x47 <= 1.1920929e-7f) {
                        f32 x48 = param->mScale.z - flt((s32)data_007A925C);
                        if (-1.1920929e-7f <= x48 && x48 <= 1.1920929e-7f) {
                            model2->mScale.x = sead::Vector3f::ones.x;
                            model2->mScale.y = flt((s32)data_007A9258);
                            model2->mScale.z = flt((s32)data_007A925C);
                            scaleFlags = model2->mFlags & ~2;
                            goto L16A;
                        }
                    }
                }
                model2->mScale.x = scaleX;
                model2->mScale.y = param->mScale.y;
                model2->mScale.z = param->mScale.z;
                scaleFlags = model2->mFlags | 2;
            L16A:;
                model2->mFlags = scaleFlags;
            }
            field<s32>(ownerId, 0x0) = mId;
            mCollisionBody->setOwner((s32*)ownerId);
            mCollisionBody->mRoom = (u16)mRoom;
            mCollisionBody->update();
            sCollisionMgr->addStaticBody(mCollisionBody, 0);
        }
        initAnimator(1);
        setAnimResource(0, sMojDoorKeyAnimNames[0]);
        startAnimator();
        mVanishTimer.mDuration = 0x28;
        mVanishTimer.mRate = 0.025f;
        mVanishTimer.mTime = 0;
        registerEventReceiver();
    }
}

MojDoorKey::~MojDoorKey()
{

}

void PlayerMgr::useSmallKey()
{
    PlayerItems* playerItems = &mPlayer->mItems;
    u8 keyNum = playerItems->mSmallKeyNum;
    if (keyNum != 0) playerItems->mSmallKeyNum = keyNum - 1;
}

s32 MojDoorKey::getAction(ActionInfo* info)
{
    s32 action;
    if (!mIsOpened) {
        if (sPlayerMgr->getSmallKeyNum() <= 0) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 distanceX = mPosition.x - playerPosition->x;
            f32 distanceY = mPosition.y - playerPosition->y;
            f32 distanceZ = mPosition.z - playerPosition->z;
            if (distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ < 0.8f) {
                action = 3;
                return action;
            }
        } else {
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 distanceX2 = mPosition.x - playerPosition2->x;
            f32 distanceY2 = mPosition.y - playerPosition2->y;
            f32 distanceZ2 = mPosition.z - playerPosition2->z;
            if (distanceX2 * distanceX2 + distanceY2 * distanceY2 + distanceZ2 * distanceZ2 < 0.8f) {
                action = 2;
                return action;
            }
        }
    }
    action = 0;
    return action;
}
