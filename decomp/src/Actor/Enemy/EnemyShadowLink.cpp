#include "Actor/Enemy/EnemyShadowLink.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorHeap.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ActorIdRingBuffer.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShadowLinkDelegate.hpp"
#include "Actor/Enemy/EnemyShadowLinkSweepContact.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkBoomerang.hpp"
#include "Actor/Enemy/ShadowLinkBottle.hpp"
#include "Actor/Enemy/ShadowLinkBottleContent.hpp"
#include "Actor/Enemy/ShadowLinkBow.hpp"
#include "Actor/Enemy/ShadowLinkFireRod.hpp"
#include "Actor/Enemy/ShadowLinkFruit.hpp"
#include "Actor/Enemy/ShadowLinkHammer.hpp"
#include "Actor/Enemy/ShadowLinkHintGlasses.hpp"
#include "Actor/Enemy/ShadowLinkHookShot.hpp"
#include "Actor/Enemy/ShadowLinkIceRod.hpp"
#include "Actor/Enemy/ShadowLinkInsectNet.hpp"
#include "Actor/Enemy/ShadowLinkKandelaar.hpp"
#include "Actor/Enemy/ShadowLinkMove.hpp"
#include "Actor/Enemy/ShadowLinkSandRod.hpp"
#include "Actor/Enemy/ShadowLinkShield.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkStateArrow.hpp"
#include "Actor/Enemy/ShadowLinkStateBomb.hpp"
#include "Actor/Enemy/ShadowLinkStateBoomerang.hpp"
#include "Actor/Enemy/ShadowLinkStateDash.hpp"
#include "Actor/Enemy/ShadowLinkStateFireRod.hpp"
#include "Actor/Enemy/ShadowLinkStateHammer.hpp"
#include "Actor/Enemy/ShadowLinkStateHookShot.hpp"
#include "Actor/Enemy/ShadowLinkStateIceRod.hpp"
#include "Actor/Enemy/ShadowLinkStateInsect.hpp"
#include "Actor/Enemy/ShadowLinkStateItem.hpp"
#include "Actor/Enemy/ShadowLinkStateSandRod.hpp"
#include "Actor/Enemy/ShadowLinkStateShield.hpp"
#include "Actor/Enemy/ShadowLinkStateSword.hpp"
#include "Actor/Enemy/ShadowLinkStateTornadeRod.hpp"
#include "Actor/Enemy/ShadowLinkSword.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/ShadowLinkTornadeRod.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/Enemy/ShadowLinkWeaponsFar.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/MassTree.hpp"
#include "Actor/Object/ObjApple.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjBombS.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerAnimResource.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerState.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/BitFlagUtil.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/StringParse.hpp"
#include "Math/Angle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/ShadowLinkBattle.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SequenceSoundHandleDetach.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

extern s32 data_006991B4;
extern s32 data_006991B8;
extern s32 data_006991BC;
extern s32 data_006991C0;
extern s32 data_006991C4;
extern s32 data_006991C8;
extern s32 data_006991CC;
extern s32 data_006991D0;
extern u8 data_006991D4[];
extern s32 data_006991D8;

bool EnemyShadowLink::findNearBomb()
{
    f32 x;
    ActorBase* actor;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** it = sActorMgr2->findNextActor(cActorId_ObjBombS, sActorMgr2->mTable.mActors);
    ActorBase* found = *it;
    ActorBase** next = it;
    found = sead::DynamicCast<ObjBombS>(found);
    if (sActorMgr->mTable.mEnd != next) {
        for (;;) {
            actor = *next;
            actor = sead::DynamicCast<ObjBombS>(actor);
            if (actor) {
                s8 state = field<s8>(actor, 0x500);
                if (state == 0 || state == 4) {
                    f32 dx = mPosition.x - field<f32>(actor, 0x3D0);
                    f32 dz = mPosition.z - field<f32>(actor, 0x3D8);
                    if (dx * dx + dz * dz < 10000.0f) break;
                }
            }
            next = sActorMgr->findNextActor(cActorId_ObjBombS, &next[1]);
            if (sActorMgr->mTable.mEnd == next) goto L60;
        }
        found = actor;
        goto L62;
    }
L60:;
    if (!found) goto L65;
L62:;
    if (field<u8>(found, 0x4F1) == 0) {
        mBombId = found->mId;
        return true;
    }
L65:;
    mBombId = 0;
    return false;
}

void EnemyShadowLink::startClash()
{
    mClashTimer = 0x14;
}

void EnemyShadowLink::onHookShotEnd()
{
    ShadowLinkStateMgr* stateMgr = mStateMgr;
    if (stateMgr->mCurrentState == &stateMgr->mHookShotState && !sActorMgr->mTable.findById(mWeapons.mHookShot.mHookShotId)) mIsHookShotDone = true;
}

f32 EnemyShadowLink::playStrafeAnim()
{
    s32 bd0[43];
    f32 speed;
    s32 anim;
    if (mVelocity.x == 0.0f && mVelocity.z == 0.0f) {
        speed = 1.0f;
    } else {
        copy<3>((void*)((s32)bd0 + 0x8C), &mGoalPosition);
        ((sead::Vector3f*)((s32)bd0 + 0x8C))->setSub(*(sead::Vector3f*)((s32)bd0 + 0x8C), mPosition);
        makeVector((sead::Vector3f*)bd0, mAngle, 1.0f);
        field<f32>(bd0, 0x4) = 0.0f;
        field<s32>(bd0, 0xC) = field<s32>(bd0, 0x8C);
        field<s32>(bd0, 0x10) = field<s32>(bd0, 0x90);
        field<s32>(bd0, 0x14) = field<s32>(bd0, 0x94);
        ((sead::Vector3f*)((s32)bd0 + 0xC))->normalize();
        f32 stepSpeed = 1.2f;
        f32 forwardDot = field<f32>(bd0, 0x0) * field<f32>(bd0, 0xC) + field<f32>(bd0, 0x4) * field<f32>(bd0, 0x10) + field<f32>(bd0, 0x8) * field<f32>(bd0, 0x14);
        if (forwardDot > 0.70711356f) {
            anim = 0xD;
        } else {
            if (forwardDot < -0.70711356f) {
                anim = 0xD;
                goto L71;
            }
            anim = 0xE;
        }
        if (anim != 0xD) {
            makeVector((sead::Vector3f*)((s32)bd0 + 0x74), mAngle + 0x40000000, 1.0f);
            field<f32>(bd0, 0x78) = 0.0f;
            f32 sideDot = field<f32>(bd0, 0xC) * field<f32>(bd0, 0x74) + field<f32>(bd0, 0x10) * 0.0f + field<f32>(bd0, 0x14) * field<f32>(bd0, 0x7C);
            if (sideDot > 0.70711356f || sideDot >= -0.70711356f) goto L51;
            goto L50;
        }
    L71:;
        if (forwardDot > 0.70711356f || forwardDot >= -0.70711356f) goto L51;
    L50:;
        stepSpeed = -1.2f;
    L51:;
        s32 animIndex = mLinkModel.getAnimIndex(anim);
        if (mLinkModel.mLowerAnimator->mTracks->mAnim != animIndex) {
            s32 animIndex3 = mLinkModel.getAnimIndex(anim);
            s32 animIndex5 = mLinkModel.getAnimIndex(animIndex3);
            Animator* lowerAnimator = mLinkModel.mLowerAnimator;
            s32 trackNum = lowerAnimator->mTrackNum;
            s32 isPlaying = lowerAnimator->mTracks->mAnim == animIndex5 ? 1 : 0;
            if ((isPlaying & 1) == 0) {
                field<s32>(bd0, 0x1C) = 3;
                field<s32>(bd0, 0x20) = (s32)bd0 + 0x24;
                field<s32>(bd0, 0x6C) = 0xA;
                field<u8>(bd0, 0x70) = 0;
                field<s32>(bd0, 0x18) = 1;
                field<s32>(bd0, 0x24) = animIndex3;
                field<f32>(bd0, 0x28) = 0.0f;
                field<f32>(bd0, 0x2C) = 1.0f;
                field<f32>(bd0, 0x30) = -1.0f;
                field<f32>(bd0, 0x34) = 1.0f;
                field<s32>(bd0, 0x38) = trackNum | 0xFF;
                mLinkModel.mLowerAnimator->play((AnimRequest*)((s32)bd0 + 0x18));
            }
        }
        speed = stepSpeed;
    }
    return speed;
}

bool EnemyShadowLink::sweepAhead(s32 angle, f32 distance, f32 radius)
{
    sead::Vector3f vector;
    sead::Vector3f point2;
    s32 query[15];
    s32 blankQuery[11];
    s32 end[3];
    sead::Vector3f move;
    sead::Vector3f start;
    sead::Vector3f point;
    f32 x;
    makeVector(&move, angle, distance);
    move.y = 0.0f;
    field<s32>(blankQuery, 0x0) = 0;
    field<s32>(blankQuery, 0x14) = 0xFF;
    field<s32>(blankQuery, 0x4) = 0;
    field<s32>(blankQuery, 0x8) = 0;
    field<s32>(blankQuery, 0xC) = 0;
    field<s16>(blankQuery, 0x10) = -1;
    field<s32>(blankQuery, 0x18) = 0;
    field<s32>(blankQuery, 0x1C) = 0;
    field<s32>(blankQuery, 0x20) = 0;
    field<f32>(blankQuery, 0x24) = 0.0f;
    field<u8>(blankQuery, 0x28) = 0;
    field<u8>(blankQuery, 0x29) = 1;
    memcpy(query, blankQuery, 0x2A);
    field<f32>(query, 0x2C) = 0.0f;
    vector = *&sead::Vector3f::zero;
    point.setAdd(mPrevPosition, move);
    start = point;
    point2.setAdd(mPosition, move);
    s32 z = bits(point2.z);
    f32 x13 = point2.y - 0.2f;
    field<s32>(end, 0x0) = bits(point2.x);
    field<s32>(end, 0x8) = z;
    field<f32>(end, 0x4) = x13;
    field<s32>(query, 0x20) = (s32)&start;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0x4) = (s32)&mSweepContactDelegate;
    field<f32>(query, 0x2C) = radius;
    field<f32>(query, 0x30) = 0.0f;
    field<f32>(query, 0x34) = radius;
    field<f32>(query, 0x38) = 0.0f;
    field<s32>(query, 0xC) = mId;
    field<s32>(query, 0x14) = 0xDDF;
    field<u16>(query, 0x10) = (u16)mRoom;
    clearContacts();
    return sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f);
}

void EnemyShadowLink::postCalc(s32 result)
{
    chaseRate(&mSmoothPosition, mPosition, 0.5f, 0.1f, 3.40282347e38f);
    EnemyBase::postCalc(result);
}

void EnemyShadowLink::chooseCircle()
{
    f32 step;
    if (mMove == cShadowLinkMove_CircleOutward) {
        step = getRandom()->getF32() * 0.03f + 0.03f;
    } else {
        step = getRandom()->getF32() * 0.04f + 0.01f;
    }
    mCircleStep = step;
    mCircleAngle = 0x40000000;
    if ((s32)getRandom()->getU32(0x65) <= 0x32) mCircleAngle = -mCircleAngle;
}

void EnemyShadowLink::moveByHookShot(sead::Vector3f* move)
{
    ShadowLinkStateMgr* stateMgr = mStateMgr;
    bool v = stateMgr->mHookShotState.isState(5);
    if (v) {
        ShadowLinkStateMgr* stateMgr2 = mStateMgr;
        if (stateMgr2->mCurrentState == &stateMgr2->mHookShotState) {
            s8 state = stateMgr2->mHookShotState.mStateMachine.mState;
            if (state != -1) {
                StateMachine<ShadowLinkStateHookShot>::Exit* exit = stateMgr2->mHookShotState.mStateMachine.mExit;
                if (field<s32>(exit, state * 8) == 0) {
                    s32 v3 = field<s32>(exit, state * 8 + 0x4);
                    if ((v3 & 1) == 0 || v3 == 0) goto L2B;
                }
                (stateMgr2->mHookShotState.mStateMachine.mOwner->*exit[state])(0xA);
            }
        L2B:;
            EventPlayer* events = stateMgr2->mHookShotState.mStateMachine.mEvents;
            s32 state2 = (u8)stateMgr2->mHookShotState.mStateMachine.mState;
            stateMgr2->mHookShotState.mStateMachine.mState = 0xA;
            stateMgr2->mHookShotState.mStateMachine.mTimer = 0;
            stateMgr2->mHookShotState.mStateMachine.mPrevState = state2;
            if (events) {
                const char* p = ((u32)field<s32>(stateMgr2, 0x644) > 0xA ? (sead::SafeString*)(field<s32>(stateMgr2, 0x648) + 0x168) : (sead::SafeString*)field<s32>(stateMgr2, 0x648))->cstr();
                stateMgr2->mHookShotState.mStateMachine.mEvents->start(p);
            }
            s8 state3 = stateMgr2->mHookShotState.mStateMachine.mState;
            StateMachine<ShadowLinkStateHookShot>::Enter* enter = stateMgr2->mHookShotState.mStateMachine.mEnter;
            if (field<s32>(enter, state3 * 8) == 0) {
                s32 v8 = field<s32>(enter, state3 * 8 + 0x4);
                if ((v8 & 1) == 0 || v8 == 0) goto L5A;
            }
            (stateMgr2->mHookShotState.mStateMachine.mOwner->*enter[state3])();
        }
    }
L5A:;
    mPosition.setAdd(mPosition, *move);
}

Actor* EnemyShadowLink::checkNextAppleRed()
{
    f32 x;
    if (mAppleRedId == 0 && mAppleRedIds.mNum > 0) {
        s32 first = mAppleRedIds.mFirst;
        s32 capacity = mAppleRedIds.mCapacity;
        s32 id = mAppleRedIds.mIds[(capacity <= first ? first - capacity : first)];
        mAppleRedIds.mFirst = first + 1;
        if (first + 1 >= mAppleRedIds.mCapacity) mAppleRedIds.mFirst = 0;
        mAppleRedIds.mNum--;
        Actor* actor = castToActor(sActorMgr->mTable.findById(id));
        if (actor) {
            f32 dx = actor->mPosition.x - mPosition.x;
            f32 dz = actor->mPosition.z - mPosition.z;
            f32 squaredDistance = dx * dx + dz * dz;
            if (mNearestAppleRedDistance > squaredDistance) {
                mNearestAppleRedDistance = squaredDistance;
                mNearestAppleRedId = id;
            }
            s32 num = mAppleRedIds.mNum;
            if (num < mAppleRedIds.mCapacity) {
                mAppleRedIds.mNum = num + 1;
                s32 capacity2 = mAppleRedIds.mCapacity;
                s32 index = num + mAppleRedIds.mFirst;
                if (index >= capacity2) index -= capacity2;
                mAppleRedIds.mIds[index] = id;
            }
        }
        s32 checkedNum = (u8)(mCheckedAppleRedNum + 1);
        mCheckedAppleRedNum = checkedNum;
        if (checkedNum >= mAppleRedIds.mNum) {
            mNearestAppleRedDistance = 10000.0f;
            mCheckedAppleRedNum = 0;
            mAppleRedId = mNearestAppleRedId;
            return actor;
        }
    }
    return NULL;
}

void EnemyShadowLink::startAim(u16 frames)
{
    sead::Vector3f target;
    sead::Vector3f lead;
    sead::Vector3f toTarget;
    if (mStance == cShadowLinkStance_Normal) {
        mStance = cShadowLinkStance_Aim;
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        target = *sPlayerMgr2->mPlayerPosition;
        lead = *sPlayerMgr2->mPlayerVelocity;
        lead.setMul(lead, 5.0f);
        target.setAdd(target, lead);
        toTarget.setSub(target, mPosition);
        mTargetAngle = (u32)(degToAngle(22.5f) + angleOf(toTarget)) >> 0x1D << 0x1D;
        mStanceTimer = frames;
    }
}

void EnemyShadowLink::updateMove()
{
    s32 newTimer;
    ShadowLinkMove move = mMove;
    if (move != cShadowLinkMove_Away && move != cShadowLinkMove_CircleOutward) {
        u16 moveTimer = mMoveTimer;
        if (moveTimer != 0) {
            newTimer = moveTimer - 1;
        } else {
            s32 playerLife = sPlayerMgr->getLife();
            if ((u32)sPlayerMgr->getLifeMax() > (u32)playerLife || sPlayerMgr->getSwordLevel() == 0) {
                ShadowLinkStateMgr* stateMgr = mStateMgr;
                if (stateMgr->mCurrentState != &stateMgr->mBombState) {
                    if ((s32)getRandom()->getU32(0x65) > 0x32) {
                        if ((s32)getRandom()->getU32(0x65) > 0x28) {
                            if ((s32)getRandom()->getU32(0x65) > 0x32) goto L6D;
                            goto L6A;
                        }
                        ShadowLinkMove move2 = mMove;
                        if (mPlayerDistance > 1.0f) {
                            if (move2 == cShadowLinkMove_Toward) goto L36;
                            if (move2 == cShadowLinkMove_CircleInward) goto L38;
                        } else if (move2 == cShadowLinkMove_Toward || move2 == cShadowLinkMove_CircleInward) {
                            if ((s32)getRandom()->getU32(0x65) <= 0x32) goto L5E;
                            goto L60;
                        }
                        if ((u8)move2 != 2) {
                            if ((u8)move2 == 3) goto L60;
                            goto L6D;
                        }
                    L5E:;
                        mMove = cShadowLinkMove_CircleOutward;
                        goto L6D;
                    L60:;
                        mMove = cShadowLinkMove_Away;
                        goto L6D;
                    }
                    if (mAI.mWantedMove == 2) goto L36;
                L38:;
                    mMove = cShadowLinkMove_Toward;
                    goto L6D;
                L36:;
                    mMove = cShadowLinkMove_CircleInward;
                    goto L6D;
                }
            }
            mMove = cShadowLinkMove_CircleInward;
            if ((s32)getRandom()->getU32(0x65) > 0x32) goto L6D;
        L6A:;
            mCircleAngle = -mCircleAngle;
        L6D:;
            newTimer = (s32)getRandom()->getU32(0x1F) + 0x1E;
        }
        mMoveTimer = newTimer;
    }
}

bool EnemyShadowLink::changeWeapon(ShadowLinkWeaponKind weapon, s32 isForced)
{
    ShadowLinkStateMgr* stateMgr = mStateMgr;
    ShadowLinkWeaponKind newWeapon = weapon;
    if (isForced == 0 && !stateMgr->mCurrentState->mCanChangeWeapon) return false;
    if (stateMgr->mWeapon != cShadowLinkWeapon_Kandelaar && newWeapon == cShadowLinkWeapon_Sword && mWeapons.hasWeapon(cShadowLinkWeapon_Kandelaar) && (((s32)getRandom()->getU32(0x65) <= 0x32 && 0x40400000 >= bits(mPlayerDistance)) || mPlayerDistance <= 2.0f)) newWeapon = cShadowLinkWeapon_Kandelaar;
    if (mStateMgr->mWeapon != cShadowLinkWeapon_InsectNet && newWeapon == cShadowLinkWeapon_Sword && mWeapons.hasWeapon(cShadowLinkWeapon_InsectNet) && (s32)getRandom()->getU32(0x65) <= 0x32 && 0x40800000 >= bits(mPlayerDistance)) newWeapon = cShadowLinkWeapon_InsectNet;
    if (sEventMgr->mCurrent) newWeapon = cShadowLinkWeapon_Sword;
    return mStateMgr->changeWeapon(newWeapon, 0);
}

f32 EnemyShadowLink::getDamageRate(HitInfo* hit)
{
    s8 clothesLevel = mEntry->mClothesLevel;
    return clothesLevel == 1 ? 0.5f : (clothesLevel != 2 ? 1.0f : 0.25f);
}

void EnemyShadowLink::updateTarget()
{
    AnimRequest request;
    Actor* newAppleGreen;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    mTargetPosition.z = playerPosition->z;
    mTargetPosition.x = x;
    mTargetPosition.y = y;
    if (findNearBomb()) {
        Actor* actor = sActorMgr->mTable.findById(mBombId);
        ObjBombS* objBombS = sead::DynamicCast<ObjBombS>(actor);
        if (objBombS) {
            f32 dx = mPosition.x - objBombS->mPosition.x;
            f32 dz = mPosition.z - objBombS->mPosition.z;
            f32 bombDistance = dx * dx + dz * dz;
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 playerDx = objBombS->mPosition.x - playerPosition2->x;
            f32 playerDz = objBombS->mPosition.z - playerPosition2->z;
            f32 playerBombDistance = playerDx * playerDx + playerDz * playerDz;
            if (bombDistance < 16.0f || playerBombDistance > 16.0f || mWeapons.mCurrentWeapon == cShadowLinkWeapon_Sword) {
                if (bombDistance < playerBombDistance && mWeapons.mCurrentWeapon == cShadowLinkWeapon_Sword) {
                    ShadowLinkStateMgr* stateMgr = mStateMgr;
                    if (stateMgr->mCurrentState->mCanChangeWeapon && stateMgr->mBombState.canPickUp(objBombS)) {
                        mTargetPosition = objBombS->mPosition;
                        if (bombDistance < 1.0f && mWeapons.mCurrentWeapon == cShadowLinkWeapon_Sword) mStateMgr->pickUpBomb();
                    }
                }
            } else {
                mTargetPosition = objBombS->mPosition;
            }
        }
    }
    s32 phase = mFrame & 3;
    Actor* fairyActor = sActorMgr->mTable.findById(mFairyId);
    ObjFairy* objFairy = sead::DynamicCast<ObjFairy>(fairyActor);
    Actor* appleGreen = NULL;
    Actor* appleRed = NULL;
    Actor* heart = NULL;
    if (!objFairy) {
        appleGreen = castToActor(sActorMgr->mTable.findById(mAppleGreenId));
        if (!appleGreen) {
            mAppleGreenId = 0;
            appleRed = castToActor(sActorMgr->mTable.findById(mAppleRedId));
            if (!appleRed) {
                mAppleRedId = 0;
                heart = castToActor(sActorMgr->mTable.findById(mHeartId));
                if (!heart) goto LEF;
                mTargetPosition = heart->mPosition;
            } else {
                if (!(appleRed->mPosition.y <= mPosition.y + 1.0f)) goto LEF;
                mTargetPosition = appleRed->mPosition;
            }
        } else {
            if (!(appleGreen->mPosition.y <= mPosition.y + 1.0f)) goto LEF;
            mTargetPosition = appleGreen->mPosition;
        }
    } else {
        if ((u8)objFairy->mStateMachine.mState != 0) goto LFA;
        mTargetPosition = objFairy->mPosition;
    }
    if (mAI.canCatchInsects()) {
        f32 targetDx = mPosition.x - mTargetPosition.x;
        f32 targetDz = mPosition.z - mTargetPosition.z;
        if (targetDx * targetDx + targetDz * targetDz <= 3.0f) changeWeapon(cShadowLinkWeapon_InsectNet, 0);
    }
    if (objFairy) goto LF8;
LEF:;
    if (phase == 3) {
        Actor* newFairy = findNearestActor(cActorId_ObjFairy);
        if (newFairy) mFairyId = newFairy->mId;
    }
LF8:;
    if (appleGreen) goto LFF;
LFA:;
    newAppleGreen = checkNextAppleGreen();
    if (newAppleGreen) mAppleGreenId = newAppleGreen->mId;
LFF:;
    if (!appleRed) {
        Actor* newAppleRed = checkNextAppleRed();
        if (newAppleRed) mAppleRedId = newAppleRed->mId;
    }
    if (!heart && phase == 2) {
        Actor* newHeart = findNearestActor(cActorId_ObjHeart);
        if (newHeart && newHeart->mPosition.y - mPosition.y <= 1.0f) mHeartId = newHeart->mId;
    }
    if (mLinkModel.isAnim(0x87)) {
        AnimTrack* tracks = mLinkModel.mUpperAnimator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) return;
            } else if (frame != tracks->mEndFrame) {
                return;
            }
            if (mWeapons.mCurrentWeapon == cShadowLinkWeapon_Sword) {
                s32 animIndex = mLinkModel.getAnimIndex((s16)mLinkModel.mLowerAnimator->mTracks->mAnim);
                if (!mLinkModel.isAnim(animIndex)) {
                    request.mTrackNumMax = 3;
                    request.mTracks = &request.mTrackBuffer[0];
                    request.mBlendFrames = 0xA;
                    request.mKeepsPrevMoving = false;
                    request.mTrackNum = 1;
                    request.mTrackBuffer[0].mAnim = animIndex;
                    request.mTrackBuffer[0].mStartFrame = 0.0f;
                    request.mTrackBuffer[0].mSpeed = 1.0f;
                    request.mTrackBuffer[0].mEndFrame = -1.0f;
                    request.mTrackBuffer[0].mWeight = 1.0f;
                    request.mTrackBuffer[0].mLoops = -1;
                    mLinkModel.mUpperAnimator->play(&request);
                }
            }
        }
    }
}

bool EnemyShadowLink::isBombBurning(ObjBombS* bomb)
{
    return bomb && bomb->mFuseTimer.mDuration - bomb->mFuseTimer.mTime >= 0x3C ? 1 : 0;
}

Actor* EnemyShadowLink::checkNextAppleGreen()
{
    f32 x;
    if (mAppleGreenId == 0 && mAppleGreenIds.mNum > 0) {
        s32 first = mAppleGreenIds.mFirst;
        s32 capacity = mAppleGreenIds.mCapacity;
        s32 id = mAppleGreenIds.mIds[(capacity <= first ? first - capacity : first)];
        mAppleGreenIds.mFirst = first + 1;
        if (first + 1 >= mAppleGreenIds.mCapacity) mAppleGreenIds.mFirst = 0;
        mAppleGreenIds.mNum--;
        Actor* actor = castToActor(sActorMgr->mTable.findById(id));
        if (actor) {
            f32 dx = actor->mPosition.x - mPosition.x;
            f32 dz = actor->mPosition.z - mPosition.z;
            f32 squaredDistance = dx * dx + dz * dz;
            if (mNearestAppleGreenDistance > squaredDistance) {
                mNearestAppleGreenDistance = squaredDistance;
                mNearestAppleGreenId = id;
            }
            s32 num = mAppleGreenIds.mNum;
            if (num < mAppleGreenIds.mCapacity) {
                mAppleGreenIds.mNum = num + 1;
                s32 capacity2 = mAppleGreenIds.mCapacity;
                s32 index = num + mAppleGreenIds.mFirst;
                if (index >= capacity2) index -= capacity2;
                mAppleGreenIds.mIds[index] = id;
            }
        }
        s32 checkedNum = (u8)(mCheckedAppleGreenNum + 1);
        mCheckedAppleGreenNum = checkedNum;
        if (checkedNum >= mAppleGreenIds.mNum) {
            mNearestAppleGreenDistance = 10000.0f;
            mCheckedAppleGreenNum = 0;
            mAppleGreenId = mNearestAppleGreenId;
            return actor;
        }
    }
    return NULL;
}

Actor* EnemyShadowLink::findNearestActor(s32 actorId)
{
    ActorBase* nearest = NULL;
    ActorMgr* sActorMgr2 = sActorMgr;
    f32 nearestDistance = 10000.0f;
    ActorBase** it = sActorMgr2->findNextActor(actorId, sActorMgr2->mTable.mActors);
    while (sActorMgr->mTable.mEnd != it) {
        ActorBase* actor = *it;
        actor = sead::DynamicCast<Actor>(actor);
        if (actor) {
            f32 actorX = field<f32>(actor, 0x3D0);
            f32 actorZ = field<f32>(actor, 0x3D8);
            sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
            f32 dx = actorX - mPosition.x;
            f32 dz = actorZ - mPosition.z;
            f32 playerDx = actorX - playerPosition->x;
            f32 playerDz = actorZ - playerPosition->z;
            f32 distance = dx * dx + dz * dz;
            if (distance <= playerDx * playerDx + playerDz * playerDz + 10.0f && distance <= nearestDistance) {
                nearestDistance = distance;
                nearest = actor;
            }
        }
        it = sActorMgr->findNextActor(actorId, &it[1]);
    }
    return (Actor*)nearest;
}

void EnemyShadowLink::refreshItems()
{
    ShadowLinkEntry* entry = mEntry;
    mWeapons.mItemX = entry->mItemX;
    field<u8>(this, (0x1488 | 0x1488 >> 0xC)) = entry->mItemY;
    mWeapons.setLevelX((s8)entry->mItemLevelX);
    mWeapons.setLevelY((s8)mEntry->mItemLevelY);
}

void EnemyShadowLink::updateHitFlags()
{
    s32 newFlags;
    s32 actorId;
    HitInfo* hit = mHit;
    if (hit && hit->mKindMask != 0) {
        Actor* actor = sActorMgr->mTable.findById(hit->mAttackerId);
        HitKind kind = mHit->mKind;
        if (kind >= cHitKind_Object && kind != cHitKind_Body && kind != cHitKind_Shield) {
            mHitFlags = 0;
            ShadowLinkState* currentState = mStateMgr->mCurrentState;
            currentState->onHit();
            HitKind kind2 = mHit->mKind;
            u8* hitCounts = &mHitCounts[safeIndex(kind2, 32)];
            (*hitCounts)++;
            mHitFlags |= lsl(1, mHit->mKind);
            if (actor) mAttackerParentId = actor->mParentId;
        }
        HitInfo* hit2 = mHit;
        HitKind kind3 = hit2->mKind;
        if (kind3 == cHitKind_Rod) {
            if (hit2->mElement == 1) {
                mHitFlags |= 2;
                if (hit2->mLayer == 0xC) {
                    if (actor) goto L60;
                    mAttackerParentId = sPlayerMgr->getPlayerId();
                    goto L84;
                }
            }
        } else if (kind3 == cHitKind_Sword) {
            bool v3 = sPlayerMgr->isPlayerState(0x45);
            if (v3) {
                newFlags = mHitFlags | 0x400000;
            } else {
                bool v5 = sPlayerMgr->isPlayerState(0x2E);
                if (!v5 && !sPlayerMgr->isPlayerState(0x2F)) goto L5E;
                newFlags = mHitFlags | 0x800000;
            }
            mHitFlags = newFlags;
        }
    L5E:;
        if (!actor) goto L84;
    L60:;
        actorId = actor->getActorId();
        if (actorId == cActorId_EnemyBee) {
            s32 hitFlags = mHitFlags;
            EnemyBee* enemyBee = sead::DynamicCast<EnemyBee>(actor);
            mHitFlags = hitFlags | 0x100000;
            if (enemyBee && enemyBee->mIsGolden == 1) mHitFlags = hitFlags | 0x300000;
        }
    L84:;
        HitInfo* hit3 = mHit;
        HitKind kind4 = hit3->mKind;
        if (kind4 == cHitKind_Rod) {
            if (hit3->mElement == 2) {
                s32 itemLevel = sPlayerMgr->getItemLevel(7);
                ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
                if ((u32)itemLevel < 3) {
                    sShadowLinkMgr2->setMedalCondition(0x16);
                    return;
                }
                sShadowLinkMgr2->setMedalCondition(0x16);
                sShadowLinkMgr->setMedalCondition(0x17);
            }
        } else {
            if (kind4 == cHitKind_HookShot) {
                sShadowLinkMgr->setMedalCondition(0xA);
                return;
            }
            if (kind4 == cHitKind_Tornado) sShadowLinkMgr->setMedalCondition(0x14);
        }
    }
}

void EnemyShadowLink::updateSafePosition()
{
    sead::Vector3f position;
    sead::Vector3f toHere;
    s32 isNearMiddle = 0;
    StageMgr* sStageMgr2 = sStageMgr;
    s32 stage = sStageMgr2->mLocation.mStage;
    if (sStageMgr2->mLocation.mCourse == cCourse_CrossBattle && stage == 3) {
        f32 x = mPosition.x;
        f32 z = mPosition.z;
        if (__builtin_sqrtf(x * x + z * z) < 8.0f) isNearMiddle = 1;
    }
    if ((isWithoutGround(&mSafePosition) | isNearMiddle) != 0) {
        toHere.setSub(mSafePosition, mPosition);
        s32 angle = angleOf(toHere);
        s32 i = 0;
        for (;;) {
            makeVector(&position, angle, 1.5f);
            position.y = 0.0f;
            position.setAdd(position, mSafePosition);
            if (!isWithoutGround(&position)) break;
            i++;
            angle += 0x20000000;
            if (i >= 8) return;
        }
        mSafePosition = position;
    }
}

bool EnemyShadowLink::avoidSandPillar(s32* angle)
{
    sead::Vector3f direction2;
    sead::Vector3f vector2;
    sead::Vector3f direction;
    sead::Vector3f rodDirection;
    sead::Vector3f vector;
    sead::Vector3f toRod;
    f32 y;
    f32 x;
    s32 isAvoiding;
    mAvoidsSandPillar = false;
    makeVector(&direction, *angle, 1.0f);
    makeVector(&rodDirection, mSandRodAngle, 1.0f);
    rodDirection.y = 0.0f;
    f32 x9 = mSandPillarNormal.x;
    y = mSandPillarNormal.y;
    f32 z = mSandPillarNormal.z;
    if (!(direction.x * x9 + 0.0f * y + direction.z * z < 0.0f)) {
        isAvoiding = 0;
    } else {
        if (rodDirection.x * x9 + 0.0f * y + rodDirection.z * z >= -0.8f) {
            toRod.setSub(mSandRodPosition, mPosition);
            vector = toRod;
            mAvoidsSandPillar = true;
            *angle = angleOf(vector);
        } else {
            direction2.setSub(*Actor::getPlayerPosition(), mSandRodPosition);
            direction2.y = 0.0f;
            crossProduct(&vector2, &rodDirection, &direction2);
            s32 sandRodAngle = mSandRodAngle;
            *angle = vector2.y > 0.0f ? sandRodAngle + 0x40000000 : sandRodAngle + (s32)(s32)0xC0000000;
        }
        isAvoiding = 1;
    }
    return isAvoiding;
}

void EnemyShadowLink::playResultAnim(s32 result)
{
    ShadowLinkState* currentState = mStateMgr->mCurrentState;
    if (!currentState->isState(9)) {
        ShadowLinkState* currentState2 = mStateMgr->mCurrentState;
        currentState2->changeState(9, 1);
    }
    if (result != 0) {
        if (result == 1) {
            if (!mLinkModel.isAnim(0x93)) mLinkModel.playAnim(0x93, 0xA, 1);
        } else {
            if (result != 2) return;
            if (!mLinkModel.isAnim(0x94)) mLinkModel.playAnim(0x94, 0xA, 1);
        }
        mWeapons.setVisible(false);
        mWeapons.hideModels();
        return;
    }
    if (!mLinkModel.isAnim(0x89)) mLinkModel.playAnim(0x89, 0xA, 1);
}

f32 EnemyShadowLink::accelerate(sead::Vector3f* move)
{
    if (mGroundMaterial == 9) {
        mVelocity.setMulAdd(0.05f, *move, mVelocity);
        return 0.05f;
    }
    f32 friction = mFriction;
    f32 rate = friction + (1.0f - friction) * 0.015625f;
    mVelocity.setMulAdd(rate, *move, mVelocity);
    return rate;
}

void EnemyShadowLink::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction == cRT_DalianFaint) sShadowLinkMgr->setMedalCondition(0x25);
    mStateMgr->mCurrentState->startReaction(reaction, damage);
}

EnemyReactionKind EnemyShadowLink::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction == cRT_SandPillarLiftUp || (reaction == cRT_Fall && mStartPosition.y + 0.5f < mPosition.y)) return cRT_None;
    mStatus |= 128;
    return reaction;
}

bool EnemyShadowLink::onMoveContact(ContactInfo* contact)
{
    f32 x;
    f32 y;
    s32 actorId5;
    bool v18;
    f32 y2;
    Actor* other = castToActor(sActorMgr->mTable.findById(contact->mOtherId));
    if (contact->mNormal.y < 0.6f) mWallActorId = contact->mOtherId;
    Actor* actor2 = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor2) {
        s32 actorId = actor2->getActorId();
        if (actorId == cActorId_ObjSandPillar && contact->mNormal.y > 0.6f) {
            s32 itemLevel = sPlayerMgr->getItemLevel(7);
            ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
            if ((u32)itemLevel < 3) {
                sShadowLinkMgr2->setMedalCondition(0x16);
            } else {
                sShadowLinkMgr2->setMedalCondition(0x16);
                sShadowLinkMgr->setMedalCondition(0x17);
            }
        }
    }
    if (other) {
        s32 actorId2 = other->getActorId();
        if (actorId2 == cActorId_MassTileIce) {
            Actor* massTileIce = (Actor*)other->checkDerivedRuntimeTypeInfo(MassTileIce::getRuntimeTypeInfoStatic());
            if (massTileIce) massTileIce = other;
            if (!massTileIce) goto LAB;
            s32 v11 = (u16)contact->mOtherUserData;
            s32 v12 = (u32)field<s32>(massTileIce, 0x61C) > (u32)v11 ? field<s32>(massTileIce, 0x620) + (v11 * 0xF << 2) : field<s32>(massTileIce, 0x620);
            if (field<u8>(v12, 0x34) != 1) goto LAB;
            mIsOnCrackedIce = true;
            if (mWasOnCrackedIce) goto LAB;
            s32 v13 = field<s32>(massTileIce, 0x61C);
            s32 v14 = (u16)contact->mOtherUserData;
            s32 v15 = (u32)v13 > (u32)v14 ? field<s32>(massTileIce, 0x620) + (v14 * 0xF << 2) : field<s32>(massTileIce, 0x620);
            if (field<s32>(v15, 0x24) == 0) goto LAB;
            s32 v16 = field<s32>(massTileIce, 0x620);
            if ((u32)v13 > (u32)v14) v16 = v16 + (v14 * 0xF << 2);
            sead::Vector3f* kclPosition = ((CollisionBody*)field<s32>(v16, 0x24))->getKclPosition();
            f32 x13 = kclPosition->x;
            y = kclPosition->y;
            mCrackedIcePosition.z = kclPosition->z;
            mCrackedIcePosition.x = x13;
            mCrackedIcePosition.y = y;
            goto LAB;
        }
        s32 actorId3 = other->getActorId();
        if (actorId3 == cActorId_MojLavaUp) goto LEB;
    }
    if (contact->mNormal.y > 0.6f && mStartPosition.y - 0.5f <= mPosition.y) {
        ShadowLinkState* currentState = mStateMgr->mCurrentState;
        bool v8 = currentState->isState(3);
        if (v8) {
            s32 prevState = (u8)mReaction->mStateMachine.mPrevState;
            if ((u32)prevState >= 0x15 && (u32)prevState <= 0x1C) goto LA9;
        }
        if (other) {
            s32 actorId4 = other->getActorId();
            if (actorId4 == cActorId_ObjSandPillar && mPosition.y <= mStartPosition.y + 1.0f) goto LAB;
        }
        mSafePosition = mPrevPosition;
        mSafePosition.y = mStartPosition.y;
    }
LA9:;
    if (!other) goto LE2;
LAB:;
    actorId5 = other->getActorId();
    if (actorId5 == cActorId_ObjSandPillar) {
        if (contact->mNormal.y >= 0.1f) {
            if (mPosition.y <= mStartPosition.y + 1.0f) mIsOnSandPillar = true;
        } else {
            mSandPillarTimer = 3;
            mTouchesSandPillar = true;
            mSandPillarNormal = contact->mNormal;
            Actor* sandPillar = (Actor*)other->checkDerivedRuntimeTypeInfo(ObjSandPillar::getRuntimeTypeInfoStatic());
            if (sandPillar) sandPillar = other;
            if (sandPillar) {
                copy<3>(&mSandRodPosition, (u8*)sandPillar + 0x44C);
                mSandRodAngle = field<s32>(sandPillar, 0x458);
            }
        }
    }
LE2:;
    if ((contact->mAttribute & 0x1F) == 6) {
        if (mIsSandPillarAhead || mIsOnSandPillar) goto LEB;
        if (other) {
            s32 actorId6 = other->getActorId();
            if (actorId6 == cActorId_MassTreeApple) goto L107;
        }
        mTouchesCode6 = true;
    }
L107:;
    y2 = contact->mNormal.y;
    if (y2 < 0.5f && contact->mNormal.x * mVelocity.x + y2 * mVelocity.y + contact->mNormal.z * mVelocity.z < 0.0f) {
        mIsPushingWall = true;
        mPushedWallNormal = contact->mNormal;
    }
    v18 = onCollide(contact);
    if (!v18) return v18;
    if (contact->mNormal.y > 0.001f) {
        f32 y3 = mVelocity.y;
        mIsOnGround = true;
        if (y3 < 0.0f) mVelocity.y = 0.0f;
    }
    return true;
LEB:;
    v18 = false;
    return v18;
}

void EnemyShadowLink::updateStatus()
{
    f32 x;
    ((EventPlayerHost&)*this).sf58(0);
    mIsHit = false;
    mIsInDanger = false;
    mAvoidsPlayer = false;
    mFrictionRate = 1.0f;
    mHasGravity = true;
    mLinkModel.mCanLookAt = true;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 dx = playerPosition->x - mPosition.x;
    f32 dz = playerPosition->z - mPosition.z;
    mPlayerDistance = __builtin_sqrtf(dx * dx + dz * dz);
    makeVector(&mFaceDirection, mAngle, 1.0f);
    mFaceDirection.y = 0.0f;
    makeVector(&mMoveDirection, mMoveAngle, 1.0f);
    mMoveDirection.y = 0.0f;
    makeVector(&mPlayerFront, *sPlayerMgr->mPlayerAngle, 3.0f);
    mPlayerFront.y = 0.0f;
    mPlayerFront.setAdd(mPlayerFront, *Actor::getPlayerPosition());
    makeVector(&mPlayerForward, *sPlayerMgr->mPlayerAngle, 1.0f);
    mPlayerForward.y = 0.0f;
    mFromPlayer.setSub(mPosition, *Actor::getPlayerPosition());
    mToPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    if (!mIsHookShotDone) {
        if (!mIsBeeNear) {
            if (mWantsOtherWeapon) {
                ShadowLinkStateMgr* stateMgr = mStateMgr;
                mWantsOtherWeapon = false;
                stateMgr->mSwordState.changeToNextWeapon();
            }
        } else {
            ShadowLinkState* currentState = mStateMgr->mCurrentState;
            currentState->onBeeNear();
        }
    } else {
        bool v15 = mStateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1);
        if (v15) {
            mIsHookShotDone = false;
            ShadowLinkStateMgr* stateMgr2 = mStateMgr;
            bool v17 = stateMgr2->changeWeapon(cShadowLinkWeapon_Sword, 1);
            if (v17) stateMgr2->mCurrentState->returnToWait(0, 1);
            mLinkModel.resetAnim(0);
        }
    }
    mIsBeeNear = false;
    ShadowLinkState* currentState2 = mStateMgr->mCurrentState;
    bool v23 = currentState2->canRespawn();
    if (v23 && mStartPosition.y - 2.0f > mPosition.y) {
        updateSafePosition();
        mPrevPosition = mSafePosition;
        mPosition = mSafePosition;
        mLinkModel.startBlink(0x3C, 0);
        sead::Vector3f* vector3f = &mReaction->mScale;
        vector3f->x = 1.0f;
        vector3f->y = 1.0f;
        vector3f->z = 1.0f;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mMoveInput.x = 0.0f;
        mMoveInput.y = 0.0f;
        mMoveInput.z = 0.0f;
    }
    bool isOpen = isPlayerOpen();
    if (isOpen || mIsOnSandPillar || mIsSandPillarAhead) mMove = cShadowLinkMove_Toward;
    bool v30 = sPlayerMgr->isPlayerState(0x2B);
    if ((v30 || sPlayerMgr->isPlayerState(0x2C) || sPlayerMgr->isPlayerState(0x2F) || sPlayerMgr->isPlayerState(0x2E)) && getRandom()->getU32(0x65) <= 7 && mStateMgr->mCurrentState->mCanChangeWeapon) {
        s32 itemLevel = sPlayerMgr->getItemLevel(0x2C);
        s32 playerDistance = bits(mPlayerDistance);
        if ((u32)itemLevel < 3) {
            if ((u32)(playerDistance + (s32)(s32)0xBFC00000) > 0x400000) goto LFD;
        } else if ((u32)(playerDistance + (s32)(s32)0xBFC00000) > 0xC00000) {
            if (playerDistance <= 0x41000000) goto LFD;
            ((ShadowLinkStateSword*)mStateMgr->mCurrentState)->changeToNextWeapon();
            goto LFD;
        }
        changeWeapon(cShadowLinkWeapon_Shield, 0);
    }
LFD:;
    updateTarget();
    u16 v37 = unkAFC;
    if (v37 != 0) unkAFC = v37 - 1;
    u16 clashTimer = mClashTimer;
    if (clashTimer != 0) {
        s32 v38 = (clashTimer - 1) * 0x10000;
        mClashTimer = (u32)v38 >> 16;
        if ((s32)((u32)v38 >> 16) == 0 && mWeapons.mCurrentWeapon == cShadowLinkWeapon_Sword) {
            mStance = cShadowLinkStance_Normal;
            ShadowLinkState* currentState3 = mStateMgr->mCurrentState;
            currentState3->changeState(0, 1);
        }
    }
    u16 sandPillarTimer = mSandPillarTimer;
    if (sandPillarTimer != 0) mSandPillarTimer = sandPillarTimer - 1;
    u16 respawnTimer = mRespawnTimer;
    if (respawnTimer != 0) mRespawnTimer = respawnTimer - 1;
    u16 v41 = unkB02;
    if (v41 != 0) unkB02 = v41 - 1;
    mFrame++;
    u16 v42 = unkAF8;
    if (v42 != 0) unkAF8 = v42 - 1;
    u16 v43 = unkAFA;
    if (v43 != 0) unkAFA = v43 - 1;
    u16 noHitTimer = mNoHitTimer;
    if (noHitTimer != 0) mNoHitTimer = noHitTimer - 1;
    u16 stanceTimer = mStanceTimer;
    if (stanceTimer != 0) mStanceTimer = stanceTimer - 1;
    mMagic.update(&mWallInfo, false, false);
    mAI.update();
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = mWeapons.mShield.mGuardTimer != 0 ? enemyFlags & ~128 : enemyFlags | 128;
    if (mIsInvincible) {
        if (mMagic.mAmount <= 0.0f) {
            mIsInvincible = false;
            mMagic.mIsInUse = false;
        }
        sSoundMgr->playShadowLinkSE2("SE_PL_INVINCIBILITY", NULL);
    }
    bool v50 = sPlayerMgr->isPlayerState(0x56);
    if (v50 || sPlayerMgr->isPlayerState(0x57)) {
        mIsInDanger = true;
        mAvoidsPlayer = true;
        mDangerDistance = 3.0f;
    }
    bool v51 = sPlayerMgr->isPlayerState(0x38);
    if (v51 || sPlayerMgr->isPlayerState(0x37)) {
        s32 playerDistance2 = bits(mPlayerDistance);
        if (playerDistance2 >= 0x40400000 && 0x40C00000 >= playerDistance2) {
            mIsInDanger = true;
            mAvoidsPlayer = true;
            mDangerDistance = 0.0f;
        }
    }
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2->mLocation.mCourse != cCourse_CrossBattle || sStageMgr2->mLocation.mStage != 2) {
        f32 frontDx = mPlayerFront.x - mPosition.x;
        f32 frontDz = mPlayerFront.z - mPosition.z;
        if (frontDx * frontDx + frontDz * frontDz <= 9.0f && (sPlayerMgr->isPlayerState(0x53) || sPlayerMgr->isPlayerState(0x54))) {
            if (mWeapons.mShield.mModelIndex == 0xD) {
                mIsInDanger = true;
                mAvoidsPlayer = true;
                mDangerDistance = 3.0f;
            } else if (mStateMgr->mCurrentState->mCanChangeWeapon && getRandom()->getU32(0x65) <= 0x50) {
                changeWeapon(cShadowLinkWeapon_Shield, 0);
            }
        }
    }
    if (!mIsInvincible && mIsInDanger) {
        ShadowLinkStateMgr* stateMgr3 = mStateMgr;
        ShadowLinkState* currentState4 = stateMgr3->mCurrentState;
        if (currentState4 != &stateMgr3->mSwordState) currentState4->onDanger();
    }
}

void EnemyShadowLink::addLife(s32 num)
{
    ShadowLinkEntry* entry = mEntry;
    s32 life = mLife;
    if (life < 0) life = 0;
    s32 newLife = num + life;
    s8 lifeMax = entry->mLife;
    if (lifeMax < newLife) newLife = lifeMax;
    setLife(newLife);
}

void EnemyShadowLink::calc()
{
    sead::Vector3f headPosition;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    bool v23;
    f32 y;
    f32 z;
    ShadowLinkState* currentState3;
    bool v5;
    s32 life = mLife;
    if (mIsResultWanted) {
        mIsResultWanted = true;
        ShadowLinkState* currentState = mStateMgr->mCurrentState;
        currentState->startEventResult();
    }
    if (sEventMgr->mCurrent) {
        ShadowLinkStateMgr* stateMgr = mStateMgr;
        ShadowLinkState* currentState2 = stateMgr->mCurrentState;
        if (currentState2 == &stateMgr->mSwordState && currentState2->isState(0)) goto L80;
    }
    updateStatus();
    currentState3 = mStateMgr->mCurrentState;
    v5 = currentState3->isState(3);
    if (!v5 && mLife <= 0) {
        ShadowLinkState* currentState4 = mStateMgr->mCurrentState;
        bool v7 = currentState4->isState(4);
        if (!v7) {
            if (mWeapons.mItemX != cShadowLinkItem_Fairy && mWeapons.mItemY != cShadowLinkItem_Fairy) {
                ShadowLinkState* currentState7 = mStateMgr->mCurrentState;
                currentState7->changeState(4, 1);
                goto L80;
            }
            mWeapons.useFairy();
            resetReaction();
            sead::Vector3f* vector3f = &mReaction->mScale;
            vector3f->x = 1.0f;
            vector3f->y = 1.0f;
            vector3f->z = 1.0f;
            mModelScale.x = 1.0f;
            mModelScale.y = 1.0f;
            mModelScale.z = 1.0f;
            ShadowLinkStateMgr* stateMgr2 = mStateMgr;
            bool v13 = stateMgr2->changeWeapon(cShadowLinkWeapon_Sword, 1);
            if (!v13) {
                ShadowLinkState* currentState5 = mStateMgr->mCurrentState;
                currentState5->changeState(2, 1);
            } else {
                ShadowLinkState* currentState6 = stateMgr2->mCurrentState;
                currentState6->changeState(2, 1);
            }
            mMove = cShadowLinkMove_CircleOutward;
            chooseCircle();
        }
    }
    mWeapons.update();
    v23 = updateDamage();
    if (v23) {
        updateHitFlags();
        mStateMgr->update();
    }
L80:;
    ShadowLinkState* currentState8 = mStateMgr->mCurrentState;
    bool v31 = currentState8->isState(4);
    if (!v31) {
        ShadowLinkState* currentState9 = mStateMgr->mCurrentState;
        bool v33 = currentState9->isState(3);
        if (!v33 && mHasGravity) {
            f32 x65 = mVelocity.y - 0.025f;
            mVelocity.y = x65;
            if (x65 < -0.5f) mVelocity.y = -0.5f;
        }
    }
    mPosition.x += mCarryMove.x;
    mPosition.z += mCarryMove.z;
    move();
    mWasOnCrackedIce = mIsOnCrackedIce;
    mIsOnCrackedIce = false;
    mIsIceAhead = false;
    mIsOnGround = false;
    mTouchesCode6 = false;
    mIsPushingWall = false;
    mIsOnSandPillar = false;
    mIsSandPillarAhead = false;
    StageMgr* sStageMgr2 = sStageMgr;
    s32 stage = sStageMgr2->mLocation.mStage;
    Course course = sStageMgr2->mLocation.mCourse;
    if (course == cCourse_CrossBattle && stage == 3) {
        sweepAhead(mTargetAngle, 2.0f, 0.3f);
    } else if (course == cCourse_CrossBattle && stage == 2) {
        s32 pushAngle = (u32)(mAngle + 0x20000000) >> 0x1E << 0x1E;
        sweepAhead(pushAngle, 0.5f, 0.1f);
        sweepAhead(pushAngle + (s32)(s32)0x80000000, 0.5f, 0.1f);
    }
    if (mSandPillarTimer == 0) mTouchesSandPillar = false;
    updateCollision();
    mStateMgr->postUpdate();
    StageMgr* sStageMgr3 = sStageMgr;
    if (sStageMgr3->mLocation.mCourse == cCourse_CrossBattle && sStageMgr3->mLocation.mStage == 1 && mPosition.z < -9.64f) mPosition.z = -9.64f;
    mLinkModel.update();
    updateModel(NULL, 0);
    mWeapons.updateModels();
    mLinkModel.updateLookAt();
    s32 headJoint = mLinkModel.mHeadJoint;
    sead::Matrix34f* matrix34f = &mLinkModel.mModel->mSkeletonState->mMatrices[headJoint];
    headPosition.x = matrix34f->m[0][3];
    headPosition.y = matrix34f->m[1][3];
    headPosition.z = matrix34f->m[2][3];
    bool isShadowVisible = mGroundShadow->isVisible();
    if (isShadowVisible) {
        vector.setAdd(headPosition, mPosition);
        y = vector.y;
        z = vector.z;
        vector2.x = vector.x;
        vector2.y = y;
        vector2.z = z;
        vector2.setMul(vector2, 0.5f);
        mGroundShadow->setPosition(&vector2);
    }
    if (mIsOnGround && mClashTimer == 0) {
        if (mGroundMaterial == 9) {
            f32 iceRate = mWalkVelocity.x == 0.0f && mWalkVelocity.y == 0.0f && mWalkVelocity.z == 0.0f ? 0.02f : 0.05f;
            vector2.x = 0.0f;
            vector2.y = 0.0f;
            vector2.z = 0.0f;
            chaseRate(&mVelocity, vector2, mIceFrictionRate * iceRate, 0.0009999999f, 3.40282347e38f);
        } else {
            f32 friction = mFrictionRate * 0.5f;
            mFriction = friction;
            if (mWalkVelocity.x == 0.0f && mWalkVelocity.y == 0.0f && mWalkVelocity.z == 0.0f) {
                f32 relativeX = mVelocity.x - mCarryMove.x;
                f32 relativeZ = mVelocity.z - mCarryMove.z;
                if (!(__builtin_sqrtf(relativeX * relativeX + relativeZ * relativeZ) >= friction * 0.0125f)) {
                    mVelocity.x = 0.0f;
                    mVelocity.y = 0.0f;
                    mVelocity.z = 0.0f;
                    goto L172;
                }
            }
            chaseRate(&mVelocity, mCarryMove, friction, 0.0009999999f, 3.40282347e38f);
        }
    }
L172:;
    chaseRate(&mVelocity, mCarryMove, 0.015625f, 0.0009999999f, 3.40282347e38f);
    s16 life2 = mLife;
    if (life2 > 0) {
        if (sEventMgr->mCurrent) {
            setLife(life);
            goto L183;
        }
        if (life < 0) goto L183;
    }
    if (life2 >= 0 && life >= life2) life -= life2;
    if (life < 0) life = 0;
    sShadowLinkMgr->addShadowLinkDamage((u16)life);
L183:;
    if (mBodyShape) {
        f32 x133 = mPosition.y + 0.5f;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 x134 = headPosition.x;
        if (playerPosition->y + 0.6f <= x133) x133 = mPosition.y;
        CollisionShape* bodyShape = mBodyShape;
        bodyShape->mPosition.x = x134;
        bodyShape->mPosition.y = x133;
        bodyShape->mPosition.z = headPosition.z;
    }
    sSoundMgr->setShadowLinkGroundMaterial(mGroundMaterial);
    mStopsMove = false;
    mIceFrictionRate = 1.0f;
    if (mIsOnGround && mPrevPosition.y > mPosition.y + 0.05f) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&vector2.y, effects, "Land");
    }
    HitInfo* hit = mHit;
    if (hit && hit->mKindMask != 0 && hit->mKind == cHitKind_Bomber) mHitFlags |= 0x10000;
}

bool EnemyShadowLink::onAttackContact(ContactInfo* contact)
{
    AnimRequest request;
    s32 result;
    if (mLinkModel.mBlinkTimer != 0) {
        result = 0;
    } else {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor && mWeapons.mCurrentWeapon == cShadowLinkWeapon_Sword) {
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_ObjAppleRed) {
                s32 actorId2 = actor->getActorId();
                if (actorId2 != cActorId_ObjAppleGreen || !mWeapons.mSword.startEatingAppleGreen()) goto L61;
            } else if (!mWeapons.mSword.startEatingAppleRed()) {
                goto L61;
            }
            if (mLinkModel.isAnim(0xA) || mLinkModel.isAnim(0xB) || mLinkModel.isAnim(0xC)) {
                s32 animIndex = mLinkModel.getAnimIndex(0x87);
                if (!mLinkModel.isAnim(animIndex)) {
                    request.mTrackNum = 0;
                    request.mTrackNumMax = 3;
                    request.mTracks = &request.mTrackBuffer[0];
                    request.mBlendFrames = 0xA;
                    request.mKeepsPrevMoving = false;
                    request.mTrackNum = 1;
                    request.mTrackBuffer[0].mAnim = animIndex;
                    request.mTrackBuffer[0].mStartFrame = 0.0f;
                    request.mTrackBuffer[0].mSpeed = 1.0f;
                    request.mTrackBuffer[0].mEndFrame = -1.0f;
                    request.mTrackBuffer[0].mWeight = 1.0f;
                    request.mTrackBuffer[0].mLoops = -1;
                    mLinkModel.mUpperAnimator->play(&request);
                }
            }
        }
    L61:;
        result = 1;
    }
    return result;
}

bool EnemyShadowLink::filterOwnHit(ContactInfo* contact)
{
    if (!sEventMgr->mCurrent) {
        ShadowLinkStateMgr* stateMgr = mStateMgr;
        if (stateMgr->mCurrentState != &stateMgr->mShieldState || (!mWeapons.mShield.mHasGuarded && mWeapons.mShield.mGuardTimer == 0)) {
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            if (mClashTimer != 0) {
                ColliderAttr* otherAttr = contact->mOtherAttr;
                if (otherAttr && otherAttr->mHitKind == cHitKind_Sword) return false;
            }
            ShadowLinkState* currentState = mStateMgr->mCurrentState;
            if (!currentState->isState(3)) {
                ShadowLinkState* currentState2 = mStateMgr->mCurrentState;
                if (currentState2->isState(4)) return false;
            } else {
                s32 prevState = (u8)mReaction->mStateMachine.mPrevState;
                if ((u32)prevState >= 0xB && (u32)prevState <= 0x11) return false;
            }
            if (mNoHitTimer == 0 && mLinkModel.mBlinkTimer == 0 && !mIsInvincible) {
                ColliderAttr* otherAttr2 = contact->mOtherAttr;
                if (!otherAttr2 || ((otherAttr2->mLayer != 3 || otherAttr2->mElement == 1) && contact->mOtherId != mId)) {
                    if (actor && otherAttr2 && otherAttr2->mLayer == 2) {
                        s32 actorId = actor->getActorId();
                        if (actorId != cActorId_EnemyDeviland) {
                            s32 actorId2 = actor->getActorId();
                            if (actorId2 != cActorId_MojLavaUp) return false;
                        }
                    }
                    return filterHit(contact);
                }
            }
        }
    }
    return false;
}

f32 EnemyShadowLink::circlePlayer(f32 rate)
{
    sead::Matrix34f inverse;
    sead::Vector3f playerLocal;
    sead::Vector3f step;
    f32 x;
    f32 z;
    invertMatrix(&inverse, &mLinkModel.mModel->mMatrix);
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x5 = playerPosition->x;
    f32 y = playerPosition->y;
    playerLocal.z = playerPosition->z;
    playerLocal.x = x5;
    playerLocal.y = y;
    transformPoint(&playerLocal, &inverse, &playerLocal);
    makeVector(&step, (s32)(playerLocal.x >= 0.0f ? (void*)0x4E38E38E : (void*)(s32)0xB1C71C72) + mAngle, 0.07f);
    step.y = 0.0f;
    mMoveInput.setAdd(mMoveInput, step);
    f32 x18 = mMoveInput.x;
    f32 y2 = mMoveInput.y;
    z = mMoveInput.z;
    if (__builtin_sqrtf(x18 * x18 + y2 * y2 + z * z) > 1.0f) mMoveInput.normalize();
    f32 animSpeed = playStrafeAnim() * rate;
    Animator* lowerAnimator = mLinkModel.mLowerAnimator;
    if (mStopsMove) animSpeed = 1.0f;
    lowerAnimator->mTracks->mSpeed = animSpeed;
    return rate * 0.0452f;
}

bool EnemyShadowLink::onOwnHit(ContactInfo* contact)
{
    enableCodes5And6();
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (!otherAttr || otherAttr->mHitKind != cHitKind_Boomerang) {
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_MojLavaUp) {
                startReaction(cRT_LaunchLava);
                if (!mIsInvincible) reduceLife(2);
                playSE(sead::SafeString("SE_EN_DAMAGE_LAVA"), NULL);
                return true;
            }
        }
        bool isDone = onHit(contact);
        mIsHit = isDone;
        return isDone;
    }
    ShadowLinkState* currentState = mStateMgr->mCurrentState;
    if (!currentState->isState(8)) {
        mBoomerangId = contact->mOtherId;
        ShadowLinkState* currentState2 = mStateMgr->mCurrentState;
        currentState2->changeState(8, 1);
    }
    return true;
}

static inline void clear(sead::Vector3f* vector)
{
    vector->x = 0.0f;
    vector->y = 0.0f;
    vector->z = 0.0f;
}

static void clearIds(ActorIdRingBuffer* ids)
{
    ids->mIds = NULL;
    ids->mCapacity = 0;
    ids->mFirst = 0;
    ids->mNum = 0;
}

static void allocIds(ActorIdRingBuffer* ids, s32 capacity)
{
    s32* buffer = new ((sead::Heap*)NULL, 4) s32[capacity];
    if (buffer == NULL) return;
    for (s32 i = 0; i < capacity; i++) constructActorHandle(&buffer[i]);
    ids->mIds = buffer;
    ids->mCapacity = capacity;
    ids->mFirst = 0;
    ids->mNum = 0;
}

EnemyShadowLink::EnemyShadowLink(ActorParam* param)
    : EnemyBase(param, &sEnemyShadowLinkParam),
      mEntry(sShadowLinkMgr->mOpponent),
      mLinkModel(this),
      mMove(cShadowLinkMove_Toward),
      mStance(cShadowLinkStance_Normal),
      mHitFlags(0),
      mPlayerDistance(0.0f),
      mDangerDistance(0.0f),
      mCircleStep(0.0f),
      mCircleAngle(0),
      mMoveAngle(0),
      mTargetAngle(0),
      mSandRodAngle(0),
      mShadowContactDelegate(this, &EnemyShadowLink::onMoveContact),
      mSweepContactDelegate(this, &EnemyShadowLink::onSweepContact),
      mFriction(0.0f),
      mFrictionRate(0.0f),
      mIceFrictionRate(1.0f),
      mNearestAppleRedDistance(10000.0f),
      mNearestAppleGreenDistance(10000.0f),
      mClashTimer(0),
      mMoveTimer(0),
      mNoHitTimer(0),
      mStanceTimer(0),
      unkAF8(0),
      unkAFA(0),
      unkAFC(0),
      mRespawnTimer(0),
      mFrame(0),
      unkB02(0),
      mSandPillarTimer(0),
      mAvoidFrames(0),
      mCheckedAppleRedNum(0),
      mCheckedAppleGreenNum(0),
      mBoomerangId(0),
      mBombId(0),
      mWallActorId(0),
      mFairyId(0),
      mAppleGreenId(0),
      mAppleRedId(0),
      mNearestAppleGreenId(0),
      mNearestAppleRedId(0),
      mHeartId(0),
      mAttackerParentId(0),
      mIsOnGround(true),
      mIsOnCrackedIce(false),
      mWasOnCrackedIce(false),
      mIsIceAhead(false),
      mTouchesCode6(false),
      mIsPushingWall(false),
      mTouchesSandPillar(false),
      mIsSandPillarAhead(false),
      mIsOnSandPillar(false),
      mAvoidsSandPillar(false),
      mIsHit(false),
      mStopsMove(false),
      mIsInDanger(false),
      mAvoidsPlayer(false),
      mIsInvincible(false),
      mHasGravity(true),
      mIsResultWanted(false),
      mIsHookShotDone(false),
      mIsBeeNear(false),
      mWantsOtherWeapon(false),
      mAI(this),
      mWeapons(this),
      mGroundShadow(NULL),
      mOwnHitDelegate(NULL, NULL),
      mAttackDelegate(NULL, NULL),
      mOwnHitFilterDelegate(NULL, NULL)
{
    unk934[0] = 0;
    unk937[0] = 0;
    field<s32>(this, 0xA28) = 0;
    clear(&mSafePosition);
    clear(&mFaceDirection);
    clear(&mMoveDirection);
    clear(&mCarryMove);
    clear(&mTargetPosition);
    clear(&mWalkVelocity);
    clear(&mPlayerForward);
    clear(&mFromPlayer);
    clear(&mToPlayer);
    clear(&mPushedWallNormal);
    clear(&mSandPillarNormal);
    clear(&mCrackedIcePosition);
    clear(&mIceAheadPosition);
    clear(&mPlayerFront);
    clear(&mSandRodPosition);
    clear(&mGoalPosition);
    clear(&mMoveInput);
    clearIds(&mAppleRedIds);
    clearIds(&mAppleGreenIds);

    mFlags |= 8;
    setLife(mEntry->mLife);
    mWeapons.mItemX = mEntry->mItemX;
    mWeapons.mItemY = mEntry->mItemY;
    mWeapons.setLevelX(mEntry->mItemLevelX);
    mWeapons.setLevelY(mEntry->mItemLevelY);
    if (mEntry->mHasGanbariPowerUp) mMagic.setExtended(true);
    sShadowLinkMgr->startFight(mId);
    for (s32 i = 0; i < 32; i++) mHitCounts[i] = 0;

    mModel = mLinkModel.mModel;
    mAnim = mLinkModel.mUpperAnimator;
    mEnemyFlags |= 0x80000700;
    mGroundShadow = ActorProfile::get(cActorId_PlayerObject)->mShapeTable.createShadow(this, 0);
    if (mGroundShadow->isVisible()) mGroundShadow->setPosition(&mPosition);
    mContactDelegate = (ContactDelegate*)&mShadowContactDelegate;
    mBodyMask |= 4;
    mEnemyFlags |= 0x8000;
    setMoveKind(5);
    mEnemyFlags &= ~0x80100;
    updateModel(NULL, false);
    mWeapons.loadModels();

    mStateHeap.create(false);
    sead::Heap* const none = (sead::Heap*)1;
    sead::Heap* previousHeap = mStateHeap.mHeap != NULL ? sHeapMgr->setCurrentHeap(mStateHeap.mHeap) : none;
    mStateMgr = new ShadowLinkStateMgr(this);
    mStateMgr->init();
    if (previousHeap != none) sHeapMgr->setCurrentHeap(previousHeap);

    chooseCircle();
    mAttackDelegate = EnemyShadowLinkDelegate(this, &EnemyShadowLink::onAttackContact);
    mOwnHitDelegate = EnemyShadowLinkDelegate(this, &EnemyShadowLink::onOwnHit);
    mOwnHitFilterDelegate = EnemyShadowLinkDelegate(this, &EnemyShadowLink::filterOwnHit);
    setAttackDelegate((ContactDelegate*)&mAttackDelegate);
    mHitCallback = (EnemyBaseDelegate*)&mOwnHitDelegate;
    mHitFilter = (EnemyBaseDelegate*)&mOwnHitFilterDelegate;
    disablePush();
    updateModel(NULL, false);
    sSoundMgr->mShadowLink = this;
    mSmoothPosition = mPosition;
    allocIds(&mAppleRedIds, 20);
    allocIds(&mAppleGreenIds, 20);
    mEventPlayer.unk3A = 0;
}

EnemyShadowLink::~EnemyShadowLink()
{
    sShadowLinkMgr->onShadowLinkDead();
    sSoundMgr->mShadowLink = NULL;
}

void PlayerMagic::useHammer()
{
    f32 amount = mAmount;
    mRecoverDelay = 0x3C;
    mAmount = amount - 150.0f;
}

void PlayerMagic::useBow()
{
    f32 amount = mAmount;
    mRecoverDelay = 0x3C;
    mAmount = amount - 150.0f;
}

void PlayerMagic::useTornadeRod()
{
    f32 amount = mAmount;
    mRecoverDelay = 0x3C;
    mAmount = amount - 300.0f;
}

void PlayerMagic::useFireRod()
{
    f32 amount = mAmount;
    mRecoverDelay = 0x3C;
    mAmount = amount - 150.0f;
}

void PlayerMagic::useKandelaar()
{
    f32 amount = mAmount;
    mRecoverDelay = 0x3C;
    mAmount = amount - 150.0f;
}

void PlayerMagic::useIceRod()
{
    f32 amount = mAmount;
    mRecoverDelay = 0x3C;
    mAmount = amount - 150.0f;
}

void PlayerMagic::useSandRod()
{
    f32 amount = mAmount;
    mRecoverDelay = 0x3C;
    mAmount = amount - 75.0f;
}

void PlayerMagic::useHookShot()
{
    f32 amount = mAmount;
    mRecoverDelay = 0x3C;
    mAmount = amount - 75.0f;
}

void PlayerMagic::useBoomerang()
{
    f32 amount = mAmount;
    mRecoverDelay = 0x3C;
    mAmount = amount - 75.0f;
}

void ShadowLinkModel::playFootstep()
{
    EnemyShadowLink* owner = mOwner;
    f32 x = owner->mVelocity.x;
    f32 z = owner->mVelocity.z;
    if (__builtin_sqrtf(x * x + z * z) <= 0.0f) return;
    switch (mLowerAnimator->mTracks->mAnim) {
    case 5: case 7: case 8: case 9:
        if (owner->mIsOnGround) {
            if (isLowerFramePassed(16.0f) || isLowerFramePassed(46.0f)) goto L60;
            return;
        }
        break;
    case 10: case 11: case 12:
        if (owner->mIsOnGround) {
            if (isLowerFramePassed(38.0f) || isLowerFramePassed(8.0f)) goto L60;
            return;
        }
        break;
    case 13:
        if (owner->mIsOnGround) {
            if (isLowerFramePassed(15.0f) || isLowerFramePassed(33.0f)) goto L60;
            return;
        }
        break;
    case 14:
        if (owner->mIsOnGround && (isLowerFramePassed(23.0f) || isLowerFramePassed(1.0f))) goto L60;
        break;
    case 0: case 1: case 2: case 3: case 4: case 6: default:
        break;
    }
    return;
L60:;
    sSoundMgr->playShadowLinkFootstep(mUpperAnimator->mTracks->mSpeed);
}

void ShadowLinkModel::updateAnim()
{
    s32 effect[3];
    if (mOwner->isFrozen()) return;
    EnemyShadowLink* owner = mOwner;
    if (owner->mIsOnGround) {
        xlink::EventELink* event = mRunEffect.mEvent;
        if (event && event->mId == mRunEffect.mId) {
            s32 flags = event->mFlags;
            if ((flags & 4) != 0 || (flags & 64) != 0) goto L35;
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) goto L35;
        }
        if (!owner->mEventPlayer.mEffects) {
            mRunEffect.mEvent = NULL;
            mRunEffect.mId = 0;
        } else {
            if (event && event->mId == mRunEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), owner->mEventPlayer.mEffects, "Run");
            mRunEffect = (*(xlink::HandleELink*)effect);
        }
    }
L35:;
    mPrevFrame = mLowerAnimator->mTracks->mFrame;
    mUpperAnimator->update();
    mUpperAnimator->apply(mModel, 0);
    mLowerAnimator->update();
    mLowerAnimator->apply(mModel, 0);
    f32 tiltBackRate = mModel->mTiltBackRate;
    f32 newTiltBackRate = tiltBackRate + (mTiltScale * mBaseTiltScale - tiltBackRate) * 0.1f;
    mModel->mTiltBackRate = newTiltBackRate;
    mSilhouetteModel->mTiltBackRate = newTiltBackRate;
    mTiltScale = 1.0f;
    playFootstep();
}

void ShadowLinkModel::setSilhouetteVisible(bool isVisible)
{
    mIsSilhouetteVisible = isVisible;
    mSilhouetteModel->setVisible(isVisible);
}

void ShadowLinkModel::update()
{
    ActorModel* silhouetteModel;
    s32 isVisible;
    if (!mIsVisible) {
        mModel->setVisible(false);
        mSilhouetteModel->setVisible(false);
    } else {
        u16 flashTimer = mFlashTimer;
        if (flashTimer != 0) mFlashTimer = flashTimer - 1;
        u16 blinkTimer = mBlinkTimer;
        if (blinkTimer == 0) {
            mModel->setVisible(true);
            mSilhouetteModel->setVisible(mIsSilhouetteVisible ? 1 : 0);
            EnemyShadowLink* owner = mOwner;
            owner->mEnemyFlags |= 128;
        } else {
            EnemyShadowLink* owner2 = mOwner;
            mBlinkTimer = blinkTimer - 1;
            owner2->mEnemyFlags &= ~128;
            u16 blinkTimer2 = mBlinkTimer;
            s32 v9 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)blinkTimer2)) >> 32) >> 3;
            ActorModel* model = mModel;
            if ((u32)(blinkTimer2 + (v9 - (v9 << 4))) >= 7) {
                model->setVisible(true);
                silhouetteModel = mSilhouetteModel;
                isVisible = mIsSilhouetteVisible ? 1 : 0;
            } else {
                model->setVisible(false);
                silhouetteModel = mSilhouetteModel;
                isVisible = 0;
            }
            silhouetteModel->setVisible(isVisible);
        }
    }
    updateAnim();
    updateColors();
}

void ShadowLinkModel::updateLookAt()
{
    s32 b10;
    s32* p = (s32*)mOwner->isFrozen();
    if (!p) {
        EnemyShadowLink* owner = mOwner;
        s32 angleTo = getAngleTo(&owner->mPosition, sPlayerMgr->mPlayerPosition, owner->mAngle);
        EnemyShadowLink* owner2 = mOwner;
        b10 = angleTo - owner2->mAngle;
        if (!mCanLookAt) b10 = 0;
        if (owner2->mStance == cShadowLinkStance_Brace) b10 = 0;
        p = (s32*)absAngle(&b10);
        if ((u32)(s32)p < (u32)0x2AAAAAAA) {
            p = &mJointCallback.mLookAngle;
            approach(p, b10, 0.15f);
        }
    }
}

void ShadowLinkModel::startBlink(u16 frames, s32 hasFlash)
{
    mBlinkTimer = frames;
    mFlashAngle = 0x40000000;
    if (hasFlash != 0) mFlashTimer = 0xA;
}

ShadowLinkModel::ShadowLinkModel(EnemyShadowLink* owner)
{
    s32 modelCreateArg[15];
    sead::Heap* heap5;
    sead::Heap* heap9;
    sead::Heap* heap13;
    ModelResource** p2;
    ModelResource* p22;
    sead::Heap* heap2;
    mUpperAnimatorHeap.mHeap = NULL;
    mLowerAnimatorHeap.mHeap = NULL;
    mSilhouetteHeap.mHeap = NULL;
    mModelHeap.mHeap = NULL;
    mOwner = owner;
    mModel = NULL;
    mSilhouetteModel = NULL;
    mUpperAnimator = NULL;
    mLowerAnimator = NULL;
    mClothesAnimator = new Animator(1, "\221\314\202\314\203\175\203\145\203\212\203\101\203\213\203\101\203\152\203\201" /* 体のマテリアルアニメ */, 1);
    mRootJoint = -1;
    mCenterJoint = -1;
    mHeadJoint = -1;
    mLeftHandJoint = -1;
    mRightHandJoint = -1;
    mTiltScale = 1.0f;
    mBaseTiltScale = 1.0f;
    mPrevFrame = 0.0f;
    mBlinkTimer = 0;
    mFlashTimer = 0;
    mFlashAngle = 0;
    mInvincibleFlashAngle = 0;
    mCanLookAt = true;
    mIsSilhouetteVisible = false;
    mIsVisible = true;
    mJointCallback.mLookAngle = 0;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mOwner = this;
    mRunEffect.mEvent = NULL;
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 0;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ModelResource* modelResources2 = mOwner->mProfile->mModelResources[1];
    mModelHeap.create(false);
    sead::Heap* heap = mModelHeap.mHeap;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    EnemyShadowLink* owner2 = mOwner;
    if (!owner2->mEntry->mIsPractice || !modelResources2) {
        ModelResource* modelResources3 = owner2->mProfile->mModelResources[0];
        if (modelResources3->mModels.mPtrNum == 0) goto L165;
        p2 = modelResources3->mModels.ptrs();
    } else {
        if (modelResources2->mModels.mPtrNum == 0) goto L165;
        p2 = modelResources2->mModels.ptrs();
    }
    p22 = *p2;
    goto L63;
L165:;
    p22 = NULL;
L63:;
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)p22;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    mModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    if ((u32)(s32)heap2 != (u32)1) sHeapMgr->setCurrentHeap(heap2);
    mRootJoint = mModel->findJoint(sShadowLinkModelRootJointName);
    mCenterJoint = mModel->findJoint(sShadowLinkModelCenterJointName);
    mHeadJoint = mModel->findJoint(sShadowLinkModelHeadJointName);
    mLeftHandJoint = mModel->findJoint(sShadowLinkModelLeftHandJointName);
    mRightHandJoint = mModel->findJoint(sShadowLinkModelRightHandJointName);
    mLeftShoulderJoint = mModel->findJoint(sShadowLinkModelLeftShoulderJointName);
    mSilhouetteHeap.create(false);
    sead::Heap* heap4 = mSilhouetteHeap.mHeap;
    if (!heap4) {
        heap5 = (sead::Heap*)1;
    } else {
        heap5 = sHeapMgr->setCurrentHeap(heap4);
    }
    H3dModel* h3dModel = !mOwner->mEntry->mIsPractice || !modelResources2 ? modelResources->mSilhouetteModels[0] : (u32)modelResources2->mModels.mPtrNum > 1 ? (H3dModel*)modelResources2->mModels.unsafeAt(1) : NULL;
    ((ModelCreateArg*)modelCreateArg)->mPath.mStringTop = (const char*)data_006C57E0;
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)h3dModel;
    ((ModelCreateArg*)modelCreateArg)->mName.mStringTop = (const char*)data_006C57E0;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 1;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = mModel->mSkeletonState;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    mSilhouetteModel = actorModel;
    actorModel->setPriority(0xA0);
    ActorModel* silhouetteModel = mSilhouetteModel;
    silhouetteModel->mFlags |= 0x90000;
    sead::Heap* heap6 = heap5;
    if ((u32)(s32)heap5 != (u32)1) sHeapMgr->setCurrentHeap(heap6);
    ((ActorHeap*)this)->create(false);
    sead::Heap* heap8 = mUpperAnimatorHeap.mHeap;
    if (!heap8) {
        heap9 = (sead::Heap*)1;
    } else {
        heap9 = sHeapMgr->setCurrentHeap(heap8);
    }
    void* p3 = operator new(0xA8);
    void* p4 = p3;
    if (p4) {
        ActorProfile::get(cActorId_EnemyShadowLink);
        new (p4) Animator(0xB0, sEmptyString, 1);
        p3 = p4;
    }
    mUpperAnimator = (Animator*)p3;
    mOwner->mEventPlayer.mModel = mModel;
    mOwner->mEventPlayer.mAnimator = mUpperAnimator;
    mOwner->mEventPlayer.unk34 = 0xB0;
    for (s32 i = 0; i < 0xB0; i++) {
        mUpperAnimator->setResource(i, modelResources->mAnims[(s16)i]);
    }
    mUpperAnimator->createBuffers(-1, -1, NULL);
    mModel->excludeBones(mUpperAnimator, sShadowLinkModelWaistJointName);
    for (s32 j = 0; j < 2; j++) {
        s32 v31 = (u16)mModel->findJoint(sShadowLinkModelRootJointNames[j]);
        s32* p5 = &mUpperAnimator->mExcludedBoneNum;
        s32 p52 = *p5;
        if (p52 < p5[1]) {
            s32 p53 = p5[2];
            *p5 = p52 + 1;
            field<u16>(p53, p52 * 2) = v31;
        }
    }
    sead::Heap* heap10 = heap9;
    if ((u32)(s32)heap9 != (u32)1) sHeapMgr->setCurrentHeap(heap10);
    mLowerAnimatorHeap.create(false);
    sead::Heap* heap12 = mLowerAnimatorHeap.mHeap;
    if (!heap12) {
        heap13 = (sead::Heap*)1;
    } else {
        heap13 = sHeapMgr->setCurrentHeap(heap12);
    }
    void* p6 = operator new(0xA8);
    void* p7 = p6;
    if (p7) {
        ActorProfile::get(cActorId_EnemyShadowLink);
        new (p7) Animator(0xB0, sEmptyString, 1);
        p6 = p7;
    }
    mLowerAnimator = (Animator*)p6;
    for (s32 k = 0; k < 0xB0; k++) {
        mLowerAnimator->setResource(k, modelResources->mAnims[(s16)k]);
    }
    mLowerAnimator->createBuffers(-1, -1, NULL);
    mModel->excludeBones(mLowerAnimator, sShadowLinkModelStomachJointName);
    sead::Heap* heap14 = heap13;
    if ((u32)(s32)heap13 != (u32)1) sHeapMgr->setCurrentHeap(heap14);
    mIsSilhouetteVisible = true;
    mSilhouetteModel->setVisible(true);
    if (!mOwner->mEntry->mIsPractice) {
        ModelResource* playerAnimResource = getPlayerAnimResource();
        mClothesAnimator->loadResource(0, "Link_Change", playerAnimResource);
        mClothesAnimator->createBuffers(-1, -1, NULL);
        mClothesAnimator->bind(0, mModel);
        AnimRequest animRequest(0, 0xA, false);
        mClothesAnimator->play(&animRequest);
        mClothesAnimator->mTracks->mSpeed = 0.0f;
        AnimTrack* tracks = mClothesAnimator->mTracks;
        f32 x97 = (f32)mOwner->mEntry->mClothesLevel;
        if (tracks->mFrame != x97) {
            tracks->mFrame = x97;
            tracks->mIsFrameSet = true;
        }
        mClothesAnimator->update();
    }
    const char* p8 = sShadowLinkModelHeadJointName.cstr();
    s32 v56 = mModel->findJoint(p8);
    mJointCallback.mHeadJoint = v56;
    H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[v56];
    h3dBoneTransform->mFlags |= 16;
    H3dBoneTransform* h3dBoneTransform2 = &mModel->mSkeletonState->mTransforms[mLeftShoulderJoint];
    h3dBoneTransform2->mFlags |= 16;
    H3dBoneTransform* h3dBoneTransform3 = &mModel->mSkeletonState->mTransforms[mLeftHandJoint];
    h3dBoneTransform3->mFlags |= 16;
    mModel->mJointCallback = &mJointCallback;
    AnimRequest animRequest2(0, 0xA, false);
    mUpperAnimator->play(&animRequest2);
    AnimRequest animRequest3(0, 0xA, false);
    mLowerAnimator->play(&animRequest3);
    s32 num = mModel->mMaterialStates->mNum;
    for (s32 m = 0; m < num; m++) {
        s32 v62 = m * 0x11;
        s32 v63 = v62 * 5;
        H3dMaterialState* states = mModel->mMaterialStates->mStates;
        s32 v64 = (s32)((u8*)states + v63 * 4);
        if ((s32)((u8*)states + v63 * 4) != 0) {
            u16 v65 = field<u16>(v64, 0x0);
            field<u16>(v64, 0x0) = 1 == 0 ? v65 & ~0x400 : v65 | 0x400;
        }
    }
    updateAnim();
    updateColors();
}

bool ShadowLinkAI::considerGuard()
{
    sead::Vector3f fromPlayer;
    sead::Vector3f playerForward;
    f32 x;
    if (sPlayerMgr->isPlayerState(0x44) || sPlayerMgr->isPlayerState(0x45)) {
        u32 v = getRandom()->getU32(0x65);
        if (v <= (u32)toUInt(mChanceRate * 50.0f)) {
            fromPlayer.setSub(mOwner->mPosition, *sPlayerMgr->mPlayerPosition);
            f32 x5 = fromPlayer.x;
            f32 y = fromPlayer.y;
            f32 z = fromPlayer.z;
            makeVector(&playerForward, *sPlayerMgr->mPlayerAngle, 1.0f);
            playerForward.y = 0.0f;
            if (x5 * playerForward.x + y * 0.0f + z * playerForward.z > 0.8f) {
                mOwner->changeWeapon(cShadowLinkWeapon_Shield, 1);
                return true;
            }
        }
    }
    if (!isPlayerAimingAtOwner() || getRandom()->getU32(0x65) > 0x1E) return false;
    mNextWeapon = cShadowLinkWeapon_Shield;
    mIsMoveWanted = false;
    return true;
}

bool ShadowLinkAI::canCatchInsects()
{
    EnemyShadowLink* owner = mOwner;
    ShadowLinkItem itemX = owner->mWeapons.mItemX;
    if ((itemX == cShadowLinkItem_InsectNet || owner->mWeapons.mItemY == cShadowLinkItem_InsectNet) && (itemX == cShadowLinkItem_EmptyBottle || owner->mWeapons.mItemY == cShadowLinkItem_EmptyBottle)) return true;
    return false;
}

void ShadowLinkAI::reactToProjectile(sead::Vector3f* position, ContactInfo* contact)
{
    sead::Vector3f toProjectile;
    f32 x;
    if (mGuardTimer == 0) {
        mGuardTimer = 0xA;
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr && otherAttr->mHitKind == cHitKind_SwordBeam) {
            ShadowLinkState* currentState = mOwner->mStateMgr->mCurrentState;
            currentState->onDanger();
        }
        if (!mOwner->mStateMgr->mCurrentState->mCanChangeWeapon) {
            if ((s32)getRandom()->getU32(0x65) <= 0xA) {
                ShadowLinkState* currentState2 = mOwner->mStateMgr->mCurrentState;
                currentState2->onDanger();
            }
        } else {
            toProjectile = *position;
            toProjectile.setSub(toProjectile, mOwner->mPosition);
            f32 x13 = toProjectile.x;
            f32 z = toProjectile.z;
            f32 distance = __builtin_sqrtf(x13 * x13 + z * z);
            if (distance < 4.0f) {
                if (distance < 3.0f) {
                    if (distance < 2.0f) {
                        if (distance < 1.0f) {
                            u32 v5 = getRandom()->getU32(0x65);
                            if (v5 > (u32)toUInt(mChanceRate * 50.0f)) return;
                        } else {
                            u32 v6 = getRandom()->getU32(0x65);
                            if (v6 > (u32)toUInt(mChanceRate * 50.0f)) return;
                        }
                    } else {
                        u32 v7 = getRandom()->getU32(0x65);
                        if (v7 > (u32)toUInt(mChanceRate * 50.0f)) return;
                    }
                } else {
                    u32 v8 = getRandom()->getU32(0x65);
                    if (v8 > (u32)toUInt(mChanceRate * 60.0f)) return;
                }
            } else {
                u32 v9 = getRandom()->getU32(0x65);
                if (v9 > (u32)toUInt(mChanceRate * 70.0f)) return;
            }
            mOwner->changeWeapon(cShadowLinkWeapon_Shield, 1);
        }
    }
}

void ShadowLinkAI::think()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    bool v;
    u32 v17;
    f32 x;
    f32 y;
    f32 z;
    ShadowLinkWeapons* shadowLinkWeapons;
    ShadowLinkWeapons* shadowLinkWeapons5;
    u32 v16;
    bool v19;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    s32 playerDistance = bits(mOwner->mPlayerDistance);
    if (playerDistance >= 0x40600000) {
        if (0x40C00000 > playerDistance) {
            sPlayerMgr2->getButtonItem(2);
            sPlayerMgr->getButtonItem(1);
            v = chooseHealItem();
            if (v) return;
            v = choosePotionYellow();
            if (v) return;
            if ((s32)getRandom()->getU32(0x65) > 0x50) {
                v = chooseSupportItem();
                if (v) return;
            }
            if ((s32)getRandom()->getU32(0x65) > 0x5A) {
                v = chooseToolItem();
                if (v) return;
            }
            if (sPlayerMgr->isPlayerState(0x31)) {
                mWantedMove = 1;
                mIsMoveWanted = true;
                vector4.setSub(mOwner->mPosition, *sPlayerMgr->mPlayerPosition);
                f32 x46 = vector4.x;
                f32 y2 = vector4.y;
                f32 z2 = vector4.z;
                makeVector(&vector, *sPlayerMgr->mPlayerAngle, 1.0f);
                vector.y = 0.0f;
                if (!(x46 * vector.x + y2 * 0.0f + z2 * vector.z > 0.7f)) {
                    v = chooseFarItem();
                    if (v) return;
                }
            }
            if (canPlayerShootSwordBeam()) {
                u32 v30 = getRandom()->getU32(0x65);
                if (v30 <= (u32)toUInt(mChanceRate * 60.0f)) {
                    v = mOwner->canShootSwordBeam();
                    if (v) goto L11A;
                    v = getRandom()->getU32(0x65);
                    if (v < 0x1E) goto L11A;
                    v = chooseFarItem();
                    if (v) return;
                    goto L11A;
                }
            }
            v = considerGuard();
            if (v) return;
            if (isAimingPlayerInFront()) {
                u32 v33 = getRandom()->getU32(0x65);
                if (v33 <= (u32)toUInt(mChanceRate * 50.0f)) {
                    v = getRandom()->getU32(0x65);
                    if (v < 0x32) goto L11A;
                    v = chooseFarItem();
                    if (v) return;
                }
            }
            if (sPlayerMgr->isPlayerState(0x37) || sPlayerMgr->isPlayerState(0x38)) {
                u32 v35 = getRandom()->getU32(0x65);
                if (v35 <= (u32)toUInt(mChanceRate * 60.0f)) {
                    mWantedMove = 1;
                    v = chooseFarItem();
                    if (v) return;
                }
            }
            ShadowLinkWeapons* shadowLinkWeapons3 = &mOwner->mWeapons;
            if ((shadowLinkWeapons3->isSandRod(shadowLinkWeapons3->mItemX) || shadowLinkWeapons3->isSandRod(shadowLinkWeapons3->mItemY)) && getRandom()->getU32(0x65) <= 0x1E) goto L257;
            u32 v37 = getRandom()->getU32(0x65);
            if (v37 <= (u32)toUInt(mChanceRate * 20.0f)) {
                ShadowLinkWeapons* shadowLinkWeapons4 = &mOwner->mWeapons;
                v = shadowLinkWeapons4->isBomb(shadowLinkWeapons4->mItemX);
                if (v) goto L6B;
                v = shadowLinkWeapons4->isBomb(shadowLinkWeapons4->mItemY);
                if (v) goto L6B;
            }
            if (mOwner->mEntry->mHasBoots) {
                v17 = getRandom()->getU32(0x65);
                if (v17 <= (u32)toUInt(mChanceRate * 20.0f)) goto L184;
            }
            chooseMidWeapon();
            return;
        }
        sPlayerMgr2->getButtonItem(2);
        sPlayerMgr->getButtonItem(1);
        v = chooseHealItem();
        if (v) return;
        v = choosePotionYellow();
        if (v) return;
        if ((s32)getRandom()->getU32(0x65) > 0x50) {
            v = chooseSupportItem();
            if (v) return;
        }
        if ((s32)getRandom()->getU32(0x65) > 0x5A) {
            v = chooseToolItem();
            if (v) return;
        }
        if (sPlayerMgr->isPlayerState(0x31)) {
            mWantedMove = 1;
            mIsMoveWanted = true;
            vector3.setSub(mOwner->mPosition, *sPlayerMgr->mPlayerPosition);
            f32 x7 = vector3.x;
            y = vector3.y;
            z = vector3.z;
            makeVector(&vector2, *sPlayerMgr->mPlayerAngle, 1.0f);
            vector2.y = 0.0f;
            if (!(x7 * vector2.x + y * 0.0f + z * vector2.z > 0.7f)) {
                v = chooseFarItem();
                if (v) return;
            }
        }
        if (canPlayerShootSwordBeam()) {
            u32 v9 = getRandom()->getU32(0x65);
            if (v9 <= (u32)toUInt(mChanceRate * 60.0f)) {
                v = mOwner->canShootSwordBeam();
                if (v) goto L11A;
                v = getRandom()->getU32(0x65);
                if (v < 0x1E) goto L11A;
                v = chooseFarItem();
                if (v) return;
                goto L11A;
            }
        }
        v = considerGuard();
        if (v) return;
        if (isAimingPlayerInFront()) {
            u32 v12 = getRandom()->getU32(0x65);
            if (v12 <= (u32)toUInt(mChanceRate * 50.0f)) {
                v = getRandom()->getU32(0x65);
                if (v < 0x32) goto L11A;
                v = chooseFarItem();
                if (v) return;
            }
        }
        if (sPlayerMgr->isPlayerState(0x37) || sPlayerMgr->isPlayerState(0x38)) {
            u32 v14 = getRandom()->getU32(0x65);
            if (v14 <= (u32)toUInt(mChanceRate * 60.0f)) {
                mWantedMove = 1;
                v = chooseFarItem();
                if (v) return;
            }
        }
        shadowLinkWeapons = &mOwner->mWeapons;
        if ((shadowLinkWeapons->isSandRod(shadowLinkWeapons->mItemX) || shadowLinkWeapons->isSandRod(shadowLinkWeapons->mItemY)) && getRandom()->getU32(0x65) <= 0x1E) goto L257;
        v16 = getRandom()->getU32(0x65);
        if (v16 <= (u32)toUInt(mChanceRate * 20.0f)) {
            ShadowLinkWeapons* shadowLinkWeapons2 = &mOwner->mWeapons;
            v = shadowLinkWeapons2->isBomb(shadowLinkWeapons2->mItemX);
            if (v) goto L6B;
            v = shadowLinkWeapons2->isBomb(shadowLinkWeapons2->mItemY);
            if (v) goto L6B;
        }
        if (mOwner->mEntry->mHasBoots) {
            v17 = getRandom()->getU32(0x65);
            if (v17 <= (u32)toUInt(mChanceRate * 20.0f)) goto L184;
        }
        if (mOwner->canShootSwordBeam()) {
            v19 = getRandom()->getU32(0x65);
            if (v19 > (u32)toUInt(mChanceRate * 70.0f)) goto L29A;
        }
        v19 = chooseFarItem();
        if (v19) return;
    L29A:;
        mNextWeapon = cShadowLinkWeapon_Sword;
        return;
    L184:;
        mNextWeapon = cShadowLinkWeapon_Boots;
        return;
    L11A:;
        mNextWeapon = cShadowLinkWeapon_Sword;
        mWantedMove = 2;
        mIsMoveWanted = true;
        return;
    }
    sPlayerMgr2->getButtonItem(2);
    sPlayerMgr->getButtonItem(1);
    v = chooseHealItem();
    if (v) return;
    v = choosePotionYellow();
    if (v) return;
    if ((s32)getRandom()->getU32(0x65) > 0x50) {
        v = chooseSupportItem();
        if (v) return;
    }
    if ((s32)getRandom()->getU32(0x65) > 0x5A) {
        v = chooseToolItem();
        if (v) return;
    }
    if (sPlayerMgr->isPlayerState(0x31)) {
        mWantedMove = 2;
        mIsMoveWanted = true;
    }
    v = considerGuard();
    if (v) return;
    shadowLinkWeapons5 = &mOwner->mWeapons;
    if ((!shadowLinkWeapons5->isSandRod(shadowLinkWeapons5->mItemX) && !shadowLinkWeapons5->isSandRod(shadowLinkWeapons5->mItemY)) || getRandom()->getU32(0x65) > 0x1E) {
        if (getRandom()->getU32(0x65) <= 0x14) {
            ShadowLinkWeapons* shadowLinkWeapons6 = &mOwner->mWeapons;
            v = shadowLinkWeapons6->isBomb(shadowLinkWeapons6->mItemX);
            if (v) goto L6B;
            v = shadowLinkWeapons6->isBomb(shadowLinkWeapons6->mItemY);
            if (v) goto L6B;
        }
        chooseCloseItem();
        return;
    }
L257:;
    setNextWeapon(cShadowLinkItem_SandRod);
    return;
L6B:;
    mNextWeapon = cShadowLinkWeapon_Bomb;
}

void ShadowLinkAI::chooseCloseItem()
{
    s32 weapon;
    ShadowLinkWeapons* shadowLinkWeapons = &mOwner->mWeapons;
    if ((!shadowLinkWeapons->isCloseItem(shadowLinkWeapons->mItemX) && !shadowLinkWeapons->isCloseItem(shadowLinkWeapons->mItemY)) || (s32)getRandom()->getU32(0x65) > 0x32) {
        if (getRandom()->getU32(0x65) <= 0xA) {
            weapon = 2;
        } else {
            weapon = 1;
        }
        mNextWeapon = (ShadowLinkWeaponKind)weapon;
        return;
    }
    EnemyShadowLink* owner = mOwner;
    if (!owner->mWeapons.isCloseItem(owner->mWeapons.mItemX)) {
        EnemyShadowLink* owner2 = mOwner;
        if (owner2->mWeapons.isCloseItem(owner2->mWeapons.mItemY) || (s32)getRandom()->getU32(0x65) < 0x32) {
            setNextWeapon(mOwner->mWeapons.mItemY);
            return;
        }
    }
    setNextWeapon(mOwner->mWeapons.mItemX);
}

bool ShadowLinkAI::chooseAreaItem()
{
    bool isChosen;
    EnemyShadowLink* owner5;
    EnemyShadowLink* owner = mOwner;
    if (owner->mPlayerDistance > 5.0f) {
        isChosen = false;
    } else {
        if (!owner->mWeapons.isAreaItem(owner->mWeapons.mItemX)) {
            EnemyShadowLink* owner2 = mOwner;
            isChosen = owner2->mWeapons.isAreaItem(owner2->mWeapons.mItemY);
            if (!isChosen) return isChosen;
        }
        u32 random = getRandom()->getU32(0x65);
        EnemyShadowLink* owner3 = mOwner;
        if (owner3->mWeapons.isAreaItem(owner3->mWeapons.mItemX)) {
            EnemyShadowLink* owner4 = mOwner;
            if (owner4->mWeapons.isAreaItem(owner4->mWeapons.mItemY)) {
                if ((s32)random >= 0x32) goto L45;
                goto L4E;
            }
        }
        owner5 = mOwner;
        if (!owner5->mWeapons.isAreaItem(owner5->mWeapons.mItemX)) goto L4E;
    L45:;
        setNextWeapon(mOwner->mWeapons.mItemX);
        goto L54;
    L4E:;
        setNextWeapon(mOwner->mWeapons.mItemY);
    L54:;
        isChosen = true;
    }
    return isChosen;
}

bool ShadowLinkAI::chooseMidItem()
{
    bool isChosen;
    EnemyShadowLink* owner5;
    EnemyShadowLink* owner = mOwner;
    if (!owner->mWeapons.isMidItem(owner->mWeapons.mItemX)) {
        EnemyShadowLink* owner2 = mOwner;
        isChosen = owner2->mWeapons.isMidItem(owner2->mWeapons.mItemY);
        if (!isChosen) return isChosen;
    }
    u32 random = getRandom()->getU32(0x65);
    EnemyShadowLink* owner3 = mOwner;
    if (owner3->mWeapons.isMidItem(owner3->mWeapons.mItemX)) {
        EnemyShadowLink* owner4 = mOwner;
        if (owner4->mWeapons.isMidItem(owner4->mWeapons.mItemY)) {
            if ((s32)random >= 0x32) goto L40;
            goto L49;
        }
    }
    owner5 = mOwner;
    if (!owner5->mWeapons.isMidItem(owner5->mWeapons.mItemX)) goto L49;
L40:;
    setNextWeapon(mOwner->mWeapons.mItemX);
    goto L4F;
L49:;
    setNextWeapon(mOwner->mWeapons.mItemY);
L4F:;
    isChosen = true;
    return isChosen;
}

void ShadowLinkAI::chooseMidWeapon()
{
    u32 v2;
    if (mOwner->canShootSwordBeam()) {
        v2 = getRandom()->getU32(0x65);
        if (v2 > (u32)toUInt(mChanceRate * 70.0f)) goto L52;
    }
    if ((s32)getRandom()->getU32(0x65) <= 0x32) {
        v2 = chooseMidItem();
        if ((s32)v2 != 0) return;
    }
    if ((s32)getRandom()->getU32(0x65) <= 0x32) {
        v2 = chooseAreaItem();
        if ((s32)v2 != 0) return;
    }
    if ((s32)getRandom()->getU32(0x65) <= 0x1E && mOwner->mPlayerDistance < 4.75f) chooseCloseItem();
    if ((s32)getRandom()->getU32(0x65) <= 0x32) {
        v2 = chooseFarItem();
        if ((s32)v2 != 0) return;
    }
    v2 = getRandom()->getU32(0x65);
    if (v2 <= 0xA) {
        v2 = 2;
        mNextWeapon = (ShadowLinkWeaponKind)v2;
        return;
    }
L52:;
    mNextWeapon = cShadowLinkWeapon_Sword;
}

bool ShadowLinkAI::chooseHealItem()
{
    bool isChosen;
    EnemyShadowLink* owner5;
    EnemyShadowLink* owner = mOwner;
    s32 scaledLifeMax = (s16)owner->mEntry->mLife * (s16)0x56;
    if ((scaledLifeMax >> 8) - (scaledLifeMax >> 0x1F) <= owner->mLife) {
        isChosen = false;
    } else {
        if (!owner->mWeapons.isHealItem(owner->mWeapons.mItemX)) {
            EnemyShadowLink* owner2 = mOwner;
            isChosen = owner2->mWeapons.isHealItem(owner2->mWeapons.mItemY);
            if (!isChosen) return isChosen;
        }
        u32 random = getRandom()->getU32(0x65);
        EnemyShadowLink* owner3 = mOwner;
        if (owner3->mWeapons.isHealItem(owner3->mWeapons.mItemX)) {
            EnemyShadowLink* owner4 = mOwner;
            if (owner4->mWeapons.isHealItem(owner4->mWeapons.mItemY)) {
                if ((s32)random >= 0x32) goto L4B;
                goto L54;
            }
        }
        owner5 = mOwner;
        if (!owner5->mWeapons.isHealItem(owner5->mWeapons.mItemX)) goto L54;
    L4B:;
        setNextWeapon(mOwner->mWeapons.mItemX);
        goto L5A;
    L54:;
        setNextWeapon(mOwner->mWeapons.mItemY);
    L5A:;
        isChosen = true;
    }
    return isChosen;
}

bool ShadowLinkAI::onPlayerContact(ContactInfo* contact)
{
    return false;
}

bool ShadowLinkAI::chooseSupportItem()
{
    bool isChosen;
    EnemyShadowLink* owner5;
    EnemyShadowLink* owner = mOwner;
    if (!owner->mWeapons.isSupportItem(owner->mWeapons.mItemX)) {
        EnemyShadowLink* owner2 = mOwner;
        isChosen = owner2->mWeapons.isSupportItem(owner2->mWeapons.mItemY);
        if (!isChosen) return isChosen;
    }
    u32 random = getRandom()->getU32(0x65);
    EnemyShadowLink* owner3 = mOwner;
    if (owner3->mWeapons.isSupportItem(owner3->mWeapons.mItemX)) {
        EnemyShadowLink* owner4 = mOwner;
        if (owner4->mWeapons.isSupportItem(owner4->mWeapons.mItemY)) {
            if ((s32)random >= 0x32) goto L40;
            goto L49;
        }
    }
    owner5 = mOwner;
    if (!owner5->mWeapons.isSupportItem(owner5->mWeapons.mItemX)) goto L49;
L40:;
    setNextWeapon(mOwner->mWeapons.mItemX);
    goto L4F;
L49:;
    setNextWeapon(mOwner->mWeapons.mItemY);
L4F:;
    isChosen = true;
    return isChosen;
}

bool ShadowLinkAI::chooseFarItem()
{
    sead::Vector3f toPlayer;
    f32 x;
    bool isChosen;
    EnemyShadowLink* owner5;
    toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mOwner->mPosition);
    EnemyShadowLink* owner = mOwner;
    if (!(toPlayer.x * owner->mFaceDirection.x + toPlayer.y * owner->mFaceDirection.y + toPlayer.z * owner->mFaceDirection.z > 0.7f)) {
        isChosen = false;
    } else {
        if (!owner->mWeapons.isFarItem(owner->mWeapons.mItemX)) {
            EnemyShadowLink* owner2 = mOwner;
            isChosen = owner2->mWeapons.isFarItem(owner2->mWeapons.mItemY);
            if (!isChosen) return isChosen;
        }
        u32 random = getRandom()->getU32(0x65);
        EnemyShadowLink* owner3 = mOwner;
        if (owner3->mWeapons.isFarItem(owner3->mWeapons.mItemX)) {
            EnemyShadowLink* owner4 = mOwner;
            if (owner4->mWeapons.isFarItem(owner4->mWeapons.mItemY)) {
                if ((s32)random >= 0x32) goto L5A;
                goto L63;
            }
        }
        owner5 = mOwner;
        if (!owner5->mWeapons.isFarItem(owner5->mWeapons.mItemX)) goto L63;
    L5A:;
        setNextWeapon(mOwner->mWeapons.mItemX);
        goto L69;
    L63:;
        setNextWeapon(mOwner->mWeapons.mItemY);
    L69:;
        isChosen = true;
    }
    return isChosen;
}

bool ShadowLinkAI::chooseToolItem()
{
    bool isChosen;
    EnemyShadowLink* owner5;
    EnemyShadowLink* owner = mOwner;
    if (!owner->mWeapons.isToolItem(owner->mWeapons.mItemX)) {
        EnemyShadowLink* owner2 = mOwner;
        isChosen = owner2->mWeapons.isToolItem(owner2->mWeapons.mItemY);
        if (!isChosen) return isChosen;
    }
    u32 random = getRandom()->getU32(0x65);
    EnemyShadowLink* owner3 = mOwner;
    if (owner3->mWeapons.isToolItem(owner3->mWeapons.mItemX)) {
        EnemyShadowLink* owner4 = mOwner;
        if (owner4->mWeapons.isToolItem(owner4->mWeapons.mItemY)) {
            if ((s32)random >= 0x32) goto L40;
            goto L49;
        }
    }
    owner5 = mOwner;
    if (!owner5->mWeapons.isToolItem(owner5->mWeapons.mItemX)) goto L49;
L40:;
    setNextWeapon(mOwner->mWeapons.mItemX);
    goto L4F;
L49:;
    setNextWeapon(mOwner->mWeapons.mItemY);
L4F:;
    isChosen = true;
    return isChosen;
}

bool ShadowLinkAI::filterKind3(ContactInfo* contact)
{
    return (s32)((u32)(contact->mAttribute & 0x7E0) >> 5) == 3 ? 1 : 0;
}

bool ShadowLinkAI::onMiddleContact(ContactInfo* contact)
{
    return false;
}

bool ShadowLinkAI::filterProjectile(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        if (otherAttr->mHitKind == cHitKind_SwordBeam) {
            if (mOwner->mWeapons.mShield.mModelIndex == 0xD) return false;
            if ((s32)getRandom()->getU32(0x65) <= 0x50) {
                ShadowLinkState* currentState = mOwner->mStateMgr->mCurrentState;
                if (currentState->reactToSwordBeam()) return false;
            }
            if (!contact->mOtherAttr) goto L27;
        }
        HitKind hitKind = contact->mOtherAttr->mHitKind;
        if (hitKind == cHitKind_Fire || hitKind == cHitKind_Ice || hitKind == cHitKind_ShockWave || hitKind == cHitKind_Bomb) return false;
    }
L27:;
    s32 otherFlags = contact->mOtherFlags;
    if ((otherFlags & 0x8000) == 0 && (mOwner->mWeapons.mShield.mModelIndex != 0xD || (otherFlags & 0x20000) == 0)) {
        ColliderAttr* otherAttr2 = contact->mOtherAttr;
        if (!otherAttr2 || otherAttr2->mLayer != 3 || otherAttr2->mElement != 1) {
            reactToProjectile(&contact->mPosition, contact);
            return false;
        }
    }
    return false;
}

void ShadowLinkAI::setNextWeapon(ShadowLinkItem item)
{
    s32 weapon;
    switch (item - 2) {
    case 0:
        mNextWeapon = cShadowLinkWeapon_Boomerang;
        return;
    case 1:
        weapon = 3;
        break;
    case 2:
        weapon = 0xA;
        break;
    case 3:
        weapon = 8;
        break;
    case 4:
        weapon = 6;
        break;
    case 5:
        weapon = 7;
        break;
    case 6:
        weapon = 9;
        break;
    case 7:
        weapon = 0xB;
        break;
    case 8:
        weapon = 0xE;
        break;
    case 9:
        weapon = 0xD;
        break;
    case 10:
        weapon = 0xF;
        break;
    case 11:
        weapon = 16;
        break;
    case 12:
        weapon = 0x11;
        break;
    case 13:
        weapon = 0x14;
        break;
    case 14:
        weapon = 0x13;
        break;
    case 15:
        weapon = 0x12;
        break;
    case 16:
        weapon = 0x15;
        break;
    case 17:
        weapon = 0x16;
        break;
    case 18:
        weapon = 0x17;
        break;
    case 19:
        weapon = 0x19;
        break;
    case 20:
        weapon = 0x18;
        break;
    case 21:
        weapon = 0x1A;
        break;
    case 22:
        weapon = 0x1B;
        break;
    case 23:
        weapon = 0x1C;
        break;
    case 25:
        weapon = 0x1E;
        break;
    case 26:
        weapon = 0x1F;
        break;
    case 24: default:
        weapon = 1;
        break;
    }
    mNextWeapon = (ShadowLinkWeaponKind)weapon;
}

void ShadowLinkAI::update()
{
    sead::Vector3f vector;
    f32 x;
    s32 newThinkTimer;
    s32 weapon;
    f32 y;
    if (mPlayerWeaponTimer == 0) {
        mPlayerWeaponTimer = 0x1F4;
        s32 lastHitKind = -1;
        u8* hitCounts = &mOwner->mHitCounts[0];
        for (s32 i = 0; i < 0x12; i++) {
            u8* hitCount = &hitCounts[safeIndex(i, 32)];
            if (*hitCount != 0) lastHitKind = (s8)i;
        }
        switch (lastHitKind) {
        case 1: case 3:
            weapon = 6;
            break;
        case 2:
            weapon = 7;
            break;
        case 5: case 6:
            weapon = 1;
            break;
        case 7:
            weapon = 3;
            break;
        case 8: case 12:
            weapon = 0xA;
            break;
        case 9:
            weapon = 0xB;
            break;
        case 10:
            weapon = 4;
            break;
        case 11:
            weapon = 9;
            break;
        case 13:
            weapon = 0xE;
            break;
        case 14:
            weapon = 0xD;
            break;
        case 15:
            mPlayerWeapon = cShadowLinkWeapon_Bomb;
            goto L41;
        case 0: case 4: default:
            goto L41;
        }
        mPlayerWeapon = (ShadowLinkWeaponKind)weapon;
    }
L41:;
    u16 v3 = unkA;
    mPlayerWeaponTimer--;
    if (v3 != 0) unkA = v3 - 1;
    u16 guardTimer = mGuardTimer;
    if (guardTimer != 0) mGuardTimer = guardTimer - 1;
    u16 thinkTimer = mThinkTimer;
    if (thinkTimer != 0) {
        newThinkTimer = thinkTimer - 1;
    } else {
        think();
        newThinkTimer = 0x14;
    }
    mThinkTimer = newThinkTimer;
    CollisionShape* playerShape = mPlayerShape;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    playerShape->mPosition.x = playerPosition->x;
    playerShape->mPosition.y = playerPosition->y;
    playerShape->mPosition.z = playerPosition->z;
    mPlayerShape->update();
    EnemyShadowLink* owner = mOwner;
    f32 x9 = owner->mPosition.x;
    y = owner->mPosition.y;
    vector.z = owner->mPosition.z;
    vector.x = x9;
    vector.y = y;
    vector.setSub(vector, *sPlayerMgr->mPlayerPosition);
    vector.setMul(vector, 0.5f);
    vector.setAdd(vector, *sPlayerMgr->mPlayerPosition);
    f32 x21 = vector.y + 0.5f;
    CollisionShape* middleShape = mMiddleShape;
    middleShape->mPosition.x = vector.x;
    middleShape->mPosition.y = x21;
    middleShape->mPosition.z = vector.z;
    mMiddleShape->update();
    mOwner->checkHitInRoom(mPlayerShape, (ContactDelegate*)&mPlayerContactDelegate, 0x1000, (ContactDelegate*)&mFilterDelegate, NULL);
    mOwner->checkHitInRoom(mMiddleShape, (ContactDelegate*)&mMiddleContactDelegate, 0x1000, (ContactDelegate*)&mFilterDelegate, NULL);
}

bool ShadowLinkAI::choosePotionYellow()
{
    if (!mOwner->isInvincible()) {
        EnemyShadowLink* owner = mOwner;
        f32 lostLifeRate = 1.0f - (f32)(owner->mLife / owner->mEntry->mLife);
        if ((s32)getRandom()->getU32(0x65) < toInt(lostLifeRate * 100.0f)) {
            EnemyShadowLink* owner2 = mOwner;
            if (owner2->mWeapons.mItemX == cShadowLinkItem_PotionYellow || owner2->mWeapons.mItemY == cShadowLinkItem_PotionYellow) {
                u32 random = getRandom()->getU32(0x65);
                EnemyShadowLink* owner3 = mOwner;
                ShadowLinkItem itemX = owner3->mWeapons.mItemX;
                if (itemX == cShadowLinkItem_PotionYellow) {
                    ShadowLinkItem itemY = owner3->mWeapons.mItemY;
                    if (itemY == cShadowLinkItem_PotionYellow) {
                        if ((s32)random >= 0x32) goto L49;
                        setNextWeapon(itemY);
                        return true;
                    }
                }
                if (itemX != cShadowLinkItem_PotionYellow) {
                    setNextWeapon(owner3->mWeapons.mItemY);
                    return true;
                }
            L49:;
                setNextWeapon(itemX);
                return true;
            }
        }
    }
    return false;
}

ShadowLinkAI::ShadowLinkAI(EnemyShadowLink* owner)
{
    mOwner = owner;
    mPlayerWeaponTimer = 0;
    unkA = 0;
    mThinkTimer = 0;
    mGuardTimer = 0;
    mPlayerWeapon = cShadowLinkWeapon_None;
    field<u8>(this, 0x11) = 0;
    mIsMoveWanted = false;
    mNextWeapon = cShadowLinkWeapon_Sword;
    mPlayerShape = NULL;
    mPlayerContactDelegate.mOwner = NULL;
    copy<2>((void*)mPlayerContactDelegate.mFunction, (void*)data_006991D4);
    mMiddleShape = NULL;
    mMiddleContactDelegate.mOwner = NULL;
    s32 v2 = (s32&)data_006991D4;
    s32 v = data_006991D8;
    mMiddleContactDelegate.mFunction[0] = v2;
    mMiddleContactDelegate.mFunction[1] = v;
    mFilterDelegate.mOwner = NULL;
    s32 v4 = (s32&)data_006991D4;
    s32 v3 = data_006991D8;
    mFilterDelegate.mFunction[0] = v4;
    mFilterDelegate.mFunction[1] = v3;
    mUnusedFilterDelegate.mOwner = NULL;
    s32 v5 = (s32&)data_006991D4;
    s32 v6 = data_006991D8;
    mUnusedFilterDelegate.mFunction[0] = v5;
    mUnusedFilterDelegate.mFunction[1] = v6;
    CollisionShape* collisionShape = owner->createShape(0);
    mPlayerShape = collisionShape;
    collisionShape->update();
    s32 v10 = data_006991B4;
    s32 v11 = data_006991B8;
    mPlayerContactDelegate.mOwner = this;
    mPlayerContactDelegate.mFunction[0] = v10;
    mPlayerContactDelegate.mFunction[1] = v11;
    mPlayerShape->mAttribute = 7;
    CollisionShape* collisionShape2 = owner->createShape(0);
    mMiddleShape = collisionShape2;
    collisionShape2->update();
    s32 v15 = data_006991BC;
    s32 v16 = data_006991C0;
    mMiddleContactDelegate.mOwner = this;
    mMiddleContactDelegate.mFunction[0] = v15;
    mMiddleContactDelegate.mFunction[1] = v16;
    mMiddleShape->mAttribute = 7;
    s32 v17 = data_006991C4;
    s32 v18 = data_006991C8;
    mFilterDelegate.mOwner = this;
    mFilterDelegate.mFunction[0] = v17;
    mFilterDelegate.mFunction[1] = v18;
    s32 v19 = data_006991CC;
    s32 v20 = data_006991D0;
    mUnusedFilterDelegate.mOwner = this;
    mUnusedFilterDelegate.mFunction[0] = v19;
    mUnusedFilterDelegate.mFunction[1] = v20;
    mChanceRate = 1.0f;
    if (owner->mEntry->mIsPractice) mChanceRate = 1.5f;
}

void ShadowLinkWeapons::loadModels()
{
    mSword.ShadowLinkSword::loadModel();
    mShield.ShadowLinkShield::loadModel();
    mBow.ShadowLinkBow::loadModel();
    mBoomerang.ShadowLinkBoomerang::loadModel();
    mFireRod.ShadowLinkFireRod::loadModel();
    mIceRod.ShadowLinkIceRod::loadModel();
    mSandRod.ShadowLinkSandRod::loadModel();
    mTornadeRod.ShadowLinkTornadeRod::loadModel();
    mHammer.ShadowLinkHammer::loadModel();
    mHookShot.ShadowLinkHookShot::loadModel();
    mBottle.ShadowLinkBottle::loadModel();
    mInsectNet.ShadowLinkInsectNet::loadModel();
    mKandelaar.ShadowLinkKandelaar::loadModel();
    mHintGlasses.ShadowLinkHintGlasses::loadModel();
    mFruit.ShadowLinkFruit::loadModel();
    changeWeapon(cShadowLinkWeapon_Sword);
    ShadowLinkWeapon* mainWeapon = mMainWeapon;
    if (mainWeapon) mainWeapon->updateModel();
    ShadowLinkWeapon* subWeapon = mSubWeapon;
    if (subWeapon) subWeapon->updateModel();
    if (mMainWeapon != &mKandelaar) mKandelaar.ShadowLinkKandelaar::updateModel();
    if (mMainWeapon == &mHintGlasses) return;
    mHintGlasses.ShadowLinkHintGlasses::updateModel();
}

void ShadowLinkWeapons::updateModels()
{
    ShadowLinkWeapon* mainWeapon = mMainWeapon;
    if (mainWeapon) mainWeapon->updateModel();
    ShadowLinkWeapon* subWeapon = mSubWeapon;
    if (subWeapon) subWeapon->updateModel();
    if (mMainWeapon != &mKandelaar) mKandelaar.ShadowLinkKandelaar::updateModel();
    if (mMainWeapon == &mHintGlasses) return;
    mHintGlasses.ShadowLinkHintGlasses::updateModel();
}

bool ShadowLinkWeapons::hasWeapon(ShadowLinkWeaponKind weapon)
{
    s32 shieldLevel;
    switch (weapon) {
    case cShadowLinkWeapon_Sword: case cShadowLinkWeapon_Boots:
        break;
    case cShadowLinkWeapon_Shield:
        shieldLevel = (u8)mOwner->mEntry->mShieldLevel;
        if (shieldLevel == 0) return shieldLevel;
        break;
    case cShadowLinkWeapon_Bow:
        if (mItemX != cShadowLinkItem_Bow && mItemY != cShadowLinkItem_Bow) return false;
        break;
    case cShadowLinkWeapon_Boomerang:
        if (mItemX != cShadowLinkItem_Boomerang && mItemY != cShadowLinkItem_Boomerang) return false;
        break;
    case cShadowLinkWeapon_Bomb:
        if (mItemX != cShadowLinkItem_Bomb && mItemY != cShadowLinkItem_Bomb) return false;
        break;
    case cShadowLinkWeapon_FireRod:
        if (mItemX != cShadowLinkItem_FireRod && mItemY != cShadowLinkItem_FireRod) return false;
        break;
    case cShadowLinkWeapon_IceRod:
        if (mItemX != cShadowLinkItem_IceRod && mItemY != cShadowLinkItem_IceRod) return false;
        break;
    case cShadowLinkWeapon_SandRod:
        if (mItemX != cShadowLinkItem_SandRod && mItemY != cShadowLinkItem_SandRod) return false;
        break;
    case cShadowLinkWeapon_TornadeRod:
        if (mItemX != cShadowLinkItem_TornadeRod && mItemY != cShadowLinkItem_TornadeRod) return false;
        break;
    case cShadowLinkWeapon_Hammer:
        if (mItemX != cShadowLinkItem_Hammer && mItemY != cShadowLinkItem_Hammer) return false;
        break;
    case cShadowLinkWeapon_HookShot:
        if (mItemX != cShadowLinkItem_HookShot && mItemY != cShadowLinkItem_HookShot) return false;
        break;
    case cShadowLinkWeapon_InsectNet:
        if (mItemX != cShadowLinkItem_InsectNet && mItemY != cShadowLinkItem_InsectNet) return false;
        break;
    case cShadowLinkWeapon_Kandelaar:
        if (mItemX != cShadowLinkItem_Kandelaar && mItemY != cShadowLinkItem_Kandelaar) return false;
        break;
    case cShadowLinkWeapon_HintGlasses:
        if (mItemX != cShadowLinkItem_HintGlasses && mItemY != cShadowLinkItem_HintGlasses) return false;
        break;
    case cShadowLinkWeapon_PotionRed:
        if (mItemX != cShadowLinkItem_PotionRed && mItemY != cShadowLinkItem_PotionRed) return false;
        break;
    case cShadowLinkWeapon_PotionYellow:
        if (mItemX != cShadowLinkItem_PotionYellow && mItemY != cShadowLinkItem_PotionYellow) return false;
        break;
    case cShadowLinkWeapon_PotionPurple:
        if (mItemX != cShadowLinkItem_PotionPurple && mItemY != cShadowLinkItem_PotionPurple) return false;
        break;
    case cShadowLinkWeapon_PotionBlue:
        if (mItemX != cShadowLinkItem_PotionBlue && mItemY != cShadowLinkItem_PotionBlue) return false;
        break;
    case cShadowLinkWeapon_Fairy:
        if (mItemX != cShadowLinkItem_Fairy && mItemY != cShadowLinkItem_Fairy) return false;
        break;
    case cShadowLinkWeapon_Bee:
        if (mItemX != cShadowLinkItem_Bee && mItemY != cShadowLinkItem_Bee) return false;
        break;
    case cShadowLinkWeapon_GoldenBee:
        if (mItemX != cShadowLinkItem_GoldenBee && mItemY != cShadowLinkItem_GoldenBee) return false;
        break;
    case cShadowLinkWeapon_StopFruit:
        if (mItemX != cShadowLinkItem_StopFruit && mItemY != cShadowLinkItem_StopFruit) return false;
        break;
    case cShadowLinkWeapon_EscapeFruit:
        if (mItemX != cShadowLinkItem_EscapeFruit && mItemY != cShadowLinkItem_EscapeFruit) return false;
        break;
    case cShadowLinkWeapon_Heart:
        if (mItemX != cShadowLinkItem_Heart && mItemY != cShadowLinkItem_Heart) return false;
        break;
    case cShadowLinkWeapon_AppleRed:
        if (mItemX != cShadowLinkItem_AppleRed && mItemY != cShadowLinkItem_AppleRed) return false;
        break;
    case cShadowLinkWeapon_AppleGreen:
        if (mItemX != cShadowLinkItem_AppleGreen && mItemY != cShadowLinkItem_AppleGreen) return false;
        break;
    case cShadowLinkWeapon_Message:
        if (mItemX != cShadowLinkItem_Message && mItemY != cShadowLinkItem_Message) return false;
        break;
    case cShadowLinkWeapon_Milk:
        if (mItemX != cShadowLinkItem_Milk && mItemY != cShadowLinkItem_Milk) return false;
        break;
    case cShadowLinkWeapon_MilkMatured:
        if (mItemX != cShadowLinkItem_MilkMatured && mItemY != cShadowLinkItem_MilkMatured) return false;
        break;
    case cShadowLinkWeapon_None: case cShadowLinkWeapon_EmptyBottle: default:
        return false;
    }
    shieldLevel = 1;
    return shieldLevel;
}

void ShadowLinkWeapons::setLevelX(s8 level)
{
    ShadowLinkWeapon* weapon = getWeapon(mItemX);
    if (weapon) weapon->mLevel = level;
    mItemLevelX = level;
}

void ShadowLinkWeapons::setLevelY(s8 level)
{
    ShadowLinkWeapon* weapon = getWeapon(mItemY);
    if (weapon) weapon->mLevel = level;
    mItemLevelY = level;
}

void ShadowLinkWeapons::changeWeapon(ShadowLinkWeaponKind weapon)
{
    ShadowLinkBottle* bottle;
    s32 content;
    ShadowLinkShield* newSubWeapon;
    ShadowLinkSword* newMainWeapon;
    if (mCurrentWeapon == weapon) return;
    ShadowLinkWeapon* mainWeapon = mMainWeapon;
    if (mainWeapon) mainWeapon->onPutAway();
    mCurrentWeapon = weapon;
    switch (weapon) {
    case cShadowLinkWeapon_Sword: case cShadowLinkWeapon_Boots:
        newMainWeapon = &mSword;
        newSubWeapon = &mShield;
        break;
    case cShadowLinkWeapon_Shield:
        newMainWeapon = (ShadowLinkSword*)&mShield;
        newSubWeapon = (ShadowLinkShield*)&mSword;
        break;
    case cShadowLinkWeapon_Bow:
        newSubWeapon = NULL;
        newMainWeapon = (ShadowLinkSword*)&mBow;
        break;
    case cShadowLinkWeapon_Boomerang:
        newSubWeapon = NULL;
        newMainWeapon = (ShadowLinkSword*)&mBoomerang;
        break;
    case cShadowLinkWeapon_Bomb:
        newSubWeapon = NULL;
        newMainWeapon = (ShadowLinkSword*)&mBomb;
        break;
    case cShadowLinkWeapon_FireRod:
        newSubWeapon = NULL;
        newMainWeapon = (ShadowLinkSword*)&mFireRod;
        break;
    case cShadowLinkWeapon_IceRod:
        newSubWeapon = NULL;
        newMainWeapon = (ShadowLinkSword*)&mIceRod;
        break;
    case cShadowLinkWeapon_SandRod:
        newSubWeapon = NULL;
        newMainWeapon = (ShadowLinkSword*)&mSandRod;
        break;
    case cShadowLinkWeapon_TornadeRod:
        newSubWeapon = NULL;
        newMainWeapon = (ShadowLinkSword*)&mTornadeRod;
        break;
    case cShadowLinkWeapon_Hammer:
        newSubWeapon = NULL;
        newMainWeapon = (ShadowLinkSword*)&mHammer;
        break;
    case cShadowLinkWeapon_HookShot:
        newSubWeapon = NULL;
        newMainWeapon = (ShadowLinkSword*)&mHookShot;
        break;
    case cShadowLinkWeapon_InsectNet:
        mMainWeapon = &mInsectNet;
        mSubWeapon = NULL;
        mInsectNet.use(0);
        goto LC4;
    case cShadowLinkWeapon_Kandelaar:
        mMainWeapon = &mKandelaar;
        mSubWeapon = NULL;
        mKandelaar.use(0);
        goto LC4;
    case cShadowLinkWeapon_HintGlasses:
        mMainWeapon = &mHintGlasses;
        mSubWeapon = NULL;
        mHintGlasses.use(0);
        goto LC4;
    case cShadowLinkWeapon_PotionRed:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 1;
        goto LB6;
    case cShadowLinkWeapon_PotionYellow:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 3;
        goto LB6;
    case cShadowLinkWeapon_PotionPurple:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 4;
        goto LB6;
    case cShadowLinkWeapon_PotionBlue:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 2;
        goto LB6;
    case cShadowLinkWeapon_Fairy:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 7;
        goto LB6;
    case cShadowLinkWeapon_Bee:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 5;
        goto LB6;
    case cShadowLinkWeapon_GoldenBee:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 6;
        goto LB6;
    case cShadowLinkWeapon_StopFruit: case cShadowLinkWeapon_EscapeFruit:
        newSubWeapon = NULL;
        newMainWeapon = (ShadowLinkSword*)&mFruit;
        break;
    case cShadowLinkWeapon_Heart:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 8;
        goto LB6;
    case cShadowLinkWeapon_AppleRed:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 9;
        goto LB6;
    case cShadowLinkWeapon_AppleGreen:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 0xA;
        goto LB6;
    case cShadowLinkWeapon_Message:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 0xB;
        goto LB6;
    case cShadowLinkWeapon_Milk:
        bottle = &mBottle;
        mMainWeapon = bottle;
        mSubWeapon = NULL;
        content = 0xC;
        goto LB6;
    case cShadowLinkWeapon_MilkMatured:
        mMainWeapon = &mBottle;
        mSubWeapon = NULL;
        mBottle.useContent(cShadowLinkBottleContent_MilkMatured);
        goto LC4;
    case cShadowLinkWeapon_None: case cShadowLinkWeapon_EmptyBottle: default:
        goto LC4;
    }
    mMainWeapon = newMainWeapon;
    mSubWeapon = newSubWeapon;
    goto LC4;
LB6:;
    bottle->useContent((ShadowLinkBottleContent)content);
LC4:;
    ShadowLinkWeapon* mainWeapon2 = mMainWeapon;
    mainWeapon2->onTakeOut();
    updateModelVisibility();
}

ShadowLinkWeapon* ShadowLinkWeapons::getWeapon(ShadowLinkItem item)
{
    switch (item) {
    case cShadowLinkItem_Bomb:
        return &mBomb;
    case cShadowLinkItem_Boomerang:
        return &mBoomerang;
    case cShadowLinkItem_Bow:
        return &mBow;
    case cShadowLinkItem_Hammer:
        return &mHammer;
    case cShadowLinkItem_SandRod:
        return &mSandRod;
    case cShadowLinkItem_FireRod:
        return &mFireRod;
    case cShadowLinkItem_IceRod:
        return &mIceRod;
    case cShadowLinkItem_TornadeRod:
        return &mTornadeRod;
    case cShadowLinkItem_HookShot:
        return &mHookShot;
    case cShadowLinkItem_Kandelaar:
        return &mKandelaar;
    case cShadowLinkItem_InsectNet:
        return &mInsectNet;
    case cShadowLinkItem_HintGlasses:
        return &mHintGlasses;
    case cShadowLinkItem_EmptyBottle: case cShadowLinkItem_PotionRed: case cShadowLinkItem_PotionBlue: case cShadowLinkItem_PotionPurple: case cShadowLinkItem_PotionYellow: case cShadowLinkItem_Fairy: case cShadowLinkItem_Bee: case cShadowLinkItem_GoldenBee: case cShadowLinkItem_Heart: case cShadowLinkItem_AppleRed: case cShadowLinkItem_AppleGreen: case cShadowLinkItem_Message: case cShadowLinkItem_Milk: case cShadowLinkItem_MilkMatured:
        return &mBottle;
    case cShadowLinkItem_EscapeFruit: case cShadowLinkItem_StopFruit:
        return &mFruit;
    case cShadowLinkItem_None: default:
        return NULL;
    }
}

void ShadowLinkWeapons::update()
{
    ShadowLinkWeapon* mainWeapon = mMainWeapon;
    if (mainWeapon) mainWeapon->update();
    ShadowLinkWeapon* subWeapon = mSubWeapon;
    if (subWeapon) subWeapon->update();
    if (mMainWeapon != &mKandelaar) mKandelaar.ShadowLinkKandelaar::update();
    if (mMainWeapon == &mHintGlasses) return;
    mHintGlasses.ShadowLinkHintGlasses::update();
}

void ShadowLinkWeapons::setVisible(bool isVisible)
{
    mSword.mIsVisible = isVisible;
    mShield.mIsVisible = isVisible;
    mBow.mIsVisible = isVisible;
    mBoomerang.mIsVisible = isVisible;
    mFireRod.mIsVisible = isVisible;
    mIceRod.mIsVisible = isVisible;
    mSandRod.mIsVisible = isVisible;
    mTornadeRod.mIsVisible = isVisible;
    mHammer.mIsVisible = isVisible;
    mHookShot.mIsVisible = isVisible;
    mInsectNet.mIsVisible = isVisible;
    mBottle.mIsVisible = isVisible;
    mFruit.mIsVisible = isVisible;
    mBomb.mIsVisible = isVisible;
}

void ShadowLinkWeapons::useFairy()
{
    s32 id;
    if (mItemX == cShadowLinkItem_Fairy) {
        mItemX = cShadowLinkItem_None;
    } else if (mItemY == cShadowLinkItem_Fairy) {
        mItemY = cShadowLinkItem_None;
    }
    sShadowLinkMgr->useItem(cShadowLinkItem_Fairy);
    EnemyShadowLink* owner = mOwner;
    if (owner->mLife <= 0) owner->setLife(0);
    mOwner->addLife(0x14);
    id = mOwner->mId;
    ObjFairy::spawnForShadowLink(&id);
}

void ShadowLinkWeapons::use(s16 action)
{
    ShadowLinkWeapon* mainWeapon = mMainWeapon;
    if (!mainWeapon) return;
    mainWeapon->use(action);
}

void ShadowLinkWeapons::updateModelVisibility()
{
    mSword.ShadowLinkSword::setModelVisible(false);
    mShield.ShadowLinkShield::setModelVisible(false);
    mBow.ShadowLinkBow::setModelVisible(false);
    mBoomerang.ShadowLinkBoomerang::setModelVisible(false);
    mFireRod.ShadowLinkFireRod::setModelVisible(false);
    mIceRod.ShadowLinkIceRod::setModelVisible(false);
    mSandRod.ShadowLinkSandRod::setModelVisible(false);
    mTornadeRod.ShadowLinkTornadeRod::setModelVisible(false);
    mHammer.ShadowLinkHammer::setModelVisible(false);
    mHookShot.ShadowLinkHookShot::setModelVisible(false);
    mInsectNet.ShadowLinkInsectNet::setModelVisible(false);
    mBottle.ShadowLinkBottle::setModelVisible(false);
    mFruit.ShadowLinkFruit::setModelVisible(false);
    switch (mCurrentWeapon) {
    case cShadowLinkWeapon_Sword: case cShadowLinkWeapon_Shield:
        mSword.ShadowLinkSword::setModelVisible(true);
        mShield.ShadowLinkShield::setModelVisible(true);
        return;
    case cShadowLinkWeapon_Bow:
        mBow.ShadowLinkBow::setModelVisible(true);
        return;
    case cShadowLinkWeapon_Boomerang:
        mBoomerang.ShadowLinkBoomerang::setModelVisible(true);
        return;
    case cShadowLinkWeapon_FireRod:
        mFireRod.ShadowLinkFireRod::setModelVisible(true);
        return;
    case cShadowLinkWeapon_IceRod:
        mIceRod.ShadowLinkIceRod::setModelVisible(true);
        return;
    case cShadowLinkWeapon_SandRod:
        mSandRod.ShadowLinkSandRod::setModelVisible(true);
        return;
    case cShadowLinkWeapon_TornadeRod:
        mTornadeRod.ShadowLinkTornadeRod::setModelVisible(true);
        return;
    case cShadowLinkWeapon_Hammer:
        mHammer.ShadowLinkHammer::setModelVisible(true);
        return;
    case cShadowLinkWeapon_HookShot:
        mHookShot.ShadowLinkHookShot::setModelVisible(true);
        return;
    case cShadowLinkWeapon_InsectNet:
        mInsectNet.ShadowLinkInsectNet::setModelVisible(true);
        return;
    case cShadowLinkWeapon_Kandelaar:
        mKandelaar.ShadowLinkKandelaar::setModelVisible(true);
        return;
    case cShadowLinkWeapon_HintGlasses:
        mHintGlasses.ShadowLinkHintGlasses::setModelVisible(true);
        return;
    case cShadowLinkWeapon_PotionRed: case cShadowLinkWeapon_PotionYellow: case cShadowLinkWeapon_PotionPurple: case cShadowLinkWeapon_PotionBlue: case cShadowLinkWeapon_Fairy: case cShadowLinkWeapon_Bee: case cShadowLinkWeapon_GoldenBee: case cShadowLinkWeapon_Milk: case cShadowLinkWeapon_MilkMatured:
        mBottle.ShadowLinkBottle::setModelVisible(true);
        return;
    case cShadowLinkWeapon_StopFruit: case cShadowLinkWeapon_EscapeFruit:
        mFruit.ShadowLinkFruit::setModelVisible(true);
        return;
    case cShadowLinkWeapon_None: case cShadowLinkWeapon_Bomb: case cShadowLinkWeapon_Boots: case cShadowLinkWeapon_EmptyBottle: case cShadowLinkWeapon_Heart: case cShadowLinkWeapon_AppleRed: case cShadowLinkWeapon_AppleGreen: case cShadowLinkWeapon_Message: default:
        return;
    }
}

ShadowLinkWeapons::ShadowLinkWeapons(EnemyShadowLink* owner)
    : mSword(owner), mShield(owner), mBow(owner), mBoomerang(owner), mFireRod(owner), mIceRod(owner), mTornadeRod(owner), mSandRod(owner), mHammer(owner), mHookShot(owner), mBottle(owner), mInsectNet(owner), mKandelaar(owner), mHintGlasses(owner), mFruit(owner), mBomb(owner)
{
    mCurrentWeapon = cShadowLinkWeapon_None;
    mMainWeapon = NULL;
    mSubWeapon = NULL;
    mItemX = cShadowLinkItem_Bow;
    mItemY = cShadowLinkItem_Bow;
    mItemLevelX = 0;
    mItemLevelY = 0;
    mOwner = owner;
}

void ShadowLinkStateMgr::postUpdate()
{
    ShadowLinkState* currentState = mCurrentState;
    currentState->postUpdate();
}

void ShadowLinkStateMgr::init()
{
    mSwordState.ShadowLinkStateSword::init();
    mShieldState.ShadowLinkStateShield::init();
    mBowState.ShadowLinkStateArrow::init();
    mBoomerangState.ShadowLinkStateBoomerang::init();
    mFireRodState.ShadowLinkStateFireRod::init();
    mIceRodState.ShadowLinkStateIceRod::init();
    mTornadeRodState.ShadowLinkStateTornadeRod::init();
    mSandRodState.ShadowLinkStateSandRod::init();
    mHammerState.ShadowLinkStateHammer::init();
    mBombState.ShadowLinkStateBomb::init();
    mHookShotState.ShadowLinkStateHookShot::init();
    mDashState.ShadowLinkStateDash::init();
    mInsectNetState.ShadowLinkStateInsect::init();
    mItemState.ShadowLinkStateItem::init();
    changeWeapon(cShadowLinkWeapon_Sword, 0);
}

bool ShadowLinkStateMgr::changeWeapon(ShadowLinkWeaponKind weapon, s32 isForced)
{
    bool isChanged;
    ShadowLinkState* currentState4;
    EnemyShadowLink* owner;
    ShadowLinkState* currentState5;
    EnemyShadowLink* owner2;
    ShadowLinkState* currentState7;
    EnemyShadowLink* owner3;
    ShadowLinkState* currentState8;
    EnemyShadowLink* owner4;
    ShadowLinkState* currentState10;
    EnemyShadowLink* owner6;
    ShadowLinkState* currentState9;
    EnemyShadowLink* owner5;
    ShadowLinkState* currentState11;
    EnemyShadowLink* owner7;
    ShadowLinkState* currentState14;
    EnemyShadowLink* owner9;
    ShadowLinkState* currentState12;
    EnemyShadowLink* owner8;
    ShadowLinkState* currentState6;
    ShadowLinkState* currentState13;
    ShadowLinkStateItem* itemState;
    ShadowLinkState* currentState15;
    EnemyShadowLink* owner10;
    ShadowLinkState* currentState2;
    ShadowLinkState* currentState3;
    if (isForced == 0) {
        ShadowLinkState* currentState = mCurrentState;
        if (currentState) {
            isChanged = currentState->mCanChangeWeapon;
            if (!isChanged) return isChanged;
        }
    }
    if (weapon != cShadowLinkWeapon_EscapeFruit) {
        isChanged = mOwner->mWeapons.hasWeapon(weapon);
        if (!isChanged) return isChanged;
        if (!mOwner->isInvincible() || weapon != cShadowLinkWeapon_Shield) {
            switch (weapon) {
            case cShadowLinkWeapon_Sword:
                if (mCurrentState == &mSwordState) return false;
                mOwner->mWeapons.changeWeapon(weapon);
                currentState2 = mCurrentState;
                if (currentState2) currentState2->end();
                mCurrentState = &mSwordState;
                mSwordState.ShadowLinkStateSword::start();
                goto L1E2;
            case cShadowLinkWeapon_Shield:
                if (mCurrentState == &mShieldState) return false;
                mOwner->mWeapons.changeWeapon(weapon);
                currentState3 = mCurrentState;
                if (currentState3) currentState3->end();
                mCurrentState = &mShieldState;
                mShieldState.ShadowLinkStateShield::start();
                goto L1E2;
            case cShadowLinkWeapon_Bow:
                if (mCurrentState == &mBowState) return false;
                isChanged = mOwner->mMagic.canUseBow();
                if (!isChanged) return isChanged;
                mOwner->mMagic.useBow();
                currentState4 = mCurrentState;
                if (currentState4) currentState4->end();
                owner = mOwner;
                mCurrentState = &mBowState;
                owner->mWeapons.changeWeapon(weapon);
                mBowState.ShadowLinkStateArrow::start();
                goto L1E2;
            case cShadowLinkWeapon_Boomerang:
                if (mCurrentState == &mBoomerangState) return false;
                isChanged = mOwner->mWeapons.mBoomerang.canThrow();
                if (!isChanged) return isChanged;
                isChanged = mOwner->mMagic.canUseBoomerang();
                if (!isChanged) return isChanged;
                mOwner->mMagic.useBoomerang();
                currentState5 = mCurrentState;
                if (currentState5) currentState5->end();
                owner2 = mOwner;
                mCurrentState = &mBoomerangState;
                owner2->mWeapons.changeWeapon(weapon);
                mBoomerangState.ShadowLinkStateBoomerang::start();
                goto L1E2;
            case cShadowLinkWeapon_Bomb:
                isChanged = mOwner->mMagic.canUseBomb();
                if (!isChanged) return isChanged;
                if (mCurrentState == &mBombState || mOwner->mBombId != 0) return false;
                mBombState.mBombId = 0;
                mOwner->mMagic.useBomb();
                currentState6 = mCurrentState;
                if (currentState6) currentState6->end();
                mCurrentState = &mBombState;
                mBombState.ShadowLinkStateBomb::start();
                goto L1E2;
            case cShadowLinkWeapon_FireRod:
                if (mCurrentState == &mFireRodState) return false;
                isChanged = mOwner->mMagic.canUseFireRod();
                if (!isChanged) return isChanged;
                mOwner->mMagic.useFireRod();
                currentState7 = mCurrentState;
                if (currentState7) currentState7->end();
                owner3 = mOwner;
                mCurrentState = &mFireRodState;
                owner3->mWeapons.changeWeapon(weapon);
                mFireRodState.ShadowLinkStateFireRod::start();
                goto L1E2;
            case cShadowLinkWeapon_IceRod:
                if (mCurrentState == &mIceRodState) return false;
                isChanged = mOwner->mMagic.canUseIceRod();
                if (!isChanged) return isChanged;
                mOwner->mMagic.useIceRod();
                currentState8 = mCurrentState;
                if (currentState8) currentState8->end();
                owner4 = mOwner;
                mCurrentState = &mIceRodState;
                owner4->mWeapons.changeWeapon(weapon);
                mIceRodState.ShadowLinkStateIceRod::start();
                goto L1E2;
            case cShadowLinkWeapon_SandRod:
                if (mCurrentState == &mSandRodState) return false;
                isChanged = mOwner->mMagic.canUseSandRod();
                if (!isChanged) return isChanged;
                mOwner->mMagic.useSandRod();
                currentState9 = mCurrentState;
                if (currentState9) currentState9->end();
                owner5 = mOwner;
                mCurrentState = &mSandRodState;
                owner5->mWeapons.changeWeapon(weapon);
                mSandRodState.ShadowLinkStateSandRod::start();
                goto L1E2;
            case cShadowLinkWeapon_TornadeRod:
                if (mCurrentState == &mTornadeRodState) return false;
                isChanged = mOwner->mMagic.canUseTornadeRod();
                if (!isChanged) return isChanged;
                mOwner->mMagic.useTornadeRod();
                currentState10 = mCurrentState;
                if (currentState10) currentState10->end();
                owner6 = mOwner;
                mCurrentState = &mTornadeRodState;
                owner6->mWeapons.changeWeapon(weapon);
                mTornadeRodState.ShadowLinkStateTornadeRod::start();
                goto L1E2;
            case cShadowLinkWeapon_Hammer:
                if (mCurrentState == &mHammerState) return false;
                isChanged = mOwner->mMagic.canUseHammer();
                if (!isChanged) return isChanged;
                mOwner->mMagic.useHammer();
                currentState11 = mCurrentState;
                if (currentState11) currentState11->end();
                owner7 = mOwner;
                mCurrentState = &mHammerState;
                owner7->mWeapons.changeWeapon(weapon);
                mHammerState.ShadowLinkStateHammer::start();
                goto L1E2;
            case cShadowLinkWeapon_HookShot:
                if (mCurrentState == &mHookShotState) return false;
                isChanged = mOwner->mMagic.canUseHookShot();
                if (!isChanged) return isChanged;
                mOwner->mMagic.useHookShot();
                currentState12 = mCurrentState;
                if (currentState12) currentState12->end();
                owner8 = mOwner;
                mCurrentState = &mHookShotState;
                owner8->mWeapons.changeWeapon(weapon);
                mHookShotState.ShadowLinkStateHookShot::start();
                goto L1E2;
            case cShadowLinkWeapon_Boots:
                if (mCurrentState == &mDashState) return false;
                mOwner->mWeapons.changeWeapon(cShadowLinkWeapon_Sword);
                currentState13 = mCurrentState;
                if (currentState13) currentState13->end();
                mCurrentState = &mDashState;
                mDashState.ShadowLinkStateDash::start();
                goto L1E2;
            case cShadowLinkWeapon_InsectNet:
                currentState14 = mCurrentState;
                if (currentState14 == &mInsectNetState) return false;
                if (currentState14) currentState14->end();
                owner9 = mOwner;
                mCurrentState = &mInsectNetState;
                owner9->mWeapons.changeWeapon(weapon);
                mInsectNetState.ShadowLinkStateInsect::start();
                goto L1E2;
            case cShadowLinkWeapon_Kandelaar:
                isChanged = mOwner->mMagic.canUseKandelaar();
                if (!isChanged) return isChanged;
                itemState = &mItemState;
                if (mCurrentState == itemState) return false;
                mOwner->mMagic.useKandelaar();
                mOwner->mWeapons.changeWeapon(weapon);
                currentState15 = mCurrentState;
                mItemState.mItem = weapon;
                if (!currentState15) goto L1DF;
                break;
            case cShadowLinkWeapon_HintGlasses: case cShadowLinkWeapon_PotionRed: case cShadowLinkWeapon_PotionYellow: case cShadowLinkWeapon_PotionPurple: case cShadowLinkWeapon_PotionBlue: case cShadowLinkWeapon_Fairy: case cShadowLinkWeapon_Bee: case cShadowLinkWeapon_GoldenBee: case cShadowLinkWeapon_StopFruit: case cShadowLinkWeapon_EscapeFruit: case cShadowLinkWeapon_Heart: case cShadowLinkWeapon_AppleRed: case cShadowLinkWeapon_AppleGreen: case cShadowLinkWeapon_Message: case cShadowLinkWeapon_Milk: case cShadowLinkWeapon_MilkMatured:
                itemState = &mItemState;
                if (mCurrentState == itemState) return false;
                owner10 = mOwner;
                mItemState.mItem = weapon;
                owner10->mWeapons.changeWeapon(weapon);
                currentState15 = mCurrentState;
                if (!currentState15) goto L1DF;
                break;
            case cShadowLinkWeapon_None: case cShadowLinkWeapon_EmptyBottle: default:
                goto L1E2;
            }
            currentState15->end();
        L1DF:;
            mCurrentState = itemState;
            itemState->ShadowLinkStateItem::start();
        L1E2:;
            isChanged = true;
            mWeapon = weapon;
            return isChanged;
        }
    }
    return false;
}

void ShadowLinkStateMgr::update()
{
    ShadowLinkState* currentState = mCurrentState;
    currentState->update();
}

bool ShadowLinkStateMgr::pickUpBomb()
{
    s32 isStarted;
    if (mCurrentState == &mBombState) {
        isStarted = 0;
    } else {
        mBombState.mBombId = mOwner->mBombId;
        mCurrentState = &mBombState;
        mBombState.ShadowLinkStateBomb::start();
        isStarted = 1;
    }
    return isStarted;
}

ShadowLinkStateMgr::ShadowLinkStateMgr(EnemyShadowLink* owner)
    : mSwordState(owner), mShieldState(owner), mBowState(owner), mBoomerangState(owner), mFireRodState(owner), mIceRodState(owner), mTornadeRodState(owner), mSandRodState(owner), mHammerState(owner), mBombState(owner), mHookShotState(owner), mDashState(owner), mInsectNetState(owner), mItemState(owner)
{
    mCurrentState = NULL;
    mOwner = owner;
    mWeapon = cShadowLinkWeapon_Sword;
}

void ShadowLinkState::startReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u32)(reaction - 0x15) > 7) {
        if (reaction == cRT_Launch) {
            mOwner->mLinkModel.playAnim(0x4E, 0xA, 1);
            goto L2D;
        }
        if (reaction == cRT_SinkingSand) {
            mOwner->mLinkModel.playAnim(0x4D, 0xA, 1);
            goto L2D;
        }
    } else {
        mOwner->mLinkModel.setSilhouetteVisible(false);
        mOwner->mLinkModel.playAnim(0x42, 0xA, 1);
        if (mOwner->mEntry->mIsPractice) mOwner->playSE(sead::SafeString("SE_CrossOldMan_V_FALL"), NULL);
        EnemyShadowLink* owner = mOwner;
        if (owner->mLife > 0) owner->mHitFlags = 0;
    }
    if ((u32)(reaction - 5) <= 4) goto L30;
L2D:;
    if ((u32)(reaction - 0x12) > 1) {
        if (damage->mDamage == 0) return;
        mOwner->mLinkModel.startBlink(0x3C, 1);
        return;
    }
L30:;
    mOwner->mStance = cShadowLinkStance_Normal;
    mOwner->mLinkModel.resetAnim(0);
    EnemyShadowLink* owner2 = mOwner;
    owner2->mNoHitTimer = 0;
    owner2->mLinkModel.startBlink(0, 1);
}

bool ShadowLinkStateBomb::canPickUp(ObjBombS* bomb)
{
    s32 result;
    if (bomb) {
        s8 state = bomb->mStateMachine.mState;
        if ((state == 0 || state == 4) && !bomb->mIsCarried && !mOwner->isBombBurning(bomb)) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

void ShadowLinkMgr::startFight(s32 shadowLinkId)
{
    ShadowLinkBattle* battle = mBattle;
    if (!battle) return;
    battle->startFight(shadowLinkId);
}

void ShadowLinkMgr::loadProgress(ShadowLinkProgressSaveData* data)
{
    s32 winStreak = data->mWinStreak;
    mWinStreak = winStreak;
    s32 winNum = data->mWinNum;
    mWinNum = winNum;
    s32 playTime = data->mPlayTime;
    if (winStreak <= 0) winStreak = 0;
    mPlayTime = playTime;
    u32 medals2 = data->mMedals[0];
    u32 medals = data->mMedals[1];
    if (winNum <= 0) winNum = 0;
    mMedals[0] = medals2;
    mMedals[1] = medals;
    u32 visitedRooms = data->mVisitedRooms[0];
    u32 visitedRooms2 = data->mVisitedRooms[1];
    u32 visitedRooms3 = data->mVisitedRooms[2];
    mVisitedRooms[3] = data->mVisitedRooms[3];
    mVisitedRooms[0] = visitedRooms;
    mVisitedRooms[1] = visitedRooms2;
    mVisitedRooms[2] = visitedRooms3;
    mWinStreak = winStreak;
    if (winStreak > winNum) winStreak = winNum;
    s32 medalNum = 0;
    mWinNum = winNum;
    s32 index = medalNum;
    mWinStreak = winStreak;
    do {
        s32 bitNum = sead::BitFlagUtil::countOnBit(mMedals[index]);
        index++;
        medalNum += bitNum;
    } while ((u32)index < 2);
    if (medalNum > 0x32) {
        mMedals[0] = 0;
        mMedals[1] = 0;
    }
}

void ShadowLinkMgr::onShadowLinkDead()
{
    ShadowLinkBattle* battle = mBattle;
    if (!battle) return;
    battle->onShadowLinkDead();
}

void ShadowLinkMgr::addShadowLinkDamage(s32 damage)
{
    ShadowLinkBattle* battle = mBattle;
    if (battle) battle->mShadowLinkDamage = damage + battle->mShadowLinkDamage;
}

void SoundMgr::setShadowLinkGroundMaterial(s32 material)
{
    nw::snd::SequenceSoundHandle::writeGlobalVariable(2, (s16)material);
}

void SoundMgr::playShadowLinkFootstep(f32 speed)
{
    s32 lastWallStepSound2;
    s32 v11;
    EnemyShadowLink* shadowLink = mShadowLink;
    if (shadowLink) {
        const char* p = data_00711F70;
        sead::FixedSafeString<64> name(p);
        addShadowLinkMaterialToName(name);
        const char* p3 = name.cstr();
        GameAudioPlayer* player = mPlayer;
        const char* p4 = p3;
        sead::AudioDataMgr* dataMgr = player->mDataMgr;
        s32 firstId = ((nw::snd::MemorySoundArchive*)dataMgr->getArchive())->getItemId(p4);
        PadMgr* sPadMgr2 = sPadMgr;
        u32 variant = sPadMgr2->mRandom.getU32(3);
        s32 lastWallStepSound = mLastWallStepSound;
        if ((s32)(firstId + variant) == lastWallStepSound) {
            do {
                PadMgr* sPadMgr3 = sPadMgr;
                variant = sPadMgr3->mRandom.getU32(3);
                lastWallStepSound2 = mLastWallStepSound;
            } while ((s32)(firstId + variant) == lastWallStepSound2);
        }
        mLastWallStepSound = firstId + variant;
        GameAudioPlayer* player2 = mPlayer;
        sead::AudioDataMgr* dataMgr2 = player2->mDataMgr;
        name.format(dataMgr2->getArchive()->getItemLabel(firstId + variant));
        {
            SoundHandle soundHandle;
            soundHandle.setPlayerId(0x4000008);
            v11 = playStepSound(name, &soundHandle, 1, speed);
        }
        shadowLink = (EnemyShadowLink*)v11;
    }
}

void EnemyShadowLink::resetReaction()
{
    mDeathKind = 8;
    mReaction->mScale.x = 1.0f;
    mReaction->mScale.y = 1.0f;
    mReaction->mScale.z = 1.0f;
    mReaction->mOffset.x = 0.0f;
    mReaction->mOffset.y = 0.0f;
    mReaction->mOffset.z = 0.0f;
    mPitch = 0;
    mPitchSpeed = 0;
    clearIceColor();
}

bool canPlayerShootSwordBeam()
{
    s32 v2;
    s32 v = sPlayerMgr->getLife();
    if ((u32)sPlayerMgr->getLifeMax() <= (u32)v && sPlayerMgr->getSwordLevel() != 0) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool EnemyShadowLink::isPlayerOpen()
{
    bool v;
    if (!mIsInvincible && !sPlayerMgr->isPlayerState(0x16) && ((!sPlayerMgr->isPlayerState(0x38) && !sPlayerMgr->isPlayerState(0x37)) || 0x40400000 <= bits(mPlayerDistance)) && ((!sPlayerMgr->isPlayerState(0x3C) && !sPlayerMgr->isPlayerState(0x3D) && !sPlayerMgr->isPlayerState(0x3E)) || mPlayerDistance >= 8.0f)) {
        v = sPlayerMgr->isPlayerState(0x21);
        if (!v) return v;
    }
    v = true;
    return v;
}

f32 EnemyShadowLink::getKnockBackRate(EnemyReactionKind reaction, EnemyDamage* damage, s32* frames)
{
    f32 x;
    if ((u8)damage->mKind == 6) {
        x = 0.5f;
        *frames = 0xF;
    } else {
        x = 1.0f;
    }
    return x;
}

bool EnemyShadowLink::canShootSwordBeam()
{
    ShadowLinkEntry* entry = mEntry;
    return entry->mSwordLevel > 0 && entry->mLife <= mLife ? 1 : 0;
}

bool EnemyShadowLink::isLifeLow()
{
    s32 life = (u8)mEntry->mLife;
    s32 v = (u8)(u16)mLife;
    s32 v2 = 0xC;
    if (life != 0x18) {
        if (life <= 0x18) {
            if (life == 0xC) {
                v2 = 4;
                return (u32)v <= (u32)v2 ? 1 : 0;
            }
            if (life != 16 && life != 0x14) return (u32)v <= (u32)v2 ? 1 : 0;
            v2 = 6;
            return (u32)v <= (u32)v2 ? 1 : 0;
        }
        if (life != 0x1C) {
            if (life != 32 && life != 0x24) return (u32)v <= (u32)v2 ? 1 : 0;
            v2 = 0xA;
            return (u32)v <= (u32)v2 ? 1 : 0;
        }
    }
    v2 = 8;
    return (u32)v <= (u32)v2 ? 1 : 0;
}

bool EnemyShadowLink::isInvincible()
{
    return mIsInvincible;
}

bool PlayerMagic::canUseKandelaar()
{
    return mAmount >= 0.0f ? 1 : 0;
}

bool ShadowLinkModel::isLowerFramePassed(f32 frame)
{
    return mPrevFrame < frame && mLowerAnimator->mTracks->mFrame >= frame ? 1 : 0;
}

bool ShadowLinkAI::isPlayerAimingAtOwner()
{
    sead::Vector3f fromPlayer;
    sead::Vector3f playerForward;
    f32 x;
    s32 result;
    s32 isAiming = 0;
    if (sPlayerMgr->isPlayerState(0x35) || sPlayerMgr->isPlayerState(0x4C) || sPlayerMgr->isPlayerState(0x4B)) isAiming = 1;
    if (((sPlayerMgr->isPlayerState(0x34) || (sPlayerMgr->isPlayerState(0x53) && (u32)sPlayerMgr->getItemLevel(7) >= 3)) && mOwner->mWeapons.mShield.mModelIndex == 0xD) || isAiming != 0) {
        fromPlayer.setSub(mOwner->mPosition, *sPlayerMgr->mPlayerPosition);
        f32 x5 = fromPlayer.x;
        f32 y = fromPlayer.y;
        f32 z = fromPlayer.z;
        makeVector(&playerForward, *sPlayerMgr->mPlayerAngle, 1.0f);
        playerForward.y = 0.0f;
        if (x5 * playerForward.x + y * 0.0f + z * playerForward.z > 0.5f) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

bool ShadowLinkAI::isAimingPlayerInFront()
{
    sead::Vector3f toPlayer;
    f32 x;
    s32 result;
    if (sPlayerMgr->isPlayerState(0x35) || sPlayerMgr->isPlayerState(0x4C) || sPlayerMgr->isPlayerState(0x4B) || sPlayerMgr->isPlayerState(0x34) || (sPlayerMgr->isPlayerState(0x53) && (u32)sPlayerMgr->getItemLevel(7) >= 3)) {
        toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mOwner->mPosition);
        sead::Vector3f* faceDirection = &mOwner->mFaceDirection;
        if (toPlayer.x * faceDirection->x + toPlayer.y * faceDirection->y + toPlayer.z * faceDirection->z > 0.7f) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

bool ShadowLinkWeapons::isCloseItem(ShadowLinkItem item)
{
    return item != cShadowLinkItem_TornadeRod && item != cShadowLinkItem_InsectNet && item != cShadowLinkItem_Hammer && item != cShadowLinkItem_IceRod && item != cShadowLinkItem_FireRod && item != cShadowLinkItem_Boomerang && item != cShadowLinkItem_SandRod ? 0 : 1;
}

bool ShadowLinkWeapons::isHealItem(ShadowLinkItem item)
{
    return item != cShadowLinkItem_PotionRed && item != cShadowLinkItem_PotionBlue && item != cShadowLinkItem_Milk && item != cShadowLinkItem_MilkMatured && item != cShadowLinkItem_Heart && item != cShadowLinkItem_AppleRed && item != cShadowLinkItem_AppleGreen ? 0 : 1;
}

bool ShadowLinkWeapons::isSupportItem(ShadowLinkItem item)
{
    return item != cShadowLinkItem_Bee && item != cShadowLinkItem_GoldenBee && item != cShadowLinkItem_EscapeFruit && item != cShadowLinkItem_StopFruit && item != cShadowLinkItem_PotionPurple ? 0 : 1;
}

bool ShadowLinkWeapons::isBomb(ShadowLinkItem item)
{
    return item == cShadowLinkItem_Bomb ? 1 : 0;
}

bool ShadowLinkWeapons::isToolItem(ShadowLinkItem item)
{
    return item != cShadowLinkItem_HintGlasses && item != cShadowLinkItem_Kandelaar && item != cShadowLinkItem_InsectNet ? 0 : 1;
}

bool ShadowLinkWeapons::isSandRod(ShadowLinkItem item)
{
    return item == cShadowLinkItem_SandRod ? 1 : 0;
}
