#include "Actor/Object/AreaDropBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionShape.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

s32 func_0066A650(void*, s32);
extern u8 data_0069435C[];
extern u8 data_006F6410[];
extern s32 data_00727880;
extern s32 data_00727884;

void AreaDropBase::dropBomb()
{
    s32 b50[11];
    s32 v2;
    f32 x = mPosition.x;
    f32 z = mPosition.z;
    CollisionShape* areaShape = mAreaShape;
    f32 x2 = x;
    f32 x3 = z;
    s32 playerAngle = *sPlayerMgr->mPlayerAngle;
    if (areaShape) {
        f32 x4 = field<f32>(areaShape, 0x58) * 0.5f;
        f32 x5 = field<f32>(areaShape, 0x60) * 0.5f;
        s32 v = (u32)(playerAngle + 0x20000000) >> 0x1E;
        if (v == 0) {
            x -= x4;
            x2 += x4;
            f32 x6 = x5 + 1.0f;
            x3 -= x6;
            z = z - (x6 + 1.0f);
        } else if (v == 1) {
            f32 x7 = x4 + 1.0f;
            z -= x5;
            x3 += x5;
            x2 -= x7;
            x = x - (x7 + 1.0f);
        } else if (v == 2) {
            x -= x4;
            x2 += x4;
            x3 = x3 + x5 + 2.0f;
            z = z + (x5 + 1.0f);
        } else if (v == 3) {
            z -= x5;
            x3 += x5;
            x2 = x2 + x4 + 2.0f;
            x = x + (x4 + 1.0f);
        }
        s32 y = bits(mPosition.y);
        s32 z2 = bits(mPosition.z);
        PadMgr* sPadMgr2 = sPadMgr;
        field<s32>(b50, 0x14) = bits(mPosition.x);
        field<s32>(b50, 0x18) = y;
        field<s32>(b50, 0x1C) = z2;
        field<f32>(b50, 0x18) = flt(y) + 1.0f;
        f32 x8 = sPadMgr2->mRandom.getF32();
        f32 y2 = mPosition.y;
        f32 x9 = x8 * (x2 - x) + x;
        field<f32>(b50, 0x28) = sPadMgr2->mRandom.getF32() * (x3 - z) + z;
        field<f32>(b50, 0x20) = x9;
        field<f32>(b50, 0x24) = y2;
        ((sead::Vector3f*)b50)->setSub(*(sead::Vector3f*)((s32)b50 + 32), *(sead::Vector3f*)((s32)b50 + 0x14));
        f32 x14 = field<f32>(b50, 0x0);
        f32 x15 = field<f32>(b50, 0x8);
        ((sead::Vector3f*)((s32)b50 + 4))->setSub(*(sead::Vector3f*)((s32)b50 + 32), *(sead::Vector3f*)((s32)b50 + 0x14));
        f32 x20 = field<f32>(b50, 0xC);
        f32 x21 = field<f32>(b50, 0x4);
        if (x20 == 0.0f && x21 == 0.0f) {
            v2 = 0;
        } else if (!(x20 >= 0.0f)) {
            if (!(x21 >= 0.0f)) {
                if (!(x20 <= x21)) {
                    v2 = (s32)(s32)0xC0000000 - atanTable(x20 / x21);
                } else {
                    v2 = atanTable(x21 / x20) + (s32)(s32)0x80000000;
                }
            } else if (!(-x20 >= x21)) {
                v2 = atanTable(-x20 / x21) + 0x40000000;
            } else {
                v2 = (s32)(s32)0x80000000 - atanTable(x21 / -x20);
            }
        } else if (!(x21 >= 0.0f)) {
            if (!(x20 >= -x21)) {
                v2 = atanTable(x20 / -x21) + (s32)(s32)0xC0000000;
            } else {
                v2 = -atanTable(-x21 / x20);
            }
        } else if (!(x20 >= x21)) {
            v2 = 0x40000000 - atanTable(x20 / x21);
        } else {
            v2 = atanTable(x21 / x20);
        }
        spawnBomb((sead::Vector3f*)((s32)b50 + 0x14), v2, 3, mId, __builtin_sqrtf(x14 * x14 + x15 * x15));
    }
}

void AreaDropBase::dropApple()
{
    S_004E0CEC_ b38;
    s32 b2c[2];
    f32 x = mPosition.x;
    f32 z = mPosition.z;
    CollisionShape* areaShape = mAreaShape;
    f32 x2 = x;
    f32 x3 = z;
    s32 playerAngle = *sPlayerMgr->mPlayerAngle;
    if (areaShape) {
        f32 x4 = field<f32>(areaShape, 0x58) * 0.5f;
        f32 x5 = field<f32>(areaShape, 0x60) * 0.5f;
        s32 v = (u32)(playerAngle + 0x20000000) >> 0x1E;
        if (v == 0) {
            x3 -= x5;
            x -= x4;
            x2 += x4;
            z = z - (x5 + 1.0f);
        } else if (v == 1) {
            x2 -= x5;
            z -= x5;
            x3 += x5;
            x = x - (x4 + 1.0f);
        } else if (v == 2) {
            z += x5;
            x -= x4;
            x2 += x4;
            x3 = x3 + (x5 + 1.0f);
        } else if (v == 3) {
            z -= x5;
            x3 += x5;
            x += x4;
            x2 = x2 + (x4 + 1.0f);
        }
        sead::Random* random = &sPadMgr->mRandom;
        f32 x6 = random->getF32();
        f32 y = mPosition.y;
        f32 x7 = x6 * (x2 - x) + x;
        (f32&)b38.unk8 = random->getF32() * (x3 - z) + z;
        (f32&)b38.unk0 = x7;
        (f32&)b38.unk4 = y;
        field<s32>(b2c, 0x0) = mId;
        func_004E0CEC((s32)b2c, (S_004E0CEC*)&mPosition, &b38);
    }
}

void AreaDropBase::dropItem(s16 item)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x = mPosition.x;
    f32 z = mPosition.z;
    CollisionShape* areaShape = mAreaShape;
    f32 x2 = x;
    f32 x3 = z;
    s32 playerAngle = *sPlayerMgr->mPlayerAngle;
    if (areaShape) {
        f32 x4 = field<f32>(areaShape, 0x58) * 0.5f;
        f32 x5 = field<f32>(areaShape, 0x60) * 0.5f;
        s32 v = (u32)(playerAngle + 0x20000000) >> 0x1E;
        if (v == 0) {
            x3 -= x5;
            x -= x4;
            x2 += x4;
            z = z - (x5 + 1.0f);
        } else if (v == 1) {
            x2 -= x5;
            z -= x5;
            x3 += x5;
            x = x - (x4 + 1.0f);
        } else if (v == 2) {
            z += x5;
            x -= x4;
            x2 += x4;
            x3 = x3 + (x5 + 1.0f);
        } else if (v == 3) {
            z -= x5;
            x3 += x5;
            x += x4;
            x2 = x2 + (x4 + 1.0f);
        }
        f32 x6 = mPosition.x;
        f32 y = mPosition.y;
        PadMgr* sPadMgr2 = sPadMgr;
        vector2.z = mPosition.z;
        vector2.x = x6;
        vector2.y = y;
        vector2.y = y + 1.0f;
        f32 x7 = sPadMgr2->mRandom.getF32() * (x2 - x) + x;
        f32 x8 = sPadMgr2->mRandom.getF32();
        f32 z2 = vector2.z;
        vector.x = (x7 - vector2.x) * 0.018518519f;
        vector.y = 0.5f;
        vector.z = (x8 * (x3 - z) + z - z2) * 0.018518519f;
        spawnRupee(&vector2, item, 9, &vector, -1);
    }
}

void AreaDropBase::enterEnd()
{
    mIsEnd = true;
}

void AreaDropBase::enterWait()
{
    mIsEnd = false;
}

void AreaDropBase::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void AreaDropBase::executeEnd()
{

}

void AreaDropBase::executeWait()
{
    sead::Vector3f vector2;
    s32 b34;
    sead::Vector3f vector;
    s32 args;
    s32 i;
    f32 x;
    if (!mIsEnd && checkHitInRoom(mAreaShape, NULL, 0x100, NULL, NULL)) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        b34 = 0;
        if (sPlayerMgr2->hasDashedInto(&b34)) {
            makeVector(&vector2, *sPlayerMgr2->mPlayerAngle, 1.0f);
            vector.setSub(mPosition, *sPlayerMgr2->mPlayerPosition);
            if (vector2.x * vector.x + 0.0f * vector.y + vector2.z * vector.z > 0.0f) {
                sead::Random* random = &sPadMgr->mRandom;
                s32 actorId = getActorId();
                if (actorId != cActorId_AreaDropKinStaTree) {
                    s32 actorId2 = getActorId();
                    if (actorId2 != cActorId_AreaDropOnSwitch) {
                        args = mArgs[1];
                        if (args <= 0) {
                            args = 1;
                            i = 0;
                            goto L50;
                        }
                        if (args <= 0x64) goto L4D;
                        args = (s32)random->getU32(args - 0x64) + 1;
                        goto L4D;
                    }
                }
                args = 1;
            L4D:;
                i = 0;
                if (args <= 0) goto L57;
            L50:;
                do {
                    drop();
                    i++;
                } while (args > i);
            L57:;
                s32 actorId3 = getActorId();
                if (actorId3 != cActorId_AreaDropKinStaTree) {
                    if (mFlagNums[0] != 0) setFlag(0, true);
                    ((ActorParam*)&mParamProfile)->markRemoved();
                }
                mStateMachine.change(cState_End);
            }
        }
    }
}

AreaDropBase::AreaDropBase(ActorParam* param)
    : Actor(param)
{
    mStateMachine.mOwner = NULL;
    mAreaShape = createShape(0);
    mDelegate.mOwner = NULL;
    copy<2>(&mDelegate.mFunction, (void*)data_0069435C);
    mIsEnd = false;
    mAreaShape->update();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &AreaDropBase::enterWait, &AreaDropBase::executeWait, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &AreaDropBase::enterEnd, &AreaDropBase::executeEnd, NULL);
    if (!((ActorParam*)&mParamProfile)->isRemoved() && (mFlagNums[0] == 0 || !isFlagOn(0))) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_End);
    }
}

s32 func_004E0CEC(s32 a0, S_004E0CEC* a1, S_004E0CEC_* a2)
{
    s32 actorParam[178];
    f32 x;
    ((ActorParam*)actorParam)->mAngleY = 0;
    ((ActorParam*)actorParam)->mAngleZ = 0;
    ((ActorParam*)actorParam)->mAngleX = 0;
    ((ActorParam*)actorParam)->mPlacementType = 0;
    ((ActorParam*)actorParam)->mParentId = 0;
    field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
    ((ActorParam*)actorParam)->reset();
    ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_ObjAppleRed);
    ((ActorParam*)actorParam)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)actorParam)->mPosition.x = flt(a1->unk0);
    ((ActorParam*)actorParam)->mPosition.y = flt(a1->unk4);
    ((ActorParam*)actorParam)->mPosition.z = flt(a1->unk8);
    ((ActorParam*)actorParam)->mArgs[0] = 1;
    ((ActorParam*)actorParam)->mAngleY = 0;
    ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)actorParam), 0);
    s32 v5 = data_00727880;
    if ((v5 & 1) == 0) {
        v5 = __cxa_guard_acquire((s32*)&data_00727880);
        if (v5 != 0) {
            data_00727884 = (s32)data_006F6410;
            v5 = (s32)&data_00727880;
        }
    }
    if (actorBase) {
        v5 = actorBase->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00727884);
        if (v5 != 0) goto L3B;
    }
    actorBase = NULL;
L3B:;
    if (actorBase) {
        field<s32>(actorBase, 0x504) = a1->unk0;
        field<s32>(actorBase, 0x508) = a1->unk4;
        field<s32>(actorBase, 0x50C) = a1->unk8;
        field<s32>(actorBase, 0x510) = a2->unk0;
        field<s32>(actorBase, 0x514) = a2->unk4;
        field<s32>(actorBase, 0x518) = a2->unk8;
        v5 = func_0066A650((u8*)actorBase + 0x4D4, 4);
    }
    return v5;
}

sead::SafeString* AreaDropBase::getEventPlayerName()
{
    return &sEmptyString;
}
