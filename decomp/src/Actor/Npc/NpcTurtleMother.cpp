#include "Actor/Npc/NpcTurtleMother.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcTurtleMotherPathPoint.hpp"
#include "Actor/Npc/NpcTurtleMotherStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojRaft.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionModelTransform.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

void func_0010BDF0();
extern u8 data_006A0698[];
extern f32 data_006A06A0;
extern f32 data_006A06A4;
extern f32 data_006A06A8;
extern s32 data_006A06AC;
extern s32 data_006A06B0;
extern s32 data_006A06B4;
extern f32 data_006A06B8;
extern f32 data_006A06BC;
extern f32 data_006A06C0;
extern f32 data_006A06C4;
extern f32 data_006A06C8;
extern f32 data_006A06CC;
extern f32 data_006A06D0;
extern f32 data_006A06D4;
extern f32 data_006A06D8;
extern f32 data_006A06DC;
extern f32 data_006A06E0;
extern f32 data_006A06E4;
extern f32 data_006A06E8;
extern f32 data_006A06EC;
extern f32 data_006A06F0;
extern f32 data_006A06F4;
extern f32 data_006A06F8;
extern f32 data_006A06FC;
extern f32 data_006A0700;
extern f32 data_006A0704;
extern f32 data_006A0708;
extern f32 data_006A070C;
extern f32 data_006A0710;
extern f32 data_006A0714;
extern f32 data_006A0718;
extern f32 data_006A071C;
extern f32 data_006A0720;
extern f32 data_006A0724;
extern f32 data_006A0728;
extern f32 data_006A072C;
extern f32 data_006A0730;
extern f32 data_006A0734;
extern f32 data_006A0738;
extern f32 data_006A073C;
extern f32 data_006A0740;
extern s32 data_006A0744;
extern f32 data_006A0748;
extern f32 data_006A074C;
extern f32 data_006A0750;
extern f32 data_006A0754;
extern u8 data_006A0758[];
extern u8 data_006DD280[];
extern u8 data_006DD338[];
extern u8 data_006F7C98[];

bool NpcTurtleMother::updateTalkAction(s32 action)
{
    s32 isHandled;
    if (action == 0) {
        if (!mIsDocked) {
            if ((u8)mStateMachine.mState == cState_TurtleDocking) {
                isHandled = 0;
                return isHandled;
            }
            changeState(6, 0);
            return false;
        }
        mIsDocked = false;
    } else if (action == 1) {
        mWaitAnim = 3;
        playAnim(3, -1);
        mFirstState = 9;
        changeState(9, 0);
    }
    isHandled = 1;
    return isHandled;
}

void NpcTurtleMother::updateNpc()
{
    s32 otherId;
    sead::Matrix33f rotation;
    mViewDistanceSq = -1.0f;
    mStateMachine.execute();
    if (!mHasAllChildren && sEventMgr->isFlagOn(0x283) && sEventMgr->isFlagOn(0x284) && sEventMgr->isFlagOn(0x285)) {
        mHasAllChildren = true;
        mIsFamilyTalkPending = true;
        mWaitBody->mIsEnabled = false;
        mRideBody->mIsEnabled = true;
        requestTalk();
        mFirstState = 9;
    }
    copyRotation(&rotation, &mModel->mViewMatrix);
    CollisionBody* waitBody = mWaitBody;
    if (waitBody) {
        waitBody->mModel->setRotation(&rotation);
        mWaitBody->mModel->setPosition(&mPosition);
        mWaitBody->update();
    }
    CollisionBody* rideBody = mRideBody;
    if (rideBody) {
        rideBody->mModel->setRotation(&rotation);
        mRideBody->mModel->setPosition(&mPosition);
        mRideBody->update();
    }
    updateModel();
    if (mRideHit->mKindMask != 0) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            getMove((sead::Vector3f*)&rotation, sPlayerMgr2->mPlayerPosition);
            otherId = 0;
            sPlayerMgr->addCarryMove((sead::Vector3f*)&rotation, &otherId);
        }
    }
    mRideHit->reset();
}

// Where a child sits on its back: 0 the bullied one, 1 the one in the wall, 2 the one that lay on its back.
void NpcTurtleMother::getChildPosition(sead::Vector3f* position, s32* angle, s32 child)
{
    sead::Matrix34f jointMatrix;
    f32 x;
    s32 joint = child == 0 ? mTurtleSJoint : (child == 1 ? mTurtleMJoint : mTurtleLJoint);
    nn::math::MTX34Copy(&jointMatrix, &mModel->mSkeletonState->mMatrices[joint]);
    f32 jointY = jointMatrix.m[1][3];
    f32 jointZ = jointMatrix.m[2][3];
    position->x = jointMatrix.m[0][3];
    position->y = jointY;
    position->z = jointZ;
    *angle = mAngle;
}

void NpcTurtleMother::moveAlongPath(s32 index, NpcTurtleMotherPathPoint* out, f32 rate, f32 distance)
{
    NpcTurtleMother* self = this;
    sead::Vector3f position;
    sead::Vector3f endPart;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f startPart;
    f32 x16;
    f32 x17;
    f32 x3;
    f32 x4;
    s32 nextPoint;
    sead::Vector3f* vector3f2;
    s32 point;
    NpcTurtleMother* mother;
    NpcTurtleMotherPathPoint* result;
    f32 length;
    for (;;) {
        point = index;
        mother = self;
        result = out;
        f32 x = x16;
        f32 x2 = x17;
        x3 = rate;
        x4 = distance;
        nextPoint = (point + 1) % self->mLakePointNum;
        sead::Vector3f* vector3f = &mother->mLakePoints[0];
        vector3f2 = &mother->mLakePoints[point];
        if ((u32)point < 0x50) vector3f = vector3f2;
        sead::Vector3f* nextPosition = &mother->mLakePoints[safeIndex(nextPoint, 0x50)];
        f32 x5 = vector3f->x - nextPosition->x;
        f32 x6 = vector3f->z - nextPosition->z;
        length = __builtin_sqrtf(x5 * x5 + x6 * x6);
        distance = x4 - length * (1.0f - x3);
        if (!(distance > 0.0f)) break;
        out = result;
        x16 = x;
        x17 = x2;
        index = nextPoint;
        self = mother;
        rate = 0.0f;
    }
    sead::Vector3f* startPosition = &mother->mLakePoints[0];
    result->mIndex = point;
    if ((u32)point < 0x50) startPosition = vector3f2;
    f32 newRate = x4 / length + x3;
    result->mRate = newRate;
    startPart.setMul(*startPosition, 1.0f - newRate);
    vector2 = startPart;
    endPart.setMul(mother->mLakePoints[safeIndex(nextPoint, 0x50)], newRate);
    vector = endPart;
    position.setAdd(vector2, vector);
    result->mPosition = position;
}

void NpcTurtleMother::onTouch(s32* actorId, bool isTouching)
{
    PlayerMgr* playerMgr = sPlayerMgr;
    if (playerMgr) {
        s32 playerId = playerMgr->getPlayerId();
        if (*actorId == playerId) {
            HitInfo* rideHit = mRideHit;
            rideHit->mKindMask |= 0x20000;
        }
    }
}

void NpcTurtleMother::executeEventEnd()
{

}

void NpcTurtleMother::executeCheckPlayer()
{
    sead::Vector3f offset;
    getPlayerOffset(&offset);
    f32 offsetX = offset.x;
    f32 offsetZ = offset.z;
    if (offsetX * offsetX + offsetZ * offsetZ >= 9.0f) return;
    requestTalk();
}

void NpcTurtleMother::executeDockingWait()
{

}

void NpcTurtleMother::executeWalkingLake()
{
    sead::Vector3f move;
    sead::Vector3f average;
    sead::Vector3f sum3;
    sead::Vector3f sum2;
    sead::Vector3f vector3;
    NpcTurtleMotherPathPoint next;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    NpcTurtleMotherPathPoint ahead;
    sead::Vector3f sum;
    sead::Vector3f prevPosition;
    NpcTurtleMotherPathPoint farAhead;
    f32 x;
    s32 angle;
    moveAlongPath(mPathPoint.mIndex, &next, mPathPoint.mRate, 0.025f);
    moveAlongPath(mPathPoint.mIndex, &ahead, mPathPoint.mRate, 0.4f);
    moveAlongPath(ahead.mIndex, &farAhead, ahead.mRate, 0.025f);
    prevPosition = mPosition;
    sum.setAdd(mPathPoint.mPosition, *(sead::Vector3f*)&next);
    vector3 = sum;
    sum2.setAdd(vector3, *(sead::Vector3f*)&ahead);
    vector = sum2;
    sum3.setAdd(vector, *(sead::Vector3f*)&farAhead);
    vector2 = sum3;
    average.setDiv(vector2, 4.0f);
    mPosition = average;
    mPathPoint.mPosition = next.mPosition;
    mPathPoint.mIndex = next.mIndex;
    mPathPoint.mRate = next.mRate;
    move.setSub(mPosition, prevPosition);
    f32 moveZ = move.z;
    f32 moveX = move.x;
    f32 y = move.y;
    vector3.x = moveX;
    vector3.y = y;
    vector3.z = moveZ;
    if (moveZ == 0.0f && moveX == 0.0f) {
        angle = 0;
    } else if (!(moveZ >= 0.0f)) {
        if (!(moveX >= 0.0f)) {
            if (!(moveZ <= moveX)) {
                angle = (s32)(s32)0xC0000000 - atanTable(moveZ / moveX);
            } else {
                angle = atanTable(moveX / moveZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-moveZ >= moveX)) {
            angle = atanTable(-moveZ / moveX) + 0x40000000;
        } else {
            angle = (s32)(s32)0x80000000 - atanTable(moveX / -moveZ);
        }
    } else if (!(moveX >= 0.0f)) {
        if (!(moveZ >= -moveX)) {
            angle = atanTable(moveZ / -moveX) + (s32)(s32)0xC0000000;
        } else {
            angle = -atanTable(-moveX / moveZ);
        }
    } else if (!(moveZ >= moveX)) {
        angle = 0x40000000 - atanTable(moveZ / moveX);
    } else {
        angle = atanTable(moveX / moveZ);
    }
    mAngle = angle;
    approach(&mMoveAngle, angle, 0.02f);
    mAngle = mMoveAngle;
}

void NpcTurtleMother::enterEventEnd()
{

}

void NpcTurtleMother::onEventCalc(Event* event)
{
    if (!mIsFamilyTalkPending) {
        TalkActor::onEventCalc(event);
        return;
    }
    if (mIsTalkRequested && startTalk(&sNpcTurtleMotherFamilyTalkLabel)) {
        mIsTalkRequested = false;
        mIsFamilyTalkPending = false;
    }
}

void NpcTurtleMother::executeTurtleDocking()
{
    if (isAnimEnd()) {
        playSE(sead::SafeString("SE_TurtleMother_DOCKING_FINISH"), NULL);
        playAnim(5, -1);
        changeState(7, 0);
        mIsDocked = true;
    }
}

void NpcTurtleMother::enterCheckPlayer()
{
    playAnim(0, -1);
}

void NpcTurtleMother::enterDockingWait()
{

}

void NpcTurtleMother::enterWalkingLake()
{
    f32 x;
    mWaitAnim = 3;
    playAnim(3, -1);
    mPathPoint.mPosition.x = 0.0f;
    mPathPoint.mPosition.y = 0.0f;
    mPathPoint.mPosition.z = 0.0f;
    mPathPoint.mIndex = 0;
    mPathPoint.mRate = 0.0f;
    moveAlongPath(0, &mPathPoint, 0.0f, 0.025f);
}

void NpcTurtleMother::enterTurtleDocking()
{
    playSE(sead::SafeString("SE_TurtleMother_DOCKING_START"), NULL);
    playAnim(4, -1);
    mIsDocking = true;
}

void NpcTurtleMother::executeReCheckPlayerCancel()
{
    sead::Vector3f offset;
    getPlayerOffset(&offset);
    f32 offsetX = offset.x;
    f32 offsetZ = offset.z;
    if (offsetX * offsetX + offsetZ * offsetZ > 12.959999f) {
        s8 state = mStateMachine.mState;
        if (state != -1) {
            StateMachine<NpcTurtleMother>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state * 8) == 0) {
                s32 v = field<s32>(exit, state * 8 + 0x4);
                if ((v & 1) == 0 || v == 0) goto L28;
            }
            (mStateMachine.mOwner->*exit[state])(5);
        }
    L28:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 state2 = (u8)mStateMachine.mState;
        mStateMachine.mState = 5;
        mStateMachine.mTimer = 0;
        mStateMachine.mPrevState = state2;
        if (events) {
            const char* p = ((u32)field<s32>(this, 0x968) > 5 ? (sead::SafeString*)(field<s32>(this, 0x96C) + 0xB4) : (sead::SafeString*)field<s32>(this, 0x96C))->cstr();
            mStateMachine.mEvents->start(p);
        }
        s8 state3 = mStateMachine.mState;
        StateMachine<NpcTurtleMother>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, state3 * 8) == 0) {
            s32 v6 = field<s32>(enter, state3 * 8 + 0x4);
            if ((v6 & 1) == 0 || v6 == 0) return;
        }
        (mStateMachine.mOwner->*enter[state3])();
    }
}

void NpcTurtleMother::enterReCheckPlayerCancel()
{

}

void NpcTurtleMother::onSpeakStart()
{
    NpcTurtleMotherStateBase::onSpeakStart();
    mSpeakPosition = mPosition;
    mSpeakPosition.y += mHeadHeight;
    unk9AE = 0;
}

s32 func_002CC800(NpcTurtleMotherStateBase* a0, ActorParam* a1)
{
    s32 b124[62];
    field<s32>(b124, 0xE4) = 0;
    field<s32>(b124, 0xE8) = 0;
    field<s32>(b124, 0xEC) = 0;
    field<u8>(b124, 0xF0) = 0;
    field<u8>(b124, 0xF1) = 1;
    new (a0) NpcTurtleMotherStateBase(a1, 0, -1, (NpcModelInfo*)((s32)b124 + 0xE4));
    field<s32>(a0, 0x0) = (s32)data_006DD280;
    field<s32>(a0, 0x320) = (s32)data_006DD338;
    field<s32>(a0, 0x98C) = 0;
    field<s32>(a0, 0x990) = 0;
    field<f32>(a0, 0x998) = 0.0f;
    field<f32>(a0, 0x99C) = 0.0f;
    field<f32>(a0, 0x9A0) = 0.0f;
    field<s32>(b124, 0xE0) = (s32)&a0->mSubModel2Joint;
    field<f32>(a0, 0x9A4) = 1.0f;
    field<u16>(a0, 0x9A8) = 0;
    field<u16>(a0, 0x9AA) = 0;
    field<u16>(a0, 0x9AC) = 0;
    field<u16>(a0, 0x9AE) = 0;
    field<u8>(a0, 0x9B0) = 0;
    field<u8>(a0, 0x9B1) = 0;
    field<s32>(a0, 0x9B4) = 0;
    field<s32>(a0, 0x9B8) = 0;
    void* p = operator new(0x48);
    if (p) new (p) HitInfo();
    field<s32>(a0, 0x9BC) = (s32)p;
    copy<2>((u8*)a0 + 0x9C8, (void*)data_006A0698);
    field<s32>(a0, 0x9C0) = (s32)data_006F7C98;
    field<s32>(a0, 0x9C4) = (s32)a0;
    field<s32>(b124, 0xBC) = (s32)&a0->mEventReceiver.mList;
    field<u8>(a0, 0x9D0) = 0;
    field<u8>(a0, 0x9D1) = 0;
    field<u8>(a0, 0x9D2) = 0;
    field<s32>(a0, 0x9D4) = 0;
    field<s32>(a0, 0x9D8) = 0;
    field<s32>(a0, 0x9DC) = 0;
    field<s32>(a0, 0x9E0) = a0->mAngle;
    field<s32>(a0, 0xDA4) = 0;
    bool v2 = sEventMgr->isFlagOn(0x283);
    if (v2 && sEventMgr->isFlagOn(0x284) && sEventMgr->isFlagOn(0x285)) field<u8>(a0, 0x9B1) = 1;
    a0->initAnim(6, 0, "\203\136\201\133\203\147\203\213\203\175\203\125\201\133" /* タートルマザー */, &sNpcTurtleMotherAnimTable[0]);
    if (a1->mRails[0] >= 0 && a1->mRails[1] >= 0) {
        sead::PtrArrayImpl* rails = sMapMgr->getRails();
        s32 rails2 = a1->mRails[0];
        s32 i = 0;
        void* p2 = (u32)rails->mPtrNum > (u32)rails2 ? rails->mPtrs[rails2] : NULL;
        s32 v6 = field<s32>(p2, 0x28);
        s32 v7 = v6 + (field<s32>(p2, 0x20) << 2);
        while (v6 != v7) {
            s32 v8 = field<s32>(v6, 0x0);
            s32 v9 = i;
            v6 += 4;
            f32 x9 = field<f32>(v8, 0x18);
            f32 x10 = field<f32>(v8, 0x1C);
            f32 x11 = field<f32>(v8, 0x20);
            if ((u32)v9 < 0x50) v8 = i * 3;
            i++;
            s32 v10 = (s32)((u8*)a0 + ((u32)v9 < 0x50 ? v8 : 0) * 4 + 0x9E4);
            field<f32>(v10, 0x0) = x9;
            field<f32>(v10, 0x4) = x10;
            field<f32>(v10, 0x8) = x11;
        }
        field<s32>(a0, 0xDA4) = i;
    }
    field<f32>(a0, 0xDA8) = 0.0f;
    field<f32>(a0, 0xDAC) = 0.0f;
    field<f32>(a0, 0xDB0) = 0.0f;
    field<s32>(a0, 0xDB4) = 0;
    field<f32>(a0, 0xDB8) = 0.0f;
    a0->mStateMachine.mStateNum = 0xB;
    a0->mStateMachine.mOwner = (NpcTurtleMother*)a0;
    void* p3 = operator new[](0xB0);
    a0->mStateMachine.mEnter = (StateMachine<NpcTurtleMother>::Enter*)p3;
    a0->mStateMachine.mExecute = (StateMachine<NpcTurtleMother>::Execute*)((u8*)p3 + a0->mStateMachine.mStateNum * 8);
    s32 v12 = (s32)((u8*)p3 + -0x8);
    s32 j = 0xB;
    do {
        s32 v13 = v12 + 8;
        v12 += 16;
        j--;
        copy<2>((void*)v13, (void*)data_006A0758);
        copy<2>((void*)v12, (void*)data_006A0758);
    } while (j != 0);
    u8 stateNum = a0->mStateMachine.mStateNum;
    void* p4 = operator new[](stateNum << 3);
    a0->mStateMachine.mExit = (StateMachine<NpcTurtleMother>::Exit*)p4;
    if (stateNum > 0) {
        s32 v15 = (s32)((u8*)p4 + -0x8);
        if ((stateNum & 1) != 0) {
            s32 v16 = data_006A06B4;
            field<s32>(v15, 0x8) = data_006A06B0;
            v15 += 8;
            field<s32>(v15, 0x4) = v16;
        }
        s32 v17 = stateNum >> 1;
        if (v17 != 0) {
            do {
                s32 v18 = v15 + 8;
                v15 += 16;
                v17--;
                copy<2>((void*)v18, (void*)&data_006A06B0);
                copy<2>((void*)v15, (void*)&data_006A06B0);
            } while (v17 != 0);
        }
    }
    if (0xB > 0) {
        void* p5 = operator new[](0x194, NULL, 4);
        if (p5) {
            field<s32>(p5, 0x0) = 0x24;
            field<s32>(p5, 0x4) = 0xB;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p5 + 0x8, (void*)&func_0010BDF0, 0x24, 0xB);
            p5 = (u8*)p5 + 0x8;
        }
        if (p5) {
            field<s32>(a0, 0x968) = 0xB;
            field<s32>(a0, 0x96C) = (s32)p5;
        }
    }
    a0->mEventPlayer.mStateMachine = (StateMachineBase*)&a0->mStateMachine;
    field<u16>(field<s32>(b124, 0xBC), 0x5A) = 0xB;
    ((StateMachineBase*)&a0->mStateMachine)->setName(0, "cState_Wait");
    StateMachine<NpcTurtleMother>::Enter* enter = a0->mStateMachine.mEnter;
    s32 v23 = data_006A06AC;
    f32 x32 = data_006A06A8;
    f32 x33 = data_006A06A4;
    f32 x34 = (f32&)data_006A06B0;
    f32 x35 = (f32&)data_006A06B4;
    field<f32>(enter, 0x0) = data_006A06A0;
    field<f32>(enter, 0x4) = x33;
    StateMachine<NpcTurtleMother>::Execute* execute = a0->mStateMachine.mExecute;
    field<f32>(execute, 0x0) = x32;
    field<s32>(execute, 0x4) = v23;
    StateMachine<NpcTurtleMother>::Exit* exit = a0->mStateMachine.mExit;
    field<f32>(exit, 0x0) = x34;
    field<f32>(exit, 0x4) = x35;
    ((StateMachineBase*)&a0->mStateMachine)->setName(1, "cState_Walk");
    StateMachine<NpcTurtleMother>::Enter* enter2 = a0->mStateMachine.mEnter;
    f32 x40 = data_006A06BC;
    f32 x41 = data_006A06C0;
    f32 x42 = data_006A06C4;
    field<f32>(enter2, 0x8) = data_006A06B8;
    field<f32>(enter2, 0xC) = x40;
    StateMachine<NpcTurtleMother>::Execute* execute2 = a0->mStateMachine.mExecute;
    field<f32>(execute2, 0x8) = x41;
    field<f32>(execute2, 0xC) = x42;
    StateMachine<NpcTurtleMother>::Exit* exit2 = a0->mStateMachine.mExit;
    field<f32>(exit2, 0x8) = x34;
    field<f32>(exit2, 0xC) = x35;
    ((StateMachineBase*)&a0->mStateMachine)->setName(2, "cState_Event");
    StateMachine<NpcTurtleMother>::Enter* enter3 = a0->mStateMachine.mEnter;
    f32 x47 = data_006A06CC;
    f32 x48 = data_006A06D0;
    f32 x49 = data_006A06D4;
    field<f32>(enter3, 0x10) = data_006A06C8;
    field<f32>(enter3, 0x14) = x47;
    StateMachine<NpcTurtleMother>::Execute* execute3 = a0->mStateMachine.mExecute;
    field<f32>(execute3, 0x10) = x48;
    field<f32>(execute3, 0x14) = x49;
    StateMachine<NpcTurtleMother>::Exit* exit3 = a0->mStateMachine.mExit;
    field<f32>(exit3, 0x10) = x34;
    field<f32>(exit3, 0x14) = x35;
    ((StateMachineBase*)&a0->mStateMachine)->setName(8, "cState_EventEnd");
    StateMachine<NpcTurtleMother>::Enter* enter4 = a0->mStateMachine.mEnter;
    f32 x54 = data_006A06DC;
    f32 x55 = data_006A06E0;
    f32 x56 = data_006A06E4;
    f32 x57 = data_006A06E8;
    f32 x58 = data_006A06EC;
    field<f32>(enter4, 0x40) = data_006A06D8;
    field<f32>(enter4, 0x44) = x54;
    StateMachine<NpcTurtleMother>::Execute* execute4 = a0->mStateMachine.mExecute;
    field<f32>(execute4, 0x40) = x55;
    field<f32>(execute4, 0x44) = x56;
    StateMachine<NpcTurtleMother>::Exit* exit4 = a0->mStateMachine.mExit;
    field<f32>(exit4, 0x40) = x57;
    field<f32>(exit4, 0x44) = x58;
    ((StateMachineBase*)&a0->mStateMachine)->setName(4, "cState_Hide");
    StateMachine<NpcTurtleMother>::Enter* enter5 = a0->mStateMachine.mEnter;
    f32 x63 = data_006A06F4;
    f32 x64 = data_006A06F8;
    f32 x65 = data_006A06FC;
    f32 x66 = data_006A0700;
    f32 x67 = data_006A0704;
    field<f32>(enter5, 0x20) = data_006A06F0;
    field<f32>(enter5, 0x24) = x63;
    StateMachine<NpcTurtleMother>::Execute* execute5 = a0->mStateMachine.mExecute;
    field<f32>(execute5, 0x20) = x64;
    field<f32>(execute5, 0x24) = x65;
    StateMachine<NpcTurtleMother>::Exit* exit5 = a0->mStateMachine.mExit;
    field<f32>(exit5, 0x20) = x66;
    field<f32>(exit5, 0x24) = x67;
    ((StateMachineBase*)&a0->mStateMachine)->setName(5, "cState_CheckPlayer");
    StateMachine<NpcTurtleMother>::Enter* enter6 = a0->mStateMachine.mEnter;
    f32 x72 = data_006A0710;
    f32 x73 = data_006A0714;
    f32 x74 = data_006A070C;
    f32 x75 = (f32&)data_006A06B0;
    f32 x76 = (f32&)data_006A06B4;
    field<f32>(enter6, 0x28) = data_006A0708;
    field<f32>(enter6, 0x2C) = x74;
    StateMachine<NpcTurtleMother>::Execute* execute6 = a0->mStateMachine.mExecute;
    field<f32>(execute6, 0x28) = x72;
    field<f32>(execute6, 0x2C) = x73;
    StateMachine<NpcTurtleMother>::Exit* exit6 = a0->mStateMachine.mExit;
    field<f32>(exit6, 0x28) = x75;
    field<f32>(exit6, 0x2C) = x76;
    ((StateMachineBase*)&a0->mStateMachine)->setName(6, "cState_TurtleDocking");
    StateMachine<NpcTurtleMother>::Enter* enter7 = a0->mStateMachine.mEnter;
    f32 x81 = data_006A071C;
    f32 x82 = data_006A0720;
    f32 x83 = data_006A0724;
    field<f32>(enter7, 0x30) = data_006A0718;
    field<f32>(enter7, 0x34) = x81;
    StateMachine<NpcTurtleMother>::Execute* execute7 = a0->mStateMachine.mExecute;
    field<f32>(execute7, 0x30) = x82;
    field<f32>(execute7, 0x34) = x83;
    StateMachine<NpcTurtleMother>::Exit* exit7 = a0->mStateMachine.mExit;
    field<f32>(exit7, 0x30) = x75;
    field<f32>(exit7, 0x34) = x76;
    ((StateMachineBase*)&a0->mStateMachine)->setName(7, "cState_DockingWait");
    StateMachine<NpcTurtleMother>::Enter* enter8 = a0->mStateMachine.mEnter;
    f32 x88 = data_006A072C;
    f32 x89 = data_006A0730;
    f32 x90 = data_006A0734;
    field<f32>(enter8, 0x38) = data_006A0728;
    field<f32>(enter8, 0x3C) = x88;
    StateMachine<NpcTurtleMother>::Execute* execute8 = a0->mStateMachine.mExecute;
    field<f32>(execute8, 0x38) = x89;
    field<f32>(execute8, 0x3C) = x90;
    StateMachine<NpcTurtleMother>::Exit* exit8 = a0->mStateMachine.mExit;
    field<f32>(exit8, 0x38) = x75;
    field<f32>(exit8, 0x3C) = x76;
    ((StateMachineBase*)&a0->mStateMachine)->setName(8, "cState_EventEnd");
    StateMachine<NpcTurtleMother>::Enter* enter9 = a0->mStateMachine.mEnter;
    f32 x95 = data_006A06DC;
    f32 x96 = data_006A06E0;
    f32 x97 = data_006A06E4;
    field<f32>(enter9, 0x40) = data_006A06D8;
    field<f32>(enter9, 0x44) = x95;
    StateMachine<NpcTurtleMother>::Execute* execute9 = a0->mStateMachine.mExecute;
    field<f32>(execute9, 0x40) = x96;
    field<f32>(execute9, 0x44) = x97;
    StateMachine<NpcTurtleMother>::Exit* exit9 = a0->mStateMachine.mExit;
    field<f32>(exit9, 0x40) = x75;
    field<f32>(exit9, 0x44) = x76;
    ((StateMachineBase*)&a0->mStateMachine)->setName(9, "cState_WalkingLake");
    StateMachine<NpcTurtleMother>::Enter* enter10 = a0->mStateMachine.mEnter;
    f32 x102 = data_006A073C;
    f32 x103 = data_006A0740;
    s32 v42 = data_006A0744;
    field<f32>(enter10, 0x48) = data_006A0738;
    field<f32>(enter10, 0x4C) = x102;
    StateMachine<NpcTurtleMother>::Execute* execute10 = a0->mStateMachine.mExecute;
    field<f32>(execute10, 0x48) = x103;
    field<s32>(execute10, 0x4C) = v42;
    StateMachine<NpcTurtleMother>::Exit* exit10 = a0->mStateMachine.mExit;
    field<f32>(exit10, 0x48) = x75;
    field<f32>(exit10, 0x4C) = x76;
    ((StateMachineBase*)&a0->mStateMachine)->setName(0xA, "cState_ReCheckPlayerCancel");
    StateMachine<NpcTurtleMother>::Enter* enter11 = a0->mStateMachine.mEnter;
    f32 x108 = data_006A074C;
    f32 x109 = data_006A0750;
    f32 x110 = data_006A0754;
    field<f32>(enter11, 0x50) = data_006A0748;
    field<f32>(enter11, 0x54) = x108;
    StateMachine<NpcTurtleMother>::Execute* execute11 = a0->mStateMachine.mExecute;
    field<f32>(execute11, 0x50) = x109;
    field<f32>(execute11, 0x54) = x110;
    StateMachine<NpcTurtleMother>::Exit* exit11 = a0->mStateMachine.mExit;
    field<f32>(exit11, 0x50) = x75;
    field<f32>(exit11, 0x54) = x76;
    a0->mNpcFlags |= 16;
    void* p7 = operator new(0x48);
    if (p7) new (p7) CollisionBody();
    field<s32>(a0, 0x9B4) = (s32)p7;
    field<s32>(b124, 0x68) = (s32)b124 + 0x70;
    field<s32>(b124, 0x6C) = 64;
    field<u8>(b124, 0xAF) = 0;
    field<u8>(b124, 0x70) = 0;
    field<s32>(b124, 0x64) = (s32)data_006F6FE8;
    ((sead::BufferedSafeString*)((s32)b124 + 0x64))->formatV("Actor/TurtleMother_0.kcl", args_at(b124));
    ((CollisionBody*)field<s32>(a0, 0x9B4))->loadModel(*(sead::SafeString*)((s32)b124 + 0x64));
    field<s32>(b124, 0xD4) = a0->mId;
    ((CollisionBody*)field<s32>(a0, 0x9B4))->setOwner((s32*)((s32)b124 + 0xD4));
    field<u16>(field<s32>(a0, 0x9B4), 0x2C) = (u16)a0->mRoom;
    sCollisionMgr->addBody((CollisionBody*)field<s32>(a0, 0x9B4), 3);
    void* p8 = operator new(0x48);
    if (p8) new (p8) CollisionBody();
    field<s32>(a0, 0x9B8) = (s32)p8;
    field<s32>(b124, 0x0) = (s32)"Actor/TurtleMother_1.kcl";
    field<s32>(b124, 0x14) = (s32)b124 + 0x1C;
    field<s32>(b124, 0x18) = 64;
    field<u8>(b124, 0x5B) = 0;
    const char* p9 = (const char*)field<s32>(b124, 0x0);
    field<u8>(b124, 0x1C) = 0;
    field<s32>(b124, 0x10) = (s32)data_006F6FE8;
    ((sead::BufferedSafeString*)((s32)b124 + 16))->formatV(p9, args_at((s32)b124 + 4));
    ((CollisionBody*)field<s32>(a0, 0x9B8))->loadModel(*(sead::SafeString*)((s32)b124 + 16));
    field<s32>(b124, 0xD4) = a0->mId;
    ((CollisionBody*)field<s32>(a0, 0x9B8))->setOwner((s32*)((s32)b124 + 0xD4));
    field<u16>(field<s32>(a0, 0x9B8), 0x2C) = (u16)a0->mRoom;
    sCollisionMgr->addBody((CollisionBody*)field<s32>(a0, 0x9B8), 3);
    field<s32>(field<s32>(a0, 0x9B8), 0x28) = (s32)((u8*)a0 + 0x9C0);
    copyRotation((sead::Matrix33f*)((s32)b124 + 0xB0), &a0->mModel->mViewMatrix);
    s32 v64 = field<s32>(a0, 0x9B4);
    if (v64 != 0) {
        ((CollisionModel*)field<s32>(v64, 0x14))->setRotation((sead::Matrix33f*)((s32)b124 + 0xB0));
        ((CollisionModel*)field<s32>(field<s32>(a0, 0x9B4), 0x14))->setPosition(&a0->mPosition);
        ((CollisionBody*)field<s32>(a0, 0x9B4))->update();
    }
    s32 v71 = field<s32>(a0, 0x9B8);
    if (v71 != 0) {
        ((CollisionModel*)field<s32>(v71, 0x14))->setRotation((sead::Matrix33f*)((s32)b124 + 0xB0));
        ((CollisionModel*)field<s32>(field<s32>(a0, 0x9B8), 0x14))->setPosition(&a0->mPosition);
        ((CollisionBody*)field<s32>(a0, 0x9B8))->update();
    }
    a0->disableCollision();
    a0->mNpcFlags &= ~8;
    if (field<u8>(field<s32>(b124, 0xE0), 0xB1) == 0) {
        a0->mFirstState = 0xA;
        a0->mMoveKind = cNpcMoveKind_Stand;
        a0->changeState(5, 0);
        field<u8>(field<s32>(a0, 0x9B4), 0x44) = 1;
        field<u8>(field<s32>(a0, 0x9B8), 0x44) = 0;
    } else {
        a0->mWaitAnim = 3;
        a0->NpcBase::playAnim(3, 0);
        a0->changeState(9, 0);
        a0->mFirstState = 9;
        field<u8>(field<s32>(a0, 0x9B4), 0x44) = 0;
        field<u8>(field<s32>(a0, 0x9B8), 0x44) = 1;
        field<u8>(a0, 0x9D2) = 1;
    }
    ActorModel* model = a0->mModel;
    model->setPriority(0x24);
    a0->setParam(&sNpcTurtleMotherParam);
    a0->updateModel();
    a0->mNpcFlags |= 0x2C40;
    a0->mViewDistanceSq = -1.0f;
    field<s32>(a0, 0x9D4) = a0->mModel->findJoint("TurtleL");
    field<s32>(a0, 0x9D8) = a0->mModel->findJoint("TurtleM");
    field<s32>(a0, 0x9DC) = a0->mModel->findJoint("TurtleS");
    a0->mMoveKind = cNpcMoveKind_Stand;
    return (s32)a0;
}

NpcTurtleMother::~NpcTurtleMother()
{

}

// From the player to a point in front of her head.
sead::Vector3f* NpcTurtleMother::getPlayerOffset(sead::Vector3f* out)
{
    sead::Vector3f playerPosition;
    sead::Matrix34f headMatrix;
    sead::Vector3f direction;
    f32 x;
    playerPosition = *sPlayerMgr->mPlayerPosition;
    s32 headJoint = mHeadJoint;
    nn::math::MTX34Copy(&headMatrix, &mModel->mSkeletonState->mMatrices[headJoint]);
    out->x = headMatrix.m[0][3];
    out->y = headMatrix.m[1][3];
    out->z = headMatrix.m[2][3];
    makeVector(&direction, mAngle, 1.0f);
    direction.y = 0.0f;
    out->setAdd(*out, direction);
    out->setSub(*out, playerPosition);
    return out;
}

bool NpcTurtleMother::updateWait(bool looksAtPlayer)
{
    if (looksAtPlayer) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return true;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return true;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 v10 = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)v10 >> 16;
                    if ((s32)((u32)v10 >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcTurtleMother::enterWait()
{
    s32 waitFrames;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        waitFrames = 0;
    } else {
        waitFrames = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = waitFrames;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcTurtleMother::executeWait()
{
    updateWait(true);
}
