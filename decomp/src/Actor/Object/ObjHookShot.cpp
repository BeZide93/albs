#include "Actor/Object/ObjHookShot.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/DampedSwing.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyOmugai.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemySoldierSpeeds.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MaterialInfo.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/PullSwitchBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/CameraStackPush.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/MaterialTable.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

void func_0010BDF0();
void func_004EE484();
extern s32 data_006A16B8;
extern s32 data_006A16BC;
extern s32 data_006A16C0;
extern s32 data_006A16C4;
extern f32 data_006A16C8;
extern f32 data_006A16CC;
extern f32 data_006A16D0;
extern f32 data_006A16D4;
extern s32 data_006A16D8;
extern s32 data_006A16DC;
extern u8 data_006A16E0[];
extern f32 data_006A16E8;
extern f32 data_006A16EC;
extern f32 data_006A16F0;
extern f32 data_006A16F4;
extern f32 data_006A16F8;
extern f32 data_006A16FC;
extern f32 data_006A1700;
extern s32 data_006A1704;
extern f32 data_006A1708;
extern f32 data_006A170C;
extern f32 data_006A1710;
extern s32 data_006A1714;
extern f32 data_006A1718;
extern f32 data_006A171C;
extern f32 data_006A1720;
extern f32 data_006A1724;
extern f32 data_006A1728;
extern f32 data_006A172C;
extern f32 data_006A1730;
extern f32 data_006A1734;
extern f32 data_006A1738;
extern f32 data_006A173C;
extern f32 data_006A1740;
extern f32 data_006A1744;
extern f32 data_006A1748;
extern f32 data_006A174C;
extern s32 data_006A1750;
extern s32 data_006A1754;
extern s32 data_006A1758;
extern s32 data_006A175C;
extern f32 data_006A1760;
extern f32 data_006A1764;
extern s32 data_006A1768;
extern s32 data_006A176C;
extern u8 data_00725B94[];
extern u8 data_00725B98[];

bool EnemyOmugai::startHooked()
{
    if (!mHasShell) return false;
    mStateMachine.change(cState_Hooked);
    return true;
}

void EnemyOmugai::startCarry()
{
    if ((u8)mStateMachine.mState != cState_Hooked) return;
    mStateMachine.change(cState_Carry);
}

void EnemyOmugai::endHooked()
{
    if ((u8)mStateMachine.mState != cState_Hooked) return;
    mStateMachine.change(cState_FlyWait);
}

bool ObjHookShot::filterLineContact(ContactInfo* contact)
{
    Actor* other = sActorMgr->mTable.findById(contact->mOtherId);
    if (other) {
        s32 actorId = other->getActorId();
        if (actorId == cActorId_MojSwitchColor || actorId == cActorId_MojSwitchHit) return false;
    }
    return true;
}

void ObjHookShot::enterStickPutAway()
{
    putAway();
}

// Hides the chain and jumps to the one who shot it.
void ObjHookShot::putAway()
{
    sead::Vector3f toOwner;
    sead::Vector3f ownerPosition;
    f32 z;
    f32 x;
    mHookModel->setVisible(false);
    mHookShadow->setVisible(false);
    s32 i = 0;
    s32 linkNum = mIsLv2 ? 0xC : 9;
    do {
        mChainModels[i]->setVisible(false);
        Shadow** chainShadows = mChainShadows;
        if (chainShadows) chainShadows[i]->setVisible(false);
        i++;
    } while (linkNum > i);
    s32 shadowLinkId = mShadowLinkId;
    if (shadowLinkId == 0) {
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        ownerPosition.x = playerPosition->x;
        ownerPosition.y = playerPosition->y;
        z = playerPosition->z;
    } else {
        Actor* owner = sActorMgr->mTable.findById(shadowLinkId);
        EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(owner);
        if (!enemyShadowLink) {
            mIsDead = true;
            return;
        }
        ownerPosition.x = enemyShadowLink->mPosition.x;
        ownerPosition.y = enemyShadowLink->mPosition.y;
        z = enemyShadowLink->mPosition.z;
    }
    ownerPosition.z = z;
    toOwner.setSub(ownerPosition, mTipPosition);
    toOwner.y = 0.0f;
    f32 deltaX = toOwner.x;
    f32 deltaZ = toOwner.z;
    if (deltaX * deltaX + deltaZ * deltaZ > 2.4025f) setLength(&toOwner, 1.55f);
    mTipPosition.setAdd(mTipPosition, toOwner);
    mPrevTipPosition.setAdd(mPrevTipPosition, toOwner);
    updateChainShapes();
}

bool ObjHookShot::preCalc()
{
    s32 v4;
    s32 result = Actor::preCalc();
    if (sEventMgr) {
        s32 ownerId = mShadowLinkId;
        ActorMgr* sActorMgr2 = sActorMgr;
        if (ownerId == 0) ownerId = sPlayerMgr->getPlayerId();
        Actor* owner = sActorMgr2->mTable.findById(ownerId);
        if (owner && sEventMgr->isActorActive(owner)) {
            v4 = 1;
            return v4;
        }
    }
    v4 = result;
    return v4;
}

void ObjHookShot::executeReturn()
{
    s32 toTip2;
    sead::Vector3f toTip;
    f32 x;
    moveTip();
    f32 deltaX = mTipPosition.x - mChainStartPosition.x;
    f32 deltaZ = mTipPosition.z - mChainStartPosition.z;
    f32 minDistance = (mIsLv2 ? 0.7f : 0.4f) * 0.033333335f;
    if (!(deltaX * deltaX + deltaZ * deltaZ <= minDistance * minDistance)) {
        toTip.setSub(mTipPosition, mChainStartPosition);
        s32 angle = getAngle(toTip.x, toTip.z);
        toTip2 = angle - mAngle;
        s32 angleDistance = absAngle(&toTip2);
        if ((f32)(u32)angleDistance * 4.656613e-10f <= 0.5f) {
            if (mIsShadowLink) {
                sSoundMgr->playShadowLinkHookShotReturn();
                return;
            }
            s32 itemLevel = sPlayerMgr->getItemLevel(0xB);
            if ((u32)itemLevel < 3) {
                sSoundMgr->playPlayerSE("SE_PL_HookShot_RETURN", NULL);
                return;
            }
            sSoundMgr->playPlayerSE("SE_PL_HookShot_RETURN_Lv2", NULL);
            return;
        }
    }
    f32 y = mTipPosition.y;
    mTipPosition = mChainStartPosition;
    mTipPosition.y = y;
    updateChainShapes();
    mStateMachine.change(cState_ReturnPutAway);
}

void ObjHookShot::updateModels()
{
    sead::Matrix34f scale2;
    sead::Matrix34f matrix2;
    sead::Matrix34f scale;
    sead::Matrix34f matrix;
    sead::Vector3f linkPosition;
    sead::Matrix33f rotation;
    sead::Vector3f ownerPosition;
    sead::Vector3f start;
    f32 x;
    s8 state2;
    f32 z;
    f32 y;
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 4 && state != 5) {
        makeRotationXYZ(&rotation, 0, mAngle, 0);
        s32 linkNum = mIsLv2 ? 0xC : 9;
        for (s32 i = 1; i < linkNum + 1; i++) {
            s32 shadowLinkId = mShadowLinkId;
            if (shadowLinkId == 0) {
                sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
                ownerPosition.x = playerPosition->x;
                ownerPosition.y = playerPosition->y;
                z = playerPosition->z;
            } else {
                Actor* owner = sActorMgr->mTable.findById(shadowLinkId);
                owner = sead::DynamicCast<EnemyShadowLink>(owner);
                if (!owner) goto L109;
                ownerPosition.x = owner->mPosition.x;
                ownerPosition.y = owner->mPosition.y;
                z = owner->mPosition.z;
            }
            ownerPosition.z = z;
            start.setAdd(ownerPosition, mStartOffset);
            f32 x9 = start.x;
            y = start.y;
            f32 z2 = start.z;
            f32 rate = ((f32)(i - 1) + 0.15f) / ((f32)linkNum + 0.15f);
            f32 x11 = x9 + (mPosition.x - x9) * rate;
            linkPosition.x = x11;
            f32 x12 = y + (mPosition.y - y) * rate;
            linkPosition.y = x12;
            f32 x13 = z2 + (mPosition.z - z2) * rate;
            linkPosition.z = x13;
            scale.m[0][0] = 1.0f;
            scale.m[0][1] = 0.0f;
            scale.m[0][2] = 0.0f;
            scale.m[1][0] = 0.0f;
            scale.m[1][1] = 1.0f;
            scale.m[1][2] = 0.0f;
            scale.m[2][0] = 0.0f;
            scale.m[0][3] = x11;
            scale.m[1][3] = x12;
            scale.m[2][3] = x13;
            scale.m[2][1] = 0.0f;
            scale.m[2][2] = 1.0f;
            multiplyRotation(&matrix, &scale, &rotation);
            s32 v4 = (i << 2) - 4;
            s32 v5 = field<s32>(mChainModels, v4);
            field<s32>(v5, 0x164) |= 0x40000000;
            copyMatrix((sead::Matrix34f*)(v5 + 128), &matrix);
            ((ActorModel*)field<s32>(mChainModels, v4))->updateMatrix();
            Shadow** chainShadows = mChainShadows;
            if (chainShadows) ((Shadow*)field<s32>(chainShadows, v4))->setPosition(&linkPosition);
        }
        scale2.m[0][0] = 1.0f;
        scale2.m[0][1] = 0.0f;
        scale2.m[0][2] = 0.0f;
        scale2.m[1][0] = 0.0f;
        scale2.m[1][1] = 1.0f;
        scale2.m[1][2] = 0.0f;
        scale2.m[2][0] = 0.0f;
        scale2.m[2][1] = 0.0f;
        scale2.m[2][2] = 1.0f;
        scale2.m[0][3] = mPosition.x;
        scale2.m[1][3] = mPosition.y;
        scale2.m[2][3] = mPosition.z;
        multiplyRotation(&matrix2, &scale2, &rotation);
        ActorModel* hookModel = mHookModel;
        hookModel->mFlags |= 0x40000000;
        copyMatrix(&hookModel->mMatrix, &matrix2);
        mHookModel->updateMatrix();
        mHookShadow->setRotation(&rotation);
        mHookShadow->followActor();
    }
    state2 = mStateMachine.mState;
    if (state2 == 0 || state2 == 1) {
        s32 shadowLinkId2 = mShadowLinkId;
        if (shadowLinkId2 == 0) {
            sPlayerMgr->getMove((sead::Vector3f*)&scale2.m[0][1]);
        } else {
            Actor* owner2 = sActorMgr->mTable.findById(shadowLinkId2);
            EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(owner2);
            if (!enemyShadowLink) goto L109;
            ((sead::Vector3f*)&scale2.m[0][1])->setSub(enemyShadowLink->mPosition, enemyShadowLink->mPrevPosition);
        }
        mChainStartPosition.setAdd(mChainStartPosition, *(sead::Vector3f*)&scale2.m[0][1]);
        mTipPosition.setAdd(mTipPosition, *(sead::Vector3f*)&scale2.m[0][1]);
        mPrevTipPosition.setAdd(mPrevTipPosition, *(sead::Vector3f*)&scale2.m[0][1]);
        updateChainShapes();
    }
    return;
L109:;
    mIsDead = true;
}

bool ObjHookShot::cancel()
{
    s32 v2;
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 1) {
        if (state != 7) {
            v2 = 0;
            return v2;
        }
        Actor* enemy = sActorMgr->mTable.findById(mHookedEnemyId);
        if (enemy) {
            Actor* omugai = (Actor*)enemy->checkDerivedRuntimeTypeInfo(EnemyOmugai::getRuntimeTypeInfoStatic());
            if (omugai) omugai = enemy;
            if (!omugai) {
                EnemySoldier* soldier = sead::DynamicCast<EnemySoldier>(enemy);
                if (soldier) soldier->endShieldHook();
            } else {
                ((EnemyOmugai*)omugai)->endHooked();
            }
        }
    }
    finish(true, false);
    v2 = 1;
    return v2;
}

// Puts the shapes one after the other between the last and the new position of the tip.
void ObjHookShot::updateChainShapes()
{
    sead::Vector3f position;
    sead::Vector3f prevPosition;
    f32 ratio = (mIsLv2 ? 0.7f : 0.4f) * 4.5454545f;
    s32 shapeNum = toInt(ratio);
    if ((f32)shapeNum != ratio && 0.0f <= ratio) shapeNum++;
    s32 isAtTip = 0;
    prevPosition = mPrevTipPosition;
    s32 index = isAtTip;
    s32 lastIndex = shapeNum - 1;
    for (;;) {
        position.setSub(mTipPosition, prevPosition);
        f32 x6 = position.x;
        f32 y = position.y;
        f32 z = position.z;
        f32 distance = __builtin_sqrtf(x6 * x6 + y * y + z * z);
        if (distance <= 0.22f) {
            isAtTip = 1;
            position = mTipPosition;
        } else {
            if (distance > 0.0f) {
                f32 rate = 0.22f / distance;
                position.x = x6 * rate;
                position.y = y * rate;
                position.z = z * rate;
            }
            position.setAdd(position, prevPosition);
        }
        if (index == lastIndex) {
            isAtTip = 1;
            position = mTipPosition;
        }
        CollisionShape* chainShapes = mChainShapes[index];
        chainShapes->mPosition = position;
        mChainShapes[index]->update();
        index++;
        if (isAtTip != 0) break;
        if (index < shapeNum) {
            prevPosition = position;
            continue;
        }
        return;
    }
    if (index >= shapeNum) return;
    do {
        CollisionShape* chainShapes2 = mChainShapes[index];
        chainShapes2->mPosition = position;
        mChainShapes[index]->update();
        index++;
    } while (index < shapeNum);
}

void ObjHookShot::executeRelease()
{
    sead::Vector3f vector;
    sead::Vector3f step2;
    sead::Vector3f tip2;
    sead::Vector3f step;
    sead::Vector3f tip;
    sead::Vector3f toTip;
    f32 x;
    moveTip();
    if (mReleaseFrames == 0) {
        tip.setMul(mVelocity, 2.5f);
        step = tip;
        mPrevTipPosition.setSub(mPrevTipPosition, step);
        if (mReleaseFrames == 0) {
            tip2 = mTipPosition;
            toTip.setSub(tip2, mPrevTipPosition);
            f32 x16 = toTip.x;
            f32 z = toTip.z;
            s32 i = 1;
            f32 distance = __builtin_sqrtf(x16 * x16 + z * z);
            for (;;) {
                if ((u8)mStateMachine.mState != cState_Release) goto L1C;
                if (distance > 0.0f) {
                    f32 x18 = toTip.x;
                    f32 y = toTip.y;
                    f32 z2 = toTip.z;
                    step2.x = x18;
                    step2.y = y;
                    step2.z = z2;
                    f32 stepLength = (f32)i * 0.22f;
                    if (!(stepLength < distance)) stepLength = distance;
                    f32 length = __builtin_sqrtf(x18 * x18 + y * y + z2 * z2);
                    if (length > 0.0f) {
                        f32 rate = stepLength / length;
                        step2.x = x18 * rate;
                        step2.y = y * rate;
                        step2.z = z2 * rate;
                    }
                    mTipPosition.setAdd(mPrevTipPosition, step2);
                    CollisionShape* chainShapes = *mChainShapes;
                    chainShapes->mPosition = mTipPosition;
                    (*mChainShapes)->update();
                    checkWalls(true);
                    if ((f32)i * 0.22f >= distance) break;
                    i++;
                    continue;
                }
            L7A:;
                vector.setSub(tip2, mTipPosition);
                mTipPosition = tip2;
                updateChainShapes();
                goto L1C;
            }
            if ((u8)mStateMachine.mState != cState_Release) goto L1C;
            goto L7A;
        }
    }
    checkWalls(false);
L1C:;
    bool v11 = mIsShadowLink;
    mReleaseFrames++;
    if (v11) {
        sSoundMgr->playShadowLinkHookShotRelease();
        return;
    }
    if ((u32)sPlayerMgr->getItemLevel(0xB) < 3) {
        sSoundMgr->playPlayerSE("SE_PL_HookShot_RELEASE", NULL);
        return;
    }
    sSoundMgr->playPlayerSE("SE_PL_HookShot_RELEASE_Lv2", NULL);
}

void ObjHookShot::enterStick()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playSE(sead::SafeString("SE_HookShot_GRAB"), NULL);
}

void ObjHookShot::executeStickLast()
{
    sead::Vector3f move2;
    f32 sin;
    f32 cos;
    sead::Vector3f move;
    f32 distance;
    if (mShadowLinkId == 0 && sPlayerMgr->isOnRaft()) {
        distance = 0.08f;
    } else {
        distance = mIsLv2 ? 0.4f : 0.25f;
    }
    f32 stickDistance = mStickDistance;
    if (stickDistance < distance) distance = stickDistance;
    if (distance != 0.0f) {
        sinCos(&sin, &cos, mAngle);
        s32 shadowLinkId = mShadowLinkId;
        if (shadowLinkId == 0) {
            f32 x6 = cos * distance;
            move.x = sin * distance;
            move.y = 0.0f;
            move.z = x6;
            sPlayerMgr->moveByHookShot(&move);
        } else {
            Actor* owner = sActorMgr->mTable.findById(shadowLinkId);
            EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(owner);
            if (!enemyShadowLink) {
                mIsDead = true;
                return;
            }
            f32 x11 = cos * distance;
            move2.x = sin * distance;
            move2.y = 0.0f;
            move2.z = x11;
            enemyShadowLink->moveByHookShot(&move2);
        }
    }
    f32 remaining = mStickDistance - distance;
    mStickDistance = remaining;
    if (remaining <= 0.0f) mStateMachine.change(cState_StickPutAway);
}

// Looks for walls between the shapes of the chain and sticks to them, bounces off or pulls a switch.
void ObjHookShot::checkWalls(bool onlyFirst)
{
    sead::Vector3f from;
    s32 sweep[15];
    s32 query[11];
    s32 to[3];
    s32 effect[2];
    sead::Vector3f toTip;
    f32 x;
    CollisionShape* chainShapes;
    xlink::EventELink* id;
    toTip.setSub(mTipPosition, mChainStartPosition);
    bool isMaxLength = mIsMaxLength;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    memcpy(sweep, query, 0x2A);
    field<f32>(sweep, 0x2C) = 0.22f;
    copy<3>((void*)((s32)sweep + 0x30), (void*)&sead::Vector3f::zero);
    field<s32>(sweep, 0x4) = (s32)&mSweepDelegate;
    field<s32>(sweep, 0x0) = 0;
    field<s32>(sweep, 0xC) = mId;
    field<s32>(sweep, 0x14) = 0xD9F;
    clearContacts();
    from = mPrevTipPosition;
    field<s32>(sweep, 0x20) = (s32)&from;
    field<s32>(sweep, 0x1C) = (s32)to;
    mHasSweepContact = false;
    f32 ratio = (mIsLv2 ? 0.7f : 0.4f) * 4.5454545f;
    s32 shapeNum = toInt(ratio);
    if ((f32)shapeNum != ratio && 0.0f <= ratio) shapeNum++;
    s32 i = 0;
    if (shapeNum > 0) {
        s32 lastIndex = shapeNum - 1;
        for (;;) {
            chainShapes = mChainShapes[i];
            field<s32>(to, 0x0) = bits(chainShapes->mPosition.x);
            field<s32>(to, 0x4) = bits(chainShapes->mPosition.y);
            field<s32>(to, 0x8) = bits(chainShapes->mPosition.z);
            sCollisionMgr->checkSphere((SphereSweepQuery*)sweep, 0xF, 2.0f, 4.0f);
            if (mHasSweepContact) break;
            if (!isMaxLength || i != lastIndex) {
                if (onlyFirst) return;
                i++;
                if (i >= shapeNum) return;
                if (i == 0) continue;
                CollisionShape* chainShapes2 = mChainShapes[i - 1];
                from = chainShapes2->mPosition;
                continue;
            }
        L8E:;
            mStateMachine.change(cState_Return);
            return;
        }
        if (!mHookedSwitch) {
            s32 hitReaction = mHitReaction;
            u8 hitMaterial = mHitMaterial;
            u8 hitCode = mHitCode;
            if (hitReaction == 0) {
                if (hitMaterial == 3) {
                    hitReaction = 1;
                } else {
                    if (hitMaterial == 4 && hitCode != 1) goto LD4;
                    hitReaction = 2;
                }
            }
            if (hitReaction != 1) {
                if (hitReaction != 2) return;
                mHasHitWall = true;
                xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                xlink::EventELink* event = NULL;
                if (!effects) {
                    id = event;
                } else {
                    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "ReactInvalid");
                    event = ((xlink::HandleELink*)effect)->mEvent;
                    id = (xlink::EventELink*)((xlink::HandleELink*)effect)->mId;
                }
                if (event && (u32)event->mId == (u32)(s32)id) event->setPosition(&mHitPosition);
                mWallMaterial = hitMaterial;
                playSE(sead::SafeString("SE_HookShot_REFLECT"), NULL);
                goto L8E;
            }
        LD4:;
            mHasHitWall = true;
            bool v7 = sPlayerMgr->isPlayerState(0x4D);
            if (v7 && mShadowLinkId == 0) sCameraMgr->mCamera->hold();
            mStateMachine.change(cState_Stick);
            return;
        }
        mHasHitWall = true;
        bool isInScreen = sCameraMgr->isInScreen(&mTipPosition, 0.98f);
        mStateMachine.change(!isInScreen ? 1 : 6);
    }
}

void ObjHookShot::playReflect(sead::Vector3f* position, u8 material)
{
    s32 effect[2];
    xlink::EventELink* id;
    xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
    xlink::EventELink* event = NULL;
    if (!effectUser) {
        id = event;
    } else {
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effectUser, "ReactInvalid");
        event = ((xlink::HandleELink*)effect)->mEvent;
        id = (xlink::EventELink*)((xlink::HandleELink*)effect)->mId;
    }
    if (event && (u32)event->mId == (u32)(s32)id) event->setPosition(position);
    mWallMaterial = material;
    playSE(sead::SafeString("SE_HookShot_REFLECT"), NULL);
}

// Items are taken only while the hook flies out.
bool ObjHookShot::onItemContact(ContactInfo* contact)
{
    s32 isReleased = 0;
    s32 prevState = (u8)mStateMachine.mPrevState;
    if ((u8)mStateMachine.mState == cState_Release) isReleased = 1;
    if ((prevState == 0 && (s32)mStateMachine.mTimer <= 1) || isReleased != 0) {
        Actor* other = sActorMgr->mTable.findById(contact->mOtherId);
        if (other) {
            s32 actorId = other->getActorId();
            if (actorId == cActorId_ObjRupee || actorId == cActorId_ObjHeart || actorId == cActorId_ObjDemonPurple || actorId == cActorId_ObjDemonYellow || actorId == cActorId_ObjDemonBlue) return true;
        }
    }
    return false;
}

void ObjHookShot::enterReturn()
{
    mVelocity.setMul(mVelocity, -1.0f);
}

void ObjHookShot::moveTip()
{
    sead::Vector3f toTip;
    f32 x;
    f32 y;
    mPrevTipPosition = mTipPosition;
    mTipPosition.setAdd(mTipPosition, mVelocity);
    toTip.setSub(mTipPosition, mChainStartPosition);
    mIsMaxLength = false;
    f32 deltaX = toTip.x;
    f32 deltaZ = toTip.z;
    if (deltaX * deltaX + deltaZ * deltaZ >= 64.0f) {
        mIsMaxLength = true;
        toTip.y = 0.0f;
        setLength(&toTip, 8.0f);
        y = mTipPosition.y;
        mTipPosition.setAdd(mChainStartPosition, toTip);
        mTipPosition.y = y;
    }
    updateChainShapes();
    CollisionShape* itemShape = mItemShape;
    if (itemShape) {
        f32 y2 = mTipPosition.y;
        f32 z2 = mTipPosition.z;
        itemShape->mPosition.x = mTipPosition.x;
        itemShape->mPosition.y = y2 - 0.5f;
        itemShape->mPosition.z = z2;
        mItemShape->update();
    }
}

void ObjHookShot::executeHookedEnemy()
{
    f32 sin;
    s32 cos[2];
    f32 x;
    Actor* enemy = sActorMgr->mTable.findById(mHookedEnemyId);
    bool v2 = sPlayerMgr->isLettingGoOfHookShot();
    s32 state = (s32)data_00725B94;
    if (!v2) {
        if (enemy) {
            s32 frames = mHookedFrames + 1;
            mHookedFrames = frames;
            if (frames < 0xA) return;
            Actor* omugai = (Actor*)enemy->checkDerivedRuntimeTypeInfo(EnemyOmugai::getRuntimeTypeInfoStatic());
            if (omugai) omugai = enemy;
            if (!omugai) {
                enemy = sead::DynamicCast<EnemySoldier>(enemy);
                Actor* actor3 = enemy;
                if (actor3) ((EnemySoldier*)actor3)->loseShield();
            } else {
                ((EnemyOmugai*)omugai)->startCarry();
            }
        }
        state = (u8)mStateMachine.mState;
        if (state == 7) {
            sinCos(&sin, (f32*)cos, mAngle);
            f32 speed = mIsLv2 ? 0.7f : 0.4f;
            f32 x18 = sin * speed;
            mVelocity.z = field<f32>(cos, 0x0) * speed;
            mVelocity.x = x18;
            mVelocity.y = 0.0f;
            mStateMachine.change(cState_Return);
            state = 1;
            mIsReturning = state;
        }
    } else {
        EnemyOmugai* enemyOmugai = sead::DynamicCast<EnemyOmugai>(enemy);
        EnemyOmugai* enemyOmugai2 = enemyOmugai ? enemyOmugai : enemyOmugai;
        if (enemyOmugai2) {
            enemyOmugai2->endHooked();
            return;
        }
        Actor* actor4 = enemy;
        enemy = sead::DynamicCast<EnemySoldier>(enemy);
        state = (s32)enemy;
        if (state != 0) ((EnemySoldier*)state)->endShieldHook();
    }
}

void ObjHookShot::enterRelease()
{

}

bool ObjHookShot::startReturn()
{
    f32 sin;
    s32 cos[2];
    s32 v;
    f32 x;
    s8 state = mStateMachine.mState;
    if (state != 0) {
        if (state == 1) {
            if (!mIsReturning && (s32)mStateMachine.mTimer <= 1) {
                v = 1;
                mIsReturning = true;
                return v;
            }
        } else if (state == 6) {
            sinCos(&sin, (f32*)cos, mAngle);
            f32 speed = mIsLv2 ? 0.7f : 0.4f;
            f32 x6 = sin * speed;
            mVelocity.z = field<f32>(cos, 0x0) * speed;
            mVelocity.x = x6;
            mVelocity.y = 0.0f;
            goto L2B;
        }
        v = 0;
        return v;
    }
L2B:;
    mStateMachine.change(cState_Return);
    mIsReturning = true;
    return true;
}

void ObjHookShot::enterStickLast()
{
    mHookModel->setVisible(false);
    mHookShadow->setVisible(false);
    s32 i = 0;
    s32 linkNum = mIsLv2 ? 0xC : 9;
    do {
        mChainModels[i]->setVisible(false);
        Shadow** chainShadows = mChainShadows;
        if (chainShadows) chainShadows[i]->setVisible(false);
        i++;
    } while (i < linkNum);
    mStickDistance = 0.499f;
}

void ObjHookShot::executeReturnPutAway()
{
    finish(true, false);
}

void ObjHookShot::enterHookedEnemy()
{
    f32 x;
    mHookedFrames = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playSE(sead::SafeString("SE_HookShot_GRAB"), NULL);
}

bool ObjHookShot::onSweepContact(ContactInfo* contact)
{
    sead::Vector3f backward;
    sead::Vector3f direction;
    sead::Vector3f cross;
    f32 z;
    u16 attribute2;
    f32 x;
    if ((u8)mStateMachine.mState == cState_Release) {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y <= 0.99f) {
            MaterialInfo* materialInfo = getMaterialInfo((u32)(contact->mAttribute & 0x7E0) >> 5);
            if ((materialInfo->mPassFlags & 2) == 0) {
                u16 attribute = contact->mAttribute;
                if ((attribute & 0x7E0) == 0x160 && (lsl(1, attribute & 0x1F) & 16) != 0) {
                    if (!mWasInLava) {
                        mLavaNormal = contact->mNormal;
                        mLavaPosition = contact->mPosition;
                    }
                    mIsInLava = true;
                }
                Actor* other = sActorMgr->mTable.findById(contact->mOtherId);
                if (!other) {
                    attribute2 = contact->mAttribute;
                    if ((lsl(1, attribute2 & 0x1F) & 128) != 0) return false;
                } else {
                    s32 actorId = other->getActorId();
                    if (actorId != cActorId_MojSwitchPull && actorId != cActorId_MojSwitchWater) {
                        if (actorId == cActorId_NpcShadowLink) return false;
                        if (actorId != cActorId_MojLavaUp) {
                            attribute2 = contact->mAttribute;
                            if ((lsl(1, attribute2 & 0x1F) & 128) != 0) return false;
                        } else {
                            if ((contact->mAttribute & 0x7E0) == 0x1A0) {
                                if (!mWasInLava) {
                                    mLavaNormal = contact->mNormal;
                                    mLavaPosition = contact->mPosition;
                                }
                                mIsInLava = true;
                                return false;
                            }
                            attribute2 = contact->mAttribute;
                            if ((lsl(1, attribute2 & 0x1F) & 128) != 0) return false;
                        }
                    } else {
                        PullSwitchBase* pullSwitchBase = sead::DynamicCast<PullSwitchBase>(other);
                        if (!pullSwitchBase->isAtStart()) {
                            attribute2 = contact->mAttribute;
                            if ((lsl(1, attribute2 & 0x1F) & 128) != 0) return false;
                        } else {
                            f32 x5 = mVelocity.x * sead::Vector3f::ez.x + mVelocity.y * sead::Vector3f::ez.y + mVelocity.z * sead::Vector3f::ez.z;
                            crossProduct(&cross, &mVelocity, &sead::Vector3f::ez);
                            z = cross.z;
                            f32 x10 = cross.x;
                            f32 y2 = cross.y;
                            if (0x16C16C0 > (u32)(getAngle(__builtin_sqrtf(x10 * x10 + y2 * y2 + z * z), x5) + (s32)(s32)0x80B60B60)) {
                                mHookedSwitch = pullSwitchBase;
                                attribute2 = contact->mAttribute;
                                if ((lsl(1, attribute2 & 0x1F) & 128) != 0) return false;
                            } else {
                                attribute2 = contact->mAttribute;
                                if ((lsl(1, attribute2 & 0x1F) & 128) != 0) return false;
                            }
                        }
                    }
                }
                if (mHasSweepContact) {
                    u8 hitMaterial = mHitMaterial;
                    u8 hitCode = mHitCode;
                    if (hitMaterial == 3 || (hitMaterial == 4 && hitCode != 1)) return false;
                }
                s32 material = (u32)(attribute2 & 0x7E0) >> 5;
                mHitMaterial = material;
                mHitActorId = contact->mOtherId;
                mEventPlayer.setMaterial(material);
                backward.setMul(mVelocity, -1.0f);
                direction = backward;
                direction.normalize();
                f32 cosine = direction.x * contact->mNormal.x + direction.y * contact->mNormal.y + direction.z * contact->mNormal.z;
                if (cosine <= -0.01f || cosine >= 0.01f) {
                    f32 distance = contact->mDepth / cosine;
                    f32 pushBackDistance = mPushBackDistance;
                    if (!(pushBackDistance < distance)) distance = pushBackDistance;
                    mPushBackDistance = distance;
                }
                mHasSweepContact = true;
                mHitCode = contact->mAttribute & 0x1F;
                mHitReaction = (u32)(contact->mOtherFlags & 0x1800) >> 0xB;
                mHitPosition = contact->mPosition;
                return true;
            }
        }
    }
    return false;
}

void ObjHookShot::calc()
{
    sead::Vector3f direction;
    sead::Vector3f back3;
    sead::Vector3f vector;
    sead::Vector3f back2;
    sead::Vector3f cross2;
    s32 effect[2];
    sead::Vector3f pushBack;
    sead::Vector3f back;
    sead::Vector3f up;
    sead::Matrix34f matrix;
    sead::Vector3f axisY;
    sead::Vector3f axisX;
    sead::Vector3f cross;
    f32 x;
    s32 id = 0;
    mHasHitWall = id;
    updatePosition();
    updateModels();
    mWasInLava = mIsInLava;
    mIsInLava = id;
    mStateMachine.execute();
    if (!mWasInLava && mIsInLava) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        xlink::EventELink* event = (xlink::EventELink*)id;
        if (effects) {
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "IntoLavaUpSide");
            event = ((xlink::HandleELink*)effect)->mEvent;
            id = ((xlink::HandleELink*)effect)->mId;
        }
        vector.setMul(mLavaNormal, -1.0f);
        f32 x21 = vector.x;
        f32 y = vector.y;
        f32 z = vector.z;
        back.x = x21;
        back.y = y;
        back.z = z;
        if (event && event->mId == id) {
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            f32 cosine = x21 * 0.0f + y * 1.0f + z * 0.0f;
            if (!(cosine > 0.0f)) cosine = -cosine;
            if (cosine > 0.999f) {
                up.x = 1.0f;
                up.y = 0.0f;
            }
            crossProduct(&cross, &up, &back);
            axisX = cross;
            axisX.normalize();
            crossProduct(&cross2, &back, &axisX);
            axisY = cross2;
            axisY.normalize();
            matrix.m[0][0] = axisX.x;
            matrix.m[1][0] = axisX.y;
            matrix.m[2][0] = axisX.z;
            matrix.m[0][1] = axisY.x;
            matrix.m[1][1] = axisY.y;
            matrix.m[2][1] = axisY.z;
            matrix.m[0][2] = back.x;
            matrix.m[1][2] = back.y;
            matrix.m[2][2] = back.z;
            matrix.m[0][3] = mLavaPosition.x;
            matrix.m[1][3] = mLavaPosition.y;
            matrix.m[2][3] = mLavaPosition.z;
            event->setMatrix(&matrix, 1.0f);
        }
    }
    if (mHasHitWall) {
        back2.setMul(mVelocity, -1.0f);
        direction = back2;
        direction.normalize();
        back3.setMul(direction, mPushBackDistance);
        pushBack = back3;
        mTipPosition.setAdd(mTipPosition, pushBack);
        mPrevTipPosition.setAdd(mPrevTipPosition, pushBack);
        updateChainShapes();
    }
}

bool ObjHookShot::onHit(ContactInfo* contact)
{
    s32 query[11];
    s32 releaseFrames;
    HitAttr* queryAttr2;
    if ((u8)mStateMachine.mState == cState_Release) {
        if ((lsl(1, contact->mAttribute & 0x1F) & 0xD80) == 0) {
            s32 playerId = sPlayerMgr->getPlayerId();
            s32 otherId = contact->mOtherId;
            if (otherId != playerId) {
                Actor* other = sActorMgr->mTable.findById(otherId);
                Actor* actor2 = other;
                if (actor2) {
                    s32 actorId = other->getActorId();
                    if (actorId == cActorId_EnemyShadowLink) {
                        HitAttr* queryAttr = contact->mQueryAttr;
                        if (queryAttr && (u8)(u16)queryAttr->mDamages[9] == 1) goto L2E;
                        goto L47;
                    }
                    if (actorId == cActorId_NpcShadowLink) return false;
                    if (actorId != cActorId_EnemyOmugai) {
                        if (actorId != cActorId_EnemyMoriblinSword && actorId != cActorId_EnemyMoriblinSpear) {
                            if (actorId == cActorId_MojSwitchColor || actorId == cActorId_MojSwitchHit) {
                                releaseFrames = mReleaseFrames;
                                if (releaseFrames == 0) return releaseFrames;
                            }
                        } else {
                            actor2 = sead::DynamicCast<EnemySoldier>(actor2);
                            if (actor2) mHookedEnemyId = actor2->mId;
                        }
                    } else {
                        actor2 = sead::DynamicCast<EnemyOmugai>(actor2);
                        if (actor2 && ((EnemyOmugai*)actor2)->startHooked()) {
                            mHookedEnemyId = actor2->mId;
                            mStateMachine.change(cState_HookedEnemy);
                            return true;
                        }
                    }
                }
                s32 material = (u32)(contact->mAttribute & 0x7E0) >> 5;
                mEventPlayer.setMaterial(material);
                s32 otherFlags = contact->mOtherFlags;
                s32 reaction = (u32)(otherFlags & 0x1800) >> 0xB;
                if (reaction == 0) reaction = material != 3 && material != 4 ? 2 : 1;
                if (reaction == 1) {
                    bool v4 = sPlayerMgr->isPlayerState(0x4D);
                    if (v4 && mShadowLinkId == 0) sCameraMgr->mCamera->hold();
                    mStateMachine.change(cState_Stick);
                    return true;
                }
                if (reaction != 2) return true;
                if (material != 0 && otherFlags << 0x19 >= 0) playReflect(&contact->mPosition, material);
                mStateMachine.change(cState_Return);
                return true;
            }
            queryAttr2 = contact->mQueryAttr;
            if (queryAttr2 && ((u8)(u16)queryAttr2->mDamages[9] == 1 || sPlayerMgr->isGuarded(&mVelocity, &contact->mPosition, contact->mOtherFlags, contact->mOtherAttr))) goto L2E;
        L47:;
            mStateMachine.change(cState_Stick);
            return true;
        L2E:;
            mStateMachine.change(cState_Return);
            releaseFrames = 1;
            return releaseFrames;
        }
    } else {
        if ((u8)mStateMachine.mPrevState != cState_Release || (s32)mStateMachine.mTimer > 1) return false;
        Actor* other2 = sActorMgr->mTable.findById(contact->mOtherId);
        if (!other2) return false;
        s32 actorId2 = other2->getActorId();
        s32 cActorId_MojSwitchColor2 = cActorId_MojSwitchColor;
        if (actorId2 != cActorId_MojSwitchColor2) {
            cActorId_MojSwitchColor2 = cActorId_MojSwitchHit;
            if (actorId2 != cActorId_MojSwitchColor2) return true;
        }
        field<s32>(query, 0x0) = 0;
        field<s32>(query, 0x8) = 0;
        field<s32>(query, 0x14) = 0xFF;
        field<s32>(query, 0xC) = 0;
        field<s16>(query, 0x10) = -1;
        field<s32>(query, 0x18) = 0;
        field<s32>(query, 0x1C) = 0;
        field<s32>(query, 0x20) = 0;
        field<f32>(query, 0x24) = 0.0f;
        field<u8>(query, 0x28) = 0;
        field<u8>(query, 0x29) = 1;
        field<s32>(query, 0x4) = (s32)&mLineDelegate;
        field<s32>(query, 0xC) = mId;
        field<s32>(query, 0x14) = 0x7F;
        field<s32>(query, 0x1C) = (s32)&mPrevTipPosition;
        field<s32>(query, 0x20) = (s32)&contact->mPosition;
        bool isBlocked = sCollisionMgr->checkLine((SweepQuery*)query, 3);
        if (isBlocked) return false;
    }
    return true;
}

void ObjHookShot::updatePosition()
{
    sead::Matrix34f rotation;
    sead::Vector3f offset;
    f32 y;
    mPosition = mTipPosition;
    f32 deltaX = mChainStartPosition.x - mTipPosition.x;
    f32 deltaZ = mChainStartPosition.z - mTipPosition.z;
    f32 rate = __builtin_sqrtf(deltaX * deltaX + deltaZ * deltaZ) * 0.375f;
    if (rate < 1.0f) {
        y = mChainStartPosition.y;
        mPosition.y = y + (mTipPosition.y - y) * rate;
    }
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.3f;
    makeRotation(&rotation, 0, mAngle, 0);
    transformPoint(&offset, &rotation, &offset);
    mPosition.setAdd(mPosition, offset);
}

ObjHookShot::ObjHookShot(ActorParam* param)
    : Actor(param)
{
    s32 b20e0;
    f32 b10e0;
    f32 b10dc;
    s32 b10d8;
    s32 b10d0;
    s32 b10cc;
    s32 b10c8;
    s32 b10b0;
    s32 modelCreateArg2[15];
    s32 modelCreateArg[15];
    f32 b90;
    f32 b4c;
    sead::Vector3f vector;
    ModelResource* modelResource;
    s32 v = data_006A16B8;
    s32 v2 = data_006A16BC;
    mSweepDelegate.mOwner = this;
    mSweepDelegate.mFunction[0] = v;
    mSweepDelegate.mFunction[1] = v2;
    s32 v3 = data_006A16C0;
    s32 v4 = data_006A16C4;
    mLineDelegate.mOwner = this;
    mLineDelegate.mFunction[0] = v3;
    mLineDelegate.mFunction[1] = v4;
    mItemShape = NULL;
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mHitMaterial = 0x19;
    mHitActorId = 0;
    mPushBackDistance = 0.0f;
    mHookedSwitch = NULL;
    mHookedEnemyId = 0;
    mHookModel = NULL;
    mChainModels = NULL;
    mHookShadow = NULL;
    mChainShadows = NULL;
    mHitDelegate.mOwner = NULL;
    s32 v5 = data_006A1768;
    s32 v6 = data_006A176C;
    mHitDelegate.mFunction[0] = v5;
    mHitDelegate.mFunction[1] = v6;
    field<s32>(((ModelCreateArg*)modelCreateArg), 0x1C) = (s32)&mItemDelegate;
    mItemDelegate.mOwner = NULL;
    s32 v7 = data_006A1768;
    s32 v8 = data_006A176C;
    mItemDelegate.mFunction[0] = v7;
    mItemDelegate.mFunction[1] = v8;
    mReleaseFrames = 0;
    mIsReturning = false;
    mWasInLava = false;
    mIsInLava = false;
    mIsShadowLink = false;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 x2 = 0.7f;
    mLavaNormal.z = sead::Vector3f::zero.z;
    mLavaNormal.x = x;
    mLavaNormal.y = y;
    mShadowLinkId = 0;
    mShadowLinkId = param->mParentId;
    s32 v9 = toInt(param->mFloatArg);
    s32 v10 = v9 >= 0xA ? 1 : 0;
    s32 v11 = (s32)(((s64)0x66666667 * v9) >> 32);
    s32 v12 = -((v11 >> 2) - (v11 >> 0x1F));
    s32 v13 = v12 * 5;
    s32 v14 = v9 + (v13 << 1) == 0 ? v9 + (v13 << 1) : 1;
    mIsLv2 = v14;
    f32 x3 = (v14 != 0 ? x2 : 0.4f) * 4.5454545f;
    s32 v15 = toInt(x3);
    if ((f32)v15 != x3 && 0.0f <= x3) v15++;
    mChainShapes = (CollisionShape**)operator new[](v15 << 2);
    void* p = operator new[](v15 * 0x64 + 8);
    if (p) {
        field<s32>(p, 0x0) = 0x64;
        field<s32>(p, 0x4) = v15;
        __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x8, (void*)&func_004EE484, 0x64, v15);
        p = (u8*)p + 0x8;
    }
    s32 shadowLinkId = mShadowLinkId;
    mChainColliders = (Collider*)p;
    if (shadowLinkId == 0) {
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        vector.x = playerPosition->x;
        vector.y = playerPosition->y;
        vector.z = playerPosition->z;
    } else {
        Actor* actor6 = sActorMgr->mTable.findById(shadowLinkId);
        EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(actor6);
        if (!enemyShadowLink) {
            mIsDead = true;
            return;
        }
        vector = enemyShadowLink->mPosition;
        mIsShadowLink = true;
    }
    f32 x16 = vector.y + 0.8f;
    sinCos(&b10e0, &b10dc, mAngle);
    f32 x21 = b10dc * 0.65f;
    (f32&)((ModelCreateArg*)modelCreateArg)->mSkeletonState = b10e0 * 0.65f;
    (f32&)((ModelCreateArg*)modelCreateArg)->mMaterialStates = 0.0f;
    field<f32>(((ModelCreateArg*)modelCreateArg), 0x38) = x21;
    mPosition.setAdd(mPosition, *(sead::Vector3f*)&((ModelCreateArg*)modelCreateArg)->mSkeletonState);
    mTipPosition.x = mPosition.x;
    mTipPosition.y = mPosition.y;
    mTipPosition.z = mPosition.z;
    mTipPosition.y = x16;
    mPrevTipPosition = mTipPosition;
    for (s32 i = 0; v15 > i; i++) {
        b10d0 = 6;
        mChainShapes[i] = createCollisionShape(&b10d0);
        CollisionShape* chainShapes = mChainShapes[i];
        chainShapes->mPosition = mTipPosition;
        field<f32>(mChainShapes[i], 0x58) = 0.22f;
        mChainShapes[i]->update();
    }
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_DungeonWater || course == cCourse_DungeonHagure || course == cCourse_DungeonKame || course == cCourse_DungeonGanon) {
        b10d8 = 6;
        CollisionShape* collisionShape = createCollisionShape(&b10d8);
        mItemShape = collisionShape;
        collisionShape->mPosition = mPosition;
        field<f32>(mItemShape, 0x58) = 0.22f;
        mItemShape->update();
    }
    mChainStartPosition = mPosition;
    mStartOffset.setSub(mChainStartPosition, vector);
    mStateMachine.mStateNum = 8;
    mStateMachine.mOwner = this;
    void* p3 = operator new[](128);
    mStateMachine.mEnter = (StateMachine<ObjHookShot>::Enter*)p3;
    mStateMachine.mExecute = (StateMachine<ObjHookShot>::Execute*)((u8*)p3 + mStateMachine.mStateNum * 8);
    s32 v26 = (s32)((u8*)p3 + -0x8);
    s32 j = 8;
    do {
        s32 v27 = v26 + 8;
        v26 += 16;
        f32 x50 = data_006A1764;
        j--;
        field<f32>(v27, 0x0) = data_006A1760;
        field<f32>(v27, 0x4) = x50;
        copy<2>((void*)v26, (void*)&data_006A1760);
    } while (j != 0);
    u8 stateNum = mStateMachine.mStateNum;
    void* p4 = operator new[](stateNum << 3);
    mStateMachine.mExit = (StateMachine<ObjHookShot>::Exit*)p4;
    if (stateNum > 0) {
        s32 v29 = (s32)((u8*)p4 + -0x8);
        if ((stateNum & 1) != 0) {
            v29 += 8;
            s32 v30 = data_006A16DC;
            field<s32>(v29, 0x0) = data_006A16D8;
            field<s32>(v29, 0x4) = v30;
        }
        s32 v31 = stateNum >> 1;
        if (v31 != 0) {
            do {
                f32 x55 = (f32&)data_006A16DC;
                s32 v32 = v29 + 8;
                v29 += 16;
                v31--;
                field<f32>(v32, 0x0) = (f32&)data_006A16D8;
                field<f32>(v32, 0x4) = x55;
                copy<2>((void*)v29, (void*)&data_006A16D8);
            } while (v31 != 0);
        }
    }
    if (8 > 0) {
        void* p5 = operator new[](0x128, NULL, 4);
        if (p5) {
            field<s32>(p5, 0x0) = 0x24;
            field<s32>(p5, 0x4) = 8;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p5 + 0x8, (void*)&func_0010BDF0, 0x24, 8);
            p5 = (u8*)p5 + 0x8;
        }
        if (p5) {
            field<s32>(this, 0x4A4) = 8;
            field<s32>(this, 0x4A8) = (s32)p5;
        }
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 8;
    ((StateMachineBase*)&mStateMachine)->setName(0, "cState_Release");
    StateMachine<ObjHookShot>::Enter* enter = mStateMachine.mEnter;
    f32 x68 = data_006A16D0;
    f32 x69 = data_006A16D4;
    f32 x70 = data_006A16CC;
    f32 x71 = (f32&)data_006A16D8;
    f32 x72 = (f32&)data_006A16DC;
    field<f32>(enter, 0x0) = data_006A16C8;
    field<f32>(enter, 0x4) = x70;
    StateMachine<ObjHookShot>::Execute* execute = mStateMachine.mExecute;
    field<f32>(execute, 0x0) = x68;
    field<f32>(execute, 0x4) = x69;
    StateMachine<ObjHookShot>::Exit* exit = mStateMachine.mExit;
    field<f32>(exit, 0x0) = x71;
    field<f32>(exit, 0x4) = x72;
    ((StateMachineBase*)&mStateMachine)->setName(1, "cState_Return");
    f32 x77 = data_006A16E8;
    f32 x78 = data_006A16EC;
    copy<2>(&mStateMachine.mEnter[1], (void*)data_006A16E0);
    StateMachine<ObjHookShot>::Execute* execute2 = mStateMachine.mExecute;
    field<f32>(execute2, 0x8) = x77;
    field<f32>(execute2, 0xC) = x78;
    StateMachine<ObjHookShot>::Exit* exit2 = mStateMachine.mExit;
    field<f32>(exit2, 0x8) = x71;
    field<f32>(exit2, 0xC) = x72;
    ((StateMachineBase*)&mStateMachine)->setName(2, "cState_ReturnPutAway");
    StateMachine<ObjHookShot>::Enter* enter2 = mStateMachine.mEnter;
    f32 x83 = data_006A16F4;
    f32 x84 = data_006A16F8;
    f32 x85 = data_006A16FC;
    field<f32>(enter2, 0x10) = data_006A16F0;
    field<f32>(enter2, 0x14) = x83;
    StateMachine<ObjHookShot>::Execute* execute3 = mStateMachine.mExecute;
    field<f32>(execute3, 0x10) = x84;
    field<f32>(execute3, 0x14) = x85;
    StateMachine<ObjHookShot>::Exit* exit3 = mStateMachine.mExit;
    field<f32>(exit3, 0x10) = x71;
    field<f32>(exit3, 0x14) = x72;
    ((StateMachineBase*)&mStateMachine)->setName(3, "cState_Stick");
    StateMachine<ObjHookShot>::Enter* enter3 = mStateMachine.mEnter;
    s32 v43 = data_006A1704;
    f32 x90 = data_006A1708;
    f32 x91 = data_006A170C;
    field<f32>(enter3, 0x18) = data_006A1700;
    field<s32>(enter3, 0x1C) = v43;
    StateMachine<ObjHookShot>::Execute* execute4 = mStateMachine.mExecute;
    field<f32>(execute4, 0x18) = x90;
    field<f32>(execute4, 0x1C) = x91;
    StateMachine<ObjHookShot>::Exit* exit4 = mStateMachine.mExit;
    field<f32>(exit4, 0x18) = x71;
    field<f32>(exit4, 0x1C) = x72;
    ((StateMachineBase*)&mStateMachine)->setName(4, "cState_StickLast");
    StateMachine<ObjHookShot>::Enter* enter4 = mStateMachine.mEnter;
    s32 v46 = data_006A1714;
    f32 x96 = data_006A1718;
    f32 x97 = data_006A171C;
    field<f32>(enter4, 0x20) = data_006A1710;
    field<s32>(enter4, 0x24) = v46;
    StateMachine<ObjHookShot>::Execute* execute5 = mStateMachine.mExecute;
    field<f32>(execute5, 0x20) = x96;
    field<f32>(execute5, 0x24) = x97;
    StateMachine<ObjHookShot>::Exit* exit5 = mStateMachine.mExit;
    field<f32>(exit5, 0x20) = x71;
    field<f32>(exit5, 0x24) = x72;
    ((StateMachineBase*)&mStateMachine)->setName(5, "cState_StickPutAway");
    StateMachine<ObjHookShot>::Enter* enter5 = mStateMachine.mEnter;
    f32 x102 = data_006A1724;
    f32 x103 = data_006A1728;
    f32 x104 = data_006A172C;
    field<f32>(enter5, 0x28) = data_006A1720;
    field<f32>(enter5, 0x2C) = x102;
    StateMachine<ObjHookShot>::Execute* execute6 = mStateMachine.mExecute;
    field<f32>(execute6, 0x28) = x103;
    field<f32>(execute6, 0x2C) = x104;
    StateMachine<ObjHookShot>::Exit* exit6 = mStateMachine.mExit;
    field<f32>(exit6, 0x28) = x71;
    field<f32>(exit6, 0x2C) = x72;
    ((StateMachineBase*)&mStateMachine)->setName(6, "cState_HookedSwitchPull");
    StateMachine<ObjHookShot>::Enter* enter6 = mStateMachine.mEnter;
    f32 x109 = data_006A1734;
    f32 x110 = data_006A1738;
    f32 x111 = data_006A173C;
    field<f32>(enter6, 0x30) = data_006A1730;
    field<f32>(enter6, 0x34) = x109;
    StateMachine<ObjHookShot>::Execute* execute7 = mStateMachine.mExecute;
    field<f32>(execute7, 0x30) = x110;
    field<f32>(execute7, 0x34) = x111;
    StateMachine<ObjHookShot>::Exit* exit7 = mStateMachine.mExit;
    field<f32>(exit7, 0x30) = x71;
    field<f32>(exit7, 0x34) = x72;
    ((StateMachineBase*)&mStateMachine)->setName(7, "cState_HookedEnemy");
    StateMachine<ObjHookShot>::Enter* enter7 = mStateMachine.mEnter;
    s32 k = 0;
    f32 x116 = data_006A1744;
    f32 x117 = data_006A1748;
    f32 x118 = data_006A174C;
    field<f32>(enter7, 0x38) = data_006A1740;
    field<f32>(enter7, 0x3C) = x116;
    StateMachine<ObjHookShot>::Execute* execute8 = mStateMachine.mExecute;
    field<f32>(execute8, 0x38) = x117;
    field<f32>(execute8, 0x3C) = x118;
    StateMachine<ObjHookShot>::Exit* exit8 = mStateMachine.mExit;
    field<f32>(exit8, 0x38) = x71;
    field<f32>(exit8, 0x3C) = x72;
    if (v15 > 0) {
        do {
            s32 v53 = k * 0x19;
            field<s32>(mChainColliders, v53 * 4 + 0x10) = (s32)mChainShapes[k];
            b10cc = mId;
            ((Collider*)((u8*)mChainColliders + v53 * 4))->setOwner(&b10cc);
            k++;
        } while (v15 > k);
    }
    CollisionShape* itemShape = mItemShape;
    if (itemShape) {
        s32 id = mId;
        mItemCollider.mShape = itemShape;
        b20e0 = id;
        mItemCollider.setOwner(&b20e0);
    }
    HitAttr* hitAttr = getHitAttr(mIsLv2 ? 1 : 0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    s32 v58 = data_006A1750;
    s32 v59 = data_006A1754;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v58;
    mHitDelegate.mFunction[1] = v59;
    for (s32 m = 0; m < v15; m++) {
        HitAttr* hitAttr4 = getHitAttr(mIsLv2 ? 1 : 0);
        b10b0 = mId;
        initCollider(&mChainColliders[m], mChainShapes[m], hitAttr4, &b10b0, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
    }
    if (mItemShape) {
        s32 v62 = data_006A1758;
        s32 v63 = data_006A175C;
        s32 v64 = field<s32>(((ModelCreateArg*)modelCreateArg), 0x1C);
        field<s32>(v64, 0x4) = (s32)this;
        field<s32>(v64, 0x8) = v62;
        field<s32>(v64, 0xC) = v63;
        HitAttr* hitAttr6 = getHitAttr(mIsLv2 ? 1 : 0);
        ContactDelegate* contactDelegate = (ContactDelegate*)field<s32>(((ModelCreateArg*)modelCreateArg), 0x1C);
        b10c8 = mId;
        initCollider(&mItemCollider, mItemShape, hitAttr6, &b10c8, mRoom, contactDelegate, 0xFFFF);
    }
    if (mIsShadowLink) {
        s32 n = 0;
        if (v15 > 0) {
            do {
                s32 v67 = n * 0x19;
                sCollisionMgr->removeCollider((Collider*)((u8*)mChainColliders + v67 * 4));
                sCollisionMgr->addCollider((Collider*)((u8*)mChainColliders + v67 * 4), 3);
                n++;
                field<u16>(mChainColliders, v67 * 4 + 0x32) = 0x920;
                field<u8>(mChainColliders, v67 * 4 + 0x22) = 5;
            } while (v15 > n);
        }
    }
    s32 v72 = 0;
    if (v15 > 0) {
        do {
            CollisionShape* chainShapes2 = mChainShapes[v72];
            s32 v73 = chainShapes2->mFlags | 8;
            chainShapes2->mFlags = v73;
            CollisionShape* chainShapes3 = mChainShapes[v72];
            v72++;
            chainShapes3->mFlags = v73 | 0x80000;
        } while (v15 > v72);
    }
    sinCos(&b4c, &b90, mAngle);
    bool isLv2 = mIsLv2;
    f32 x125 = b4c;
    f32 x126 = b90;
    if (!isLv2) x2 = 0.4f;
    mVelocity.x = x125 * x2;
    mVelocity.y = 0.0f;
    mVelocity.z = x126 * x2;
    if (mShadowLinkId == 0) {
        modelResource = getPlayerHookShotResource();
    } else {
        modelResource = sPlayerObjectMgr->mModelResources->loadItemModel(4, v10 == 0 ? (!isLv2 ? 1 : 2) : 0);
    }
    ModelData* modelData = modelResource->findModel("Hook");
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = modelData;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 0;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    mHookModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    mHookShadow = createShadow(0);
    ModelData* modelData2 = modelResource->findModel("Chain");
    new (((ModelCreateArg*)modelCreateArg2)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelCreateArg2)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg2)->mModelData = modelData2;
    ((ModelCreateArg*)modelCreateArg2)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg2)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg2)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg2)->mFlags = 0;
    ((ModelCreateArg*)modelCreateArg2)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg2)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg2)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg2)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg2)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg2)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg2)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg2)->mModelKind = 1;
    s32 v79 = mIsLv2 ? 0xC : 9;
    mChainModels = (ActorModel**)operator new[](v79 << 2);
    for (s32 v81 = 0; v81 < v79; v81++) {
        mChainModels[v81] = createActorModel(((ModelCreateArg*)modelCreateArg2));
        if (mChainShadows) mChainShadows[v81] = createShadow(1);
    }
    mStateMachine.change(cState_Release);
    updatePosition();
    updateModels();
    moveTip();
    mHookShadow->setVisible(false);
}

ObjHookShot::~ObjHookShot()
{

}

void EnemySoldier::loseShield()
{
    dropShield();
    mStateMachine.change(9);
}

void EnemySoldier::exitCharge(s32 next)
{
    if (next != 0xA) {
        mVelocity.x = 0.0f;
        mVelocity.z = 0.0f;
        mEnemyFlags &= ~8;
    }
    mWatchesForPlayer = true;
    mSpeed = mSpeeds->mWalkSpeed;
}

void EnemySoldier::enterCharge()
{
    f32 x;
    if ((u8)mStateMachine.mPrevState == 3 && getAnim() == 3) {
        playSE(sead::SafeString("SE_Soldier_DASH"), NULL);
        setAnim(4, -1, false);
        mIsDashAnim = true;
    } else {
        SoundHandle sound2;
        func_0014E76C((S_0014E76C*)this, "SE_Soldier_DASH", &sound2);
        sound2.setStartDelay(0xF);
        setAnim(2, -1, true);
        mIsDashAnim = false;
    }
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mWatchesForPlayer = false;
    mSpeed = mSpeeds->mChargeSpeed;
    mEnemyFlags |= 8;
}

void EnemySoldier::executeShieldHook()
{
    f32 x;
    turnTo(sPlayerMgr->mPlayerPosition, 0x38E38E3, 0.1f);
    if ((s32)mStateMachine.mTimer >= 0x14 || mPrevPosition.x != mPosition.x || mPrevPosition.z != mPosition.z) mStateMachine.change(cState_Charge);
}

bool EnemySoldier::onShieldContact(ContactInfo* contact)
{
    s32 effect[3];
    xlink::EventELink* id;
    mShieldHitKind = contact->mOtherAttr->mHitKind;
    mIsShieldHit = true;
    mShieldHit->add(NULL, contact);
    if (mHasShield) {
        HitKind hitKind = contact->mOtherAttr->mHitKind;
        if (hitKind == cHitKind_HookShot) {
            mShieldHookShotId = contact->mOtherId;
            mStateMachine.change(cState_ShieldHook);
        } else if (hitKind == cHitKind_Net && (u8)mStateMachine.mState != 4) {
            xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
            xlink::EventELink* event = NULL;
            if (!effects) {
                id = event;
            } else {
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "ReactInvalid");
                event = ((xlink::HandleELink*)effect)->mEvent;
                id = (xlink::EventELink*)((xlink::HandleELink*)effect)->mId;
            }
            if (event && (u32)event->mId == (u32)(s32)id) event->setPosition(&contact->mPosition);
            ::playReflectSound(0xE, this, &contact->mPosition, 0);
        }
    }
    return true;
}

bool EnemySoldier::onSwordContact(ContactInfo* contact)
{
    mShieldHit->add(NULL, contact);
    sSoundMgr->playPlayerSEAt("SE_PL_Sword_HIT_SWORD", &contact->mPosition);
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) mShieldHitKind = otherAttr->mHitKind;
    return true;
}

// Walks on for half a second, then stands and turns to the player, and gives up in the end.
void EnemySoldier::searchPlayer()
{
    sead::Vector3f ahead;
    f32 x;
    s32 lostFrames = mLostFrames;
    if ((u32)lostFrames >= 0x6E) {
        mStateMachine.change(2);
        return;
    }
    mLostFrames = lostFrames + 1;
    if ((u32)(lostFrames + 1) > 0x1E) {
        mVelocity.x = 0.0f;
        mVelocity.z = 0.0f;
        s32 turnStep = mTurnsFast ? 0x4444440 : 0x1B4E81A;
        walkToward(Actor::getPlayerPosition(), turnStep, 0.0f);
        return;
    }
    ahead.x = 0.0f;
    ahead.y = 0.0f;
    ahead.z = 1.0f;
    rotateY(&ahead, mAngle);
    ahead.setAdd(ahead, mPosition);
    walkToward(&ahead, 0x16C16C1, mSpeed);
}

void EnemySoldier::endShieldHook()
{
    mStateMachine.change(cState_Charge);
}

void MainCamera::hold()
{
    mStack->hold();
}

void SoundMgr::playShadowLinkHookShotReturn()
{
    s32 v8;
    EnemyShadowLink* shadowLink = mShadowLink;
    if (shadowLink) {
        {
            SoundHandle soundHandle;
            soundHandle.setPlayerId(0x4000008);
            if (mShadowLink->mWeapons.mHookShot.mLevel < 2) {
                mShadowLink->playSE2(sead::SafeString("SE_PL_HookShot_RETURN"), &soundHandle);
                return;
            }
            v8 = mShadowLink->playSE2(sead::SafeString("SE_PL_HookShot_RETURN_Lv2"), &soundHandle);
        }
        shadowLink = (EnemyShadowLink*)v8;
    }
}

void SoundMgr::playShadowLinkHookShotRelease()
{
    s32 v8;
    EnemyShadowLink* shadowLink = mShadowLink;
    if (shadowLink) {
        {
            SoundHandle soundHandle;
            soundHandle.setPlayerId(0x4000008);
            if (mShadowLink->mWeapons.mHookShot.mLevel < 2) {
                mShadowLink->playSE2(sead::SafeString("SE_PL_HookShot_RELEASE"), &soundHandle);
                return;
            }
            v8 = mShadowLink->playSE2(sead::SafeString("SE_PL_HookShot_RELEASE_Lv2"), &soundHandle);
        }
        shadowLink = (EnemyShadowLink*)v8;
    }
}

ModelResource* getPlayerHookShotResource()
{
    return sPlayerObjectMgr->mModelResources->mItemResources[4];
}
