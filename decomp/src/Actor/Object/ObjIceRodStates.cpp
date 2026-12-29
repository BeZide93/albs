#include "Actor/Object/ObjIceRodStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/IcicleOffset.hpp"
#include "Actor/Object/ObjIceRod.hpp"
#include "Actor/Object/ObjIcicle.hpp"
#include "Actor/Object/ObjSandRodSight.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/S_00725B50.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/IsInCave.hpp"
#include "Field/IsInField.hpp"
#include "Field/MapRoom.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "Types.hpp"

extern s32 data_007279C8;
extern S_00725B50* data_007279CC;

void ObjIceRod::executeIcicle()
{
    mIsDead = true;
}

bool ObjIceRod::cancel()
{
    s32 isCanceled;
    s32 icicleNum;
    if ((u8)mStateMachine.mState != cState_Wait) {
        isCanceled = 0;
    } else {
        s32 i = 0;
        do {
            s32 icicleId = mIcicleIds[i];
            if (icicleId != 0) {
                Actor* actor = sActorMgr->mTable.findById(icicleId);
                actor = sead::DynamicCast<ObjIcicle>(actor);
                if (actor) {
                    actor->mIsDead = true;
                    mIcicleIds[i] = 0;
                }
            }
            i++;
            icicleNum = mIsLv2 ? 4 : 1;
        } while (icicleNum > i);
        isCanceled = 1;
        mIsDead = isCanceled;
    }
    return isCanceled;
}

bool ObjIceRod::dropIcicles()
{
    s32 delays[5];
    s32 v10;
    s32 icicleNum;
    s32 v;
    if (!mIsDead) {
        bool isLv2 = mIsLv2;
        s32 i = 0;
        while (!mIsPlaced[i]) {
            i++;
            s32 v2 = isLv2 ? 4 : 1;
            if (v2 <= i) {
                mIsDead = true;
                v = 0;
                return v;
            }
        }
        if (isLv2) {
            delays[0] = 0;
            bool v3 = mCanDropFirst[0];
            delays[1] = 0;
            bool canDropFirst = mCanDropFirst[1];
            s32 firstNum = v3 ? 1 : 0;
            delays[2] = 0;
            bool canDropFirst2 = mCanDropFirst[2];
            delays[3] = 0;
            bool canDropFirst3 = mCanDropFirst[3];
            if (canDropFirst) firstNum++;
            if (canDropFirst2) firstNum++;
            if (canDropFirst3) firstNum++;
            if (firstNum > 0) {
                u32 firstPick = sPadMgr->mRandom.getU32(firstNum);
                s32 firstIndex = -1;
                for (s32 j = 0; j < 4; j++) {
                    if (mCanDropFirst[j]) {
                        firstPick = (s32)firstPick - 1;
                        if ((s32)firstPick < 0) {
                            firstIndex = j;
                            break;
                        }
                    }
                }
                delays[0] = 0;
                delays[1] = 5;
                delays[2] = 0xA;
                delays[3] = 0xF;
                s32 swapNum = 0;
                do {
                    u32 index1 = sPadMgr->mRandom.getU32(4);
                    u32 index2 = sPadMgr->mRandom.getU32(4);
                    swapNum++;
                    s32 swappedDelay = delays[index2];
                    delays[index2] = delays[index1];
                    delays[index1] = swappedDelay;
                } while (swapNum < 0x14);
                s32 firstDelay = delays[firstIndex];
                if (firstDelay != 0) {
                    if (delays[0] == 0) {
                        v10 = 0;
                        delays[0] = firstDelay;
                    } else if (delays[1] == 0) {
                        v10 = 0;
                        delays[1] = firstDelay;
                    } else if (delays[2] == 0) {
                        v10 = 0;
                        delays[2] = firstDelay;
                    } else {
                        if (delays[3] != 0) goto L74;
                        v10 = 0;
                        delays[3] = firstDelay;
                    }
                    delays[firstIndex] = v10;
                }
            }
        }
    L74:;
        s32 k = 0;
        delays[4] = (s32)data_006F5D5C;
        do {
            s32 icicleId = mIcicleIds[k];
            if (icicleId != 0) {
                Actor* actor = sActorMgr->mTable.findById(icicleId);
                if ((data_007279C8 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007279C8) != 0) data_007279CC = (S_00725B50*)delays[4];
                Actor* actor2 = actor;
                s32 v11 = 0;
                if ((u32)(s32)actor2 != (u32)v11) {
                    actor2 = (Actor*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_007279CC);
                    v11 = 0;
                    if ((u32)(s32)actor2 != (u32)v11) goto L9B;
                }
                actor = NULL;
            L9B:;
                Actor* actor3 = actor;
                if (actor3) {
                    s32 delay = mIsLv2;
                    if (delay != 0) delay = delays[k];
                    ((ObjIcicle*)actor3)->drop(delay);
                }
            }
            if (mIsPlaced[k]) {
                xlink::HandleELink* handleELink = &mSightEffects[k];
                xlink::EventELink* event = handleELink->mEvent;
                if (event && event->mId == handleELink->mId) {
                    nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                    if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                    event->mFlags &= ~4;
                    event->mFlags |= 8;
                }
            }
            k++;
            icicleNum = mIsLv2 ? 4 : 1;
        } while (icicleNum > k);
        mStateMachine.change(cState_Icicle);
        return true;
    }
    v = 0;
    return v;
}

void ObjIceRod::enterWait()
{

}

void ObjIceRod::executeWait()
{
    updateSight();
}

void ObjIceRod::updateSight()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 newEffect[3];
    s32 query[11];
    sead::Vector3f cornerMax;
    sead::Vector3f startPosition;
    sead::Vector3f sightSize;
    sead::Vector3f cornerMin;
    s32 lineStart[3];
    s32 lineEnd[3];
    sead::Vector3f vector;
    f32 b68;
    f32 b64;
    Actor* r5;
    f32 z;
    s32 v;
    s32 y2;
    xlink::HandleELink* handleELink3;
    xlink::EventELink* event3;
    s32 oldIcicleId;
    s32 icicleNum;
    f32 x;
    s32 shadowLinkId = mShadowLinkId;
    if (shadowLinkId == 0) {
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        startPosition.x = playerPosition->x;
        startPosition.y = playerPosition->y;
        z = playerPosition->z;
    } else {
        r5 = sActorMgr->mTable.findById(shadowLinkId);
        v = data_007266C0;
        r5 = sead::DynamicCast<EnemyShadowLink>(r5);
        if (!r5) return;
        startPosition.x = r5->mPosition.x;
        startPosition.y = r5->mPosition.y;
        z = r5->mPosition.z;
    }
    startPosition.z = z;
    f32 startHeight = startPosition.y;
    bool v2 = isInField();
    if (!v2 && !isInCave()) {
        r5 = (Actor*)&sMapMgr;
        MapRoom* currentMapRoom = ((MapMgr*)field<s32>(r5, 0x0))->getCurrentMapRoom();
        x = !currentMapRoom ? 0.0f : currentMapRoom->mParam.mFloatArg;
        f32 ceilingHeight = ((MapMgr*)field<s32>(r5, 0x0))->getFloorHeight() + x + 12.5f - 10.0f;
        if (ceilingHeight < startHeight) startHeight = ceilingHeight;
    }
    sinCos(&b68, &b64, mAngle);
    IcicleOffset* icicleOffset = NULL;
    if (mIsLv2) {
        s32 roundedAngle = degToAngle(22.5f) + mAngle;
        icicleOffset = (s32)((u32)roundedAngle >> 0x1D) != 0 && (s32)((u32)roundedAngle >> 0x1D) != 2 && (s32)((u32)roundedAngle >> 0x1D) != 4 && (s32)((u32)roundedAngle >> 0x1D) != 6 ? &sIcicleOffsetsDiagonal[0] : &sIcicleOffsetsStraight[0];
    }
    s32 index = 0;
    f32 lineBottom = startHeight + -10.0f;
    f32 lineTop = startHeight + 10.0f;
    do {
        f32 sightHeight = -3.40282347e38f;
        f32 lavaMin = 3.40282347e38f;
        mTopHeight = sightHeight;
        f32 lavaMax = sightHeight;
        placeSight(&startPosition, icicleOffset, index, 2.0f);
        sightSize.x = 1.0f;
        sightSize.y = 0.0f;
        sightSize.z = 1.0f;
        field<s16>(query, 0x10) = -1;
        field<s32>(query, 0x0) = 0;
        field<s32>(query, 0x8) = 0;
        field<s32>(query, 0xC) = 0;
        field<s32>(query, 0x14) = 0xFF;
        field<s32>(query, 0x18) = 0;
        field<s32>(query, 0x1C) = 0;
        field<s32>(query, 0x20) = 0;
        field<f32>(query, 0x24) = 0.0f;
        field<u8>(query, 0x28) = 0;
        field<u8>(query, 0x29) = 1;
        field<s32>(query, 0x4) = (s32)&mGroundDelegate;
        field<s32>(query, 0xC) = mId;
        field<s32>(query, 0x14) = 0xC9F;
        field<s32>(query, 0x20) = (s32)lineStart;
        field<s32>(query, 0x1C) = (s32)lineEnd;
        vector.setMul(sightSize, 0.995f);
        vector2 = vector;
        cornerMin.setSub(mSightPosition, vector2);
        vector3.setMul(sightSize, 0.995f);
        vector4 = vector3;
        cornerMax.setAdd(mSightPosition, vector4);
        s32 lavaNum = 0;
        field<f32>(lineStart, 0x4) = lineTop;
        field<f32>(lineEnd, 0x4) = lineBottom;
        s32 hasAnyGround = lavaNum;
        s32 column = lavaNum;
        s32 isPlaceable = lavaNum;
        do {
            f32 x30 = cornerMin.x;
            s32 row = 0;
            f32 x31 = x30 + (cornerMax.x - x30) * (f32)column;
            field<f32>(lineStart, 0x0) = x31;
            field<f32>(lineEnd, 0x0) = x31;
            do {
                f32 z2 = cornerMin.z;
                f32 x32 = z2 + (cornerMax.z - z2) * (f32)row;
                field<f32>(lineStart, 0x8) = x32;
                field<f32>(lineEnd, 0x8) = x32;
                clearContacts();
                f32 prevLavaHeight = mLavaHeight;
                mLavaHeight = -3.40282347e38f;
                mIceHeight = -3.40282347e38f;
                mLineTopHeight = -3.40282347e38f;
                mHasGround = false;
                mHasLava = false;
                mHasIce = false;
                sCollisionMgr->checkLine((SweepQuery*)query, 0xF);
                s32 isLava = 1;
                if (mHasIce && mHasLava && mIceHeight < mLavaHeight) mHasIce = false;
                bool hasGround = mHasGround;
                if (hasGround && mHasLava && !mHasIce) {
                    f32 lavaHeight2 = mLavaHeight;
                    f32 x38 = lavaMax;
                    if (lavaHeight2 < lavaMin) lavaMin = lavaHeight2;
                    if (lavaHeight2 > x38) lavaMax = lavaHeight2;
                    f32 lavaRange = lavaMax - lavaMin;
                    if (sightHeight < lavaMax) sightHeight = lavaMax;
                    f32 x40 = mLineTopHeight;
                    if (lavaRange >= 0.1f) isLava = 0;
                    if (lavaHeight2 != x40) isLava = 0;
                } else {
                    isLava = 0;
                    mLavaHeight = prevLavaHeight;
                }
                hasAnyGround = hasAnyGround != 0 || hasGround ? 1 : 0;
                row++;
                lavaNum += isLava;
            } while (row < 2);
            column++;
        } while (column < 2);
        f32 topHeight = mTopHeight;
        if (!(topHeight - 0.55f > sightHeight) && lavaNum != 0) {
            isPlaceable = 1;
        } else if (hasAnyGround != 0) {
            sightHeight = topHeight;
            isPlaceable = 1;
        }
        s32 v15 = (s32)((u8*)this + index + 0x400);
        s8 wasPlaced = field<s8>(v15, 0x6F);
        mIsPlaced[index] = true;
        mCanDropFirst[index] = !icicleOffset ? 1 : icicleOffset[index].mCanDropFirst;
        IcicleOffset* icicleOffset2 = icicleOffset;
        s32 v17 = index;
        if (isPlaceable == 0) {
            placeSight(&startPosition, icicleOffset2, v17, 2.0f);
            mSightPosition.y = lineBottom;
        } else {
            placeSight(&startPosition, icicleOffset2, v17, 2.0f);
            mSightPosition.y = sightHeight;
        }
        u8 isPlacedNow = field<u8>(v15, 0x6F);
        if (wasPlaced == 0) {
            if (isPlacedNow == 0) goto L22F;
            xlink::HandleELink* handleELink = &mSightEffects[index];
            if (!mEventPlayer.mEffects) {
                handleELink->mEvent = NULL;
                handleELink->mId = 0;
            } else {
                xlink::EventELink* event = handleELink->mEvent;
                if (event && event->mId == handleELink->mId) event->fade();
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), mEventPlayer.mEffects, "Sight");
                *handleELink = (*(xlink::HandleELink*)newEffect);
            }
        } else {
            if (isPlacedNow != 0) goto L1A9;
            xlink::HandleELink* handleELink2 = &mSightEffects[index];
            xlink::EventELink* event2 = handleELink2->mEvent;
            if (!event2 || event2->mId != handleELink2->mId) goto L22F;
            nw::eft::EmitterSet* emitterSet = event2->mEffect.mEmitterSet;
            if (emitterSet && event2->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event2->mFlags = event2->mFlags & ~4 | 8;
        }
        if (field<u8>(v15, 0x6F) == 0) goto L22F;
    L1A9:;
        y2 = bits(mSightPosition.y);
        if (0x42EE0000 <= y2) {
            StageMgr* sStageMgr2 = sStageMgr;
            Course course = sStageMgr2->mLocation.mCourse;
            s32 stage = sStageMgr2->mLocation.mStage;
            if (course == cCourse_CaveLight) {
                if (stage != 0x18) goto L1BF;
            } else if (course != cCourse_CaveDark || stage != 8) {
                goto L1BF;
            }
            mSightPosition.y = flt(y2) + 0.31f;
        }
    L1BF:;
        handleELink3 = &mSightEffects[index];
        event3 = handleELink3->mEvent;
        if (event3 && event3->mId == handleELink3->mId) event3->setPosition(&mSightPosition);
        if (field<u8>(v15, 0x6F) != 0) {
            copy<3>(((xlink::HandleELink*)newEffect), &mSightPosition);
            (f32&)((xlink::HandleELink*)newEffect)->mId = lineTop;
            r5 = (Actor*)&mIcicleIds[index];
            s32 icicleId = field<s32>(r5, 0x0);
            if (icicleId != 0) {
                Actor* actor7 = sActorMgr->mTable.findById(icicleId);
                Actor* actor8 = actor7;
                r5 = actor7;
                if ((data_007279C8 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007279C8) != 0) data_007279CC = (S_00725B50*)data_006F5D5C;
                if (!r5 || !r5->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_007279CC)) actor8 = NULL;
                if (!actor8) goto L259;
                copy<3>(&actor8->mPosition, ((xlink::HandleELink*)newEffect));
                goto L259;
            }
            field<s32>(r5, 0x0) = ObjIcicle::create(mId, (sead::Vector3f*)((xlink::HandleELink*)newEffect), mIsLv2, 2.0f, 2.0f, 3.0f);
            if (mShadowLinkId == 0) goto L259;
            Actor* actor3 = sActorMgr->mTable.findById(field<s32>(r5, 0x0));
            r5 = actor3;
            Actor* actor4 = actor3;
            if ((data_007279C8 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007279C8) != 0) data_007279CC = (S_00725B50*)data_006F5D5C;
            Actor* actor5 = r5;
            s32 v30 = 0;
            if ((u32)(s32)actor5 != (u32)v30) {
                actor5 = (Actor*)r5->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_007279CC);
                v30 = 0;
                if ((u32)(s32)actor5 != (u32)v30) goto L20F;
            }
            actor4 = NULL;
        L20F:;
            Actor* actor6 = actor4;
            if (!actor6) goto L259;
            ((ObjIcicle*)actor6)->setShadowLinkAttack();
            goto L259;
        }
    L22F:;
        r5 = (Actor*)index;
        oldIcicleId = mIcicleIds[(s32)r5];
        if (oldIcicleId != 0) {
            Actor* actor = sActorMgr->mTable.findById(oldIcicleId);
            Actor* actor2 = actor;
            if ((data_007279C8 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007279C8) != 0) data_007279CC = (S_00725B50*)data_006F5D5C;
            if (!actor2 || !actor2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_007279CC)) actor = NULL;
            if (actor) {
                actor->mIsDead = true;
                mIcicleIds[(s32)r5] = 0;
            }
        }
    L259:;
        icicleNum = mIsLv2 ? 4 : 1;
        v = index + 1;
        index = v;
    } while (icicleNum > v);
}

void ObjIceRod::enterIcicle()
{

}

// The sight is kept on whole units of the ground.
void ObjIceRod::placeSight(sead::Vector3f* start, IcicleOffset* offsets, s32 index, f32 distance)
{
    f32 offsetSin;
    f32 offsetCos;
    f32 sin;
    s32 cos[2];
    f32 x;
    sinCos(&sin, (f32*)cos, mAngle);
    f32 targetX = start->x + sin * distance;
    f32 targetZ = start->z + field<f32>(cos, 0x0) * distance;
    if (offsets) {
        IcicleOffset* icicleOffset = &offsets[index];
        f32 front = icicleOffset->mFront;
        f32 side = icicleOffset->mSide;
        s32 angle = mAngle;
        s32 roundedAngle = degToAngle(22.5f) + angle;
        if ((s32)((u32)roundedAngle >> 0x1D) != 0 && (s32)((u32)roundedAngle >> 0x1D) != 2 && (s32)((u32)roundedAngle >> 0x1D) != 4 && (s32)((u32)roundedAngle >> 0x1D) != 6) angle += (s32)(s32)0xE0000000;
        sinCos(&offsetSin, &offsetCos, angle);
        f32 offsetCos2 = offsetCos;
        f32 offsetSin2 = offsetSin;
        targetX = targetX + (offsetSin2 * front + offsetCos2 * side);
        targetZ = targetZ + (offsetCos2 * front + -offsetSin2 * side);
    }
    f32 gridSize = expTable(logTable(2.0f) * 0.0f);
    f32 gridScale = 1.0f / gridSize;
    f32 gridX = targetX * gridScale + 0.5f;
    f32 gridZ = targetZ * gridScale + 0.5f;
    s32 column = toInt(gridX);
    if ((f32)column != gridX && !(0.0f <= gridX)) column--;
    f32 x21 = (f32)column;
    s32 row = toInt(gridZ);
    if ((f32)row != gridZ && !(0.0f <= gridZ)) row--;
    f32 y = start->y;
    mSightPosition.x = x21 * gridSize;
    mSightPosition.y = y;
    mSightPosition.z = (f32)row * gridSize;
}
