#include "Actor/Boss/BlackShueyesBallGroup.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/Boss/BlackShueyesFormationState.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

extern u8 data_006E36C8[];

void EnemyBlackShueyes::exitAttackSt(s32 nextState)
{
    if (nextState == 0xB) return;
    mMainBalls.cancelAttack();
    mSubBalls.cancelAttack();
}

void BlackShueyesBallGroup::cancelAttack()
{
    EnemyBlackShueyes* owner = mOwner;
    switch (mFormation.mState - 5) {
    case 0: case 1:
        mFormation.mIsCanceled = true;
        mFormation.changeState(cBlackShueyesFormationState_TriangleAttackReturn, owner);
        return;
    case 4: case 5: case 6:
        mFormation.mIsCanceled = true;
        mFormation.changeState(cBlackShueyesFormationState_BackToRing, owner);
        return;
    case 2: case 3: default:
        return;
    }
}

void BlackShueyesBallGroup::startTriangleAttack()
{
    s32 filter[2];
    sead::Vector3f point;
    ActorBase** p3;
    calcTrianglePoint(&point);
    field<s32>(filter, 0x0) = (s32)data_006E36C8;
    field<s32>(filter, 0x4) = (s32)this;
    ActorTable* actorTable = &sActorMgr->mTable;
    ActorBase** p = actorTable->findNextIf(filter, actorTable->mActors);
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (p != end) {
        do {
            ActorBase* p2 = *p;
            if (p2) ((ObjFirePillar*)p2)->startFadeout();
            p3 = sActorMgr->mTable.findNextIf(filter, &p[1]);
            p = p3;
        } while (p3 != end);
    }
    mTriangleCollider->mIsEnabled = true;
    CollisionShape* triangleShape = mTriangleShape;
    triangleShape->mFlags |= 0x8000;
    CollisionShape* triangleShape2 = mTriangleShape;
    triangleShape2->mPosition = point;
    mTriangleShape->update();
}

void BlackShueyesBallGroup::calcTrianglePoint(sead::Vector3f* outPoint)
{
    s32 ba8[31];
    f32 x;
    s32 y;
    f32 z;
    outPoint->x = 0.0f;
    outPoint->y = 0.0f;
    outPoint->z = 0.0f;
    field<s32>(ba8, 0x6C) = (s32)sPlayerMgr->mPlayerPosition;
    __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)ba8 + 0x24), (void*)&constructVector3f, 0xC, 3);
    __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)ba8 + 0x48), (void*)&constructVector3f, 0xC, 3);
    for (s32 i = 0; i < 3; i++) {
        s32 v3 = i * 3;
        s32 v4 = lsl(1, i);
        sead::Vector3f* vector3f = (sead::Vector3f*)((s32)ba8 + (v3 << 2) + 0x48);
        if ((mCalculatedMask & v4) == 0) {
            mFormation.calcBallPosition(vector3f, i);
            s32 x13 = bits(vector3f->x);
            y = bits(vector3f->y);
            s32 v7 = (s32)((u8*)this + ((u32)i < 3 ? v3 : 0) * 4 + 0x4);
            field<s32>(v7, 0x8) = bits(vector3f->z);
            field<s32>(v7, 0x0) = x13;
            field<s32>(v7, 0x4) = y;
            mCalculatedMask |= v4;
        } else {
            s32 v8 = (s32)((u8*)this + ((u32)i < 3 ? v3 : 0) * 4 + 0x4);
            f32 x14 = field<f32>(v8, 0x8);
            copy<2>(vector3f, (void*)v8);
            vector3f->z = x14;
        }
        ((sead::Vector3f*)((s32)ba8 + (v3 << 2) + 0x24))->setSub(*(sead::Vector3f*)field<s32>(ba8, 0x6C), *vector3f);
    }
    __aeabi_vec_ctor_nocookie_nodtor(ba8, (void*)&constructVector3f, 0xC, 3);
    ((sead::Vector3f*)ba8)->setSub(*(sead::Vector3f*)((s32)ba8 + 0x54), *(sead::Vector3f*)((s32)ba8 + 0x48));
    ((sead::Vector3f*)((s32)ba8 + 0xC))->setSub(*(sead::Vector3f*)((s32)ba8 + 0x60), *(sead::Vector3f*)((s32)ba8 + 0x54));
    ((sead::Vector3f*)((s32)ba8 + 0x18))->setSub(*(sead::Vector3f*)((s32)ba8 + 0x48), *(sead::Vector3f*)((s32)ba8 + 0x60));
    s32 j = 0;
    s32 v10 = -1;
    f32 x35 = field<f32>(ba8, 0xC);
    f32 x36 = field<f32>(ba8, 0x38);
    f32 x37 = field<f32>(ba8, 0x14) * field<f32>(ba8, 0x30);
    if (0.0f < field<f32>(ba8, 0x8) * field<f32>(ba8, 0x24) - field<f32>(ba8, 0x0) * field<f32>(ba8, 0x2C)) {
        j = 1;
    } else {
        v10 = 0;
    }
    f32 x38 = field<f32>(ba8, 0x18);
    f32 x39 = field<f32>(ba8, 0x44);
    f32 x40 = field<f32>(ba8, 0x20) * field<f32>(ba8, 0x3C);
    if (x37 - x35 * x36 > 0.0f) {
        j++;
    } else {
        v10 = 1;
    }
    if (x40 - x38 * x39 > 0.0f) {
        j++;
    } else {
        v10 = 2;
    }
    if (j == 3) {
        s32 v11 = field<s32>(ba8, 0x6C);
        f32 x41 = field<f32>(v11, 0x0);
        f32 x42 = field<f32>(v11, 0x4);
        outPoint->z = field<f32>(v11, 0x8);
        outPoint->x = x41;
        outPoint->y = x42;
    } else if (j == 2 && (u32)v10 < 3) {
        s32 v12 = v10 * 3;
        sead::Vector3f* vector3f2 = (sead::Vector3f*)((s32)ba8 + (v12 << 2));
        vector3f2->normalize();
        s32 v13 = (s32)ba8 + (v12 << 2) + 0x24;
        f32 x47 = vector3f2->x;
        z = vector3f2->z;
        f32 x48 = field<f32>(v13, 0x8);
        f32 x49 = field<f32>(v13, 0x0) * x47;
        s32 y2 = bits(vector3f2->y);
        field<f32>(ba8, 0x6C) = x47;
        field<s32>(ba8, 0x70) = y2;
        field<f32>(ba8, 0x74) = z;
        rotateY((sead::Vector3f*)((s32)ba8 + 0x6C), 0x40000000);
        vector3f2->setMul(*vector3f2, x49 + x48 * z);
        outPoint->setAdd(*(sead::Vector3f*)((s32)ba8 + (v12 << 2) + 0x48), *vector3f2);
        outPoint->setAdd(*outPoint, *(sead::Vector3f*)((s32)ba8 + 0x6C));
    }
    outPoint->y = field<f32>(ba8, 0x4C);
}
