#include "Collision/Collider.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CheckShapes.hpp"
#include "Collision/ColliderTypes.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SweepQuery.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

s32 Collider::vf10(s32 a1, S_004EDD4C* a2)
{
    s32 b60[19];
    f32 x;
    s32 v5;
    S_004EDEFC* s_004EDEFC;
    CollisionShape* shape = mShape;
    S_004EDD4C_1C* s_004EDD4C_1C = a2->unk1C;
    if (shape->mMin.x <= s_004EDD4C_1C->unk40 && s_004EDD4C_1C->unk34 <= shape->mMax.x && shape->mMin.y <= s_004EDD4C_1C->unk44 && s_004EDD4C_1C->unk38 <= shape->mMax.y && shape->mMin.z <= s_004EDD4C_1C->unk48 && s_004EDD4C_1C->unk3C <= shape->mMax.z) {
        s32 v = func_00589DFC(a2);
        s32 v3 = v;
        if (v3 != 0) {
            field<s32>(b60, 0x0) = (s32)data_006F0F80;
            field<f32>(b60, 0x1C) = 0.0f;
            field<u16>(b60, 0x48) = 0x1F;
            field<s32>(b60, 0x48) = 0x1F;
            u16 v4 = field<u16>(b60, 0x48);
            field<s32>(b60, 0x24) = 0;
            field<s32>(b60, 0x28) = 0;
            field<u16>(b60, 0x20) = v4;
            field<s32>(b60, 0x30) = 0;
            field<s32>(b60, 0x34) = 0;
            field<u8>(b60, 0x38) = 0;
            if (((s32)mContactDelegate | a1) == 0 && !a2->unk4) {
                v5 = 0;
                s_004EDEFC = (S_004EDEFC*)v5;
            } else {
                v5 = 1;
                s_004EDEFC = (S_004EDEFC*)b60;
            }
            s32 v6 = vf18(s_004EDEFC, a2);
            if (v6 == 0) return 0;
            v = func_004EDEFC((S_004EDEFC_*)a1, v5 != 0 ? (S_004EDEFC*)b60 : NULL, a2);
        }
        return v;
    }
    return 0;
}

void Collider::setOwner(s32* actorId)
{
    mOwnerId = *actorId;
    Actor* actor = sActorMgr->mTable.findById(*actorId);
    if (actor) mRoom = (u16)actor->mRoom;
}

s32 Collider::vf18(S_004EDEFC* a1, S_004EDD4C* a2)
{
    CollisionShape* shape = mShape;
    if (!shape) return (s32)shape;
    return checkShapes(shape, (CollisionShape*)a2->unk1C, (ContactInfo*)a1);
}

s32 Collider::func_004EDEFC(S_004EDEFC_* a1, S_004EDEFC* a2, S_004EDD4C* a3)
{
    s32 b50[11];
    bool v3;
    f32 x65;
    f32 x66;
    f32 x;
    s32 v = a1 ? 1 : 0;
    if (a2) {
        if (a3->unk8) {
            a2->unk4.m[2][1] = flt(mOwnerId);
            a2->unk4.m[2][2] = flt((s32)&mAttr);
            field<u16>(a2, 0x20) = mShape->mAttribute;
            a2->unk4.m[2][0] = flt(mShape->mFlags);
            a2->unk4.m[2][3] = flt(mUserData);
            field<u8>(a2, 0x38) = !a1 ? 0 : 1;
            field<s32>(a2, 0x34) = 0;
            CollisionShape* shape = mShape;
            field<s32>(a2, 0x3C) = bits(shape->mPosition.x);
            field<s32>(a2, 0x40) = bits(shape->mPosition.y);
            field<s32>(a2, 0x44) = bits(shape->mPosition.z);
            ((sead::Vector3f*)((s32)b50 + 0x1C))->setMul(*(sead::Vector3f*)&a2->unk4, a2->unk4.m[1][2]);
            copy<3>(b50, (void*)((s32)b50 + 0x1C));
            ((sead::Vector3f*)&a2->unk4.m[0][3])->setAdd(*(sead::Vector3f*)&a2->unk4.m[0][3], *(sead::Vector3f*)b50);
            f32 x8 = -a2->unk4.m[0][0];
            f32 x9 = -a2->unk4.m[0][2];
            f32 x10 = -a2->unk4.m[0][1];
            field<f32>(b50, 0x0) = x8;
            field<f32>(b50, 0x4) = x10;
            field<f32>(b50, 0x8) = x9;
            a2->unk4.m[0][0] = x8;
            a2->unk4.m[0][1] = field<f32>(b50, 0x4);
            a2->unk4.m[0][2] = field<f32>(b50, 0x8);
            S_004EDD4C_8* s_004EDD4C_8 = a3->unk8;
            field<s32>(b50, 0x1C) = vcall<s32>(s_004EDD4C_8, 0x0, (s32)a2);
            ((sead::Vector3f*)((s32)b50 + 32))->setMul(*(sead::Vector3f*)&a2->unk4, a2->unk4.m[1][2]);
            copy<3>((void*)((s32)b50 + 8), (void*)((s32)b50 + 32));
            ((sead::Vector3f*)&a2->unk4.m[0][3])->setAdd(*(sead::Vector3f*)&a2->unk4.m[0][3], *(sead::Vector3f*)((s32)b50 + 8));
            f32 x22 = -a2->unk4.m[0][0];
            f32 x23 = -a2->unk4.m[0][2];
            f32 x24 = -a2->unk4.m[0][1];
            field<f32>(b50, 0x8) = x22;
            field<f32>(b50, 0xC) = x24;
            field<f32>(b50, 0x10) = x23;
            a2->unk4.m[0][0] = x22;
            a2->unk4.m[0][1] = field<f32>(b50, 0xC);
            a2->unk4.m[0][2] = field<f32>(b50, 0x10);
            if (field<s32>(b50, 0x1C) == 0) {
                if (v != 0) {
                    ((sead::Vector3f*)((s32)b50 + 0xC))->setMul(*(sead::Vector3f*)&a2->unk4, a2->unk4.m[1][2]);
                    copy<3>(b50, (void*)((s32)b50 + 0xC));
                    if (a3->unk20 != 0) ((sead::Vector3f*)b50)->setMul(*(sead::Vector3f*)b50, unk3C);
                    f32 x31 = a1->unk0;
                    f32 x32 = field<f32>(b50, 0x0);
                    if (x31 > x32) x31 = x32;
                    f32 x33 = a1->unk4;
                    a1->unk0 = x31;
                    f32 x34 = field<f32>(b50, 0x4);
                    if (x33 > x34) x33 = x34;
                    f32 x35 = a1->unk8;
                    a1->unk4 = x33;
                    f32 x36 = field<f32>(b50, 0x8);
                    if (x35 > x36) x35 = x36;
                    f32 x37 = a1->unkC;
                    a1->unk8 = x35;
                    f32 x38 = field<f32>(b50, 0x0);
                    if (!(x37 > x38)) x37 = x38;
                    f32 x39 = a1->unk10;
                    a1->unkC = x37;
                    f32 x40 = field<f32>(b50, 0x4);
                    if (!(x39 > x40)) x39 = x40;
                    f32 x41 = a1->unk14;
                    a1->unk10 = x39;
                    f32 x42 = field<f32>(b50, 0x8);
                    if (!(x41 > x42)) x41 = x42;
                    a1->unk14 = x41;
                }
                v3 = false;
                return v3;
            }
        }
        if (mContactDelegate) {
            a2->unk4.m[2][1] = flt(a3->unkC);
            a2->unk4.m[2][2] = 0.0f;
            field<u16>(a2, 0x20) = field<u16>(a3->unk1C, 0x28);
            a2->unk4.m[2][0] = field<f32>(a3->unk1C, 0x2C);
            a2->unk4.m[2][3] = flt(mUserData);
            field<u8>(a2, 0x38) = a1 ? 1 : 0;
            field<s32>(a2, 0x34) = (s32)a3->unk18;
            S_004EDD4C_1C* s_004EDD4C_1C = a3->unk1C;
            field<s32>(a2, 0x3C) = field<s32>(s_004EDD4C_1C, 0x4);
            field<s32>(a2, 0x40) = field<s32>(s_004EDD4C_1C, 0x8);
            field<s32>(a2, 0x44) = field<s32>(s_004EDD4C_1C, 0xC);
            ContactDelegate* contactDelegate = mContactDelegate;
            v3 = contactDelegate->invoke((ContactInfo*)a2);
            if (!v3) return v3;
        }
        if (!a3->unk4) {
            if (v == 0) return 1;
            f32 x47 = -a2->unk4.m[0][1];
            f32 x48 = -a2->unk4.m[0][2];
            field<f32>(b50, 0xC) = -a2->unk4.m[0][0];
            field<f32>(b50, 0x10) = x47;
            field<f32>(b50, 0x14) = x48;
            ((sead::Vector3f*)((s32)b50 + 0x18))->setMul(*(sead::Vector3f*)((s32)b50 + 0xC), a2->unk4.m[1][2]);
            copy<3>(b50, (void*)((s32)b50 + 0x18));
            if (a3->unk20 != 0) ((sead::Vector3f*)b50)->setMul(*(sead::Vector3f*)b50, unk3C);
            f32 x55 = a1->unk0;
            f32 x56 = field<f32>(b50, 0x0);
            if (x55 > x56) x55 = x56;
            f32 x57 = a1->unk4;
            a1->unk0 = x55;
            f32 x58 = field<f32>(b50, 0x4);
            if (x57 > x58) x57 = x58;
            f32 x59 = a1->unk8;
            a1->unk4 = x57;
            f32 x60 = field<f32>(b50, 0x8);
            if (x59 > x60) x59 = x60;
            f32 x61 = a1->unkC;
            a1->unk8 = x59;
            f32 x62 = field<f32>(b50, 0x0);
            if (!(x61 > x62)) x61 = x62;
            f32 x63 = a1->unk10;
            a1->unkC = x61;
            f32 x64 = field<f32>(b50, 0x4);
            if (!(x63 > x64)) x63 = x64;
            x65 = a1->unk14;
            a1->unk10 = x63;
            x66 = field<f32>(b50, 0x8);
            if (x65 > x66) goto L15E;
        } else {
            a2->unk4.m[2][1] = flt(mOwnerId);
            a2->unk4.m[2][2] = flt((s32)&mAttr);
            field<u16>(a2, 0x20) = mShape->mAttribute;
            a2->unk4.m[2][0] = flt(mShape->mFlags);
            a2->unk4.m[2][3] = flt(mUserData);
            field<u8>(a2, 0x38) = a1 ? 1 : 0;
            field<s32>(a2, 0x34) = 0;
            CollisionShape* shape2 = mShape;
            field<s32>(a2, 0x3C) = bits(shape2->mPosition.x);
            field<s32>(a2, 0x40) = bits(shape2->mPosition.y);
            field<s32>(a2, 0x44) = bits(shape2->mPosition.z);
            ((sead::Vector3f*)((s32)b50 + 0x18))->setMul(*(sead::Vector3f*)&a2->unk4, a2->unk4.m[1][2]);
            copy<3>(b50, (void*)((s32)b50 + 0x18));
            ((sead::Vector3f*)&a2->unk4.m[0][3])->setAdd(*(sead::Vector3f*)&a2->unk4.m[0][3], *(sead::Vector3f*)b50);
            f32 x74 = -a2->unk4.m[0][0];
            f32 x75 = -a2->unk4.m[0][2];
            f32 x76 = -a2->unk4.m[0][1];
            field<f32>(b50, 0x0) = x74;
            field<f32>(b50, 0x4) = x76;
            field<f32>(b50, 0x8) = x75;
            a2->unk4.m[0][0] = x74;
            a2->unk4.m[0][1] = field<f32>(b50, 0x4);
            a2->unk4.m[0][2] = field<f32>(b50, 0x8);
            S_004EDD4C_4* s_004EDD4C_4 = a3->unk4;
            s32 v5 = vcall<s32>(s_004EDD4C_4, 0x0, (s32)a2);
            if ((v5 & v) == 0) return 1;
            ((sead::Vector3f*)((s32)b50 + 0xC))->setMul(*(sead::Vector3f*)&a2->unk4, a2->unk4.m[1][2]);
            copy<3>(b50, (void*)((s32)b50 + 0xC));
            if (a3->unk20 != 0) ((sead::Vector3f*)b50)->setMul(*(sead::Vector3f*)b50, unk3C);
            f32 x87 = a1->unk0;
            f32 x88 = field<f32>(b50, 0x0);
            if (x87 > x88) x87 = x88;
            f32 x89 = a1->unk4;
            a1->unk0 = x87;
            f32 x90 = field<f32>(b50, 0x4);
            if (x89 > x90) x89 = x90;
            f32 x91 = a1->unk8;
            a1->unk4 = x89;
            f32 x92 = field<f32>(b50, 0x8);
            if (x91 > x92) x91 = x92;
            f32 x93 = a1->unkC;
            a1->unk8 = x91;
            f32 x94 = field<f32>(b50, 0x0);
            if (!(x93 > x94)) x93 = x94;
            f32 x95 = a1->unk10;
            a1->unkC = x93;
            f32 x96 = field<f32>(b50, 0x4);
            if (!(x95 > x96)) x95 = x96;
            x65 = a1->unk14;
            a1->unk10 = x95;
            x66 = field<f32>(b50, 0x8);
            if (x65 > x66) goto L15E;
        }
        x65 = x66;
    L15E:;
        a1->unk14 = x65;
        return 1;
    }
    return 1;
}

Collider::Collider()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    f32 x;
    mShape = NULL;
    mOwnerId = 0;
    mRoom = 0xFF;
    mContactDelegate = NULL;
    mAttr.mLayer = 0xF;
    mAttr.mHitKind = (HitKind)-1;
    mAttr.mDamageKind = -1;
    mAttr.mDamage = 0;
    mAttr.unk14 = 1.0f;
    mUserData = 0;
    unk3C = 1.0f;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListObject = this;
    mList = NULL;
    unk50.mPrev = NULL;
    unk50.mNext = NULL;
    unk58 = this;
    unk5C = NULL;
    unk60 = 0;
    mIsEnabled = true;
    mAttr.mLayer = 0;
    mAttr.mHitKind = (HitKind)31;
    mAttr.mElement = 0;
    mAttr.mAttackDirection.x = 0.0f;
    mAttr.mAttackDirection.y = 0.0f;
    mAttr.mAttackDirection.z = 0.0f;
    mAttr.unk12 = -1;
}

Collider::~Collider()
{
    S_C_006ED898_5C* s_C_006ED898_5C = unk5C;
    if (s_C_006ED898_5C) {
        unk5C = NULL;
        unk50.erase();
        s_C_006ED898_5C->unk8--;
    }
    sead::ListImpl* list = mList;
    if (list) {
        mList = NULL;
        mListNode.erase();
        list->mCount--;
    }
}

s32 Collider::func_00589DFC(S_004EDD4C* a1)
{
    s32 v;
    HitKind hitKind;
    HitAttr* hitAttr = a1->unk18;
    if (!hitAttr) {
        Actor* actor = sActorMgr->mTable.findById(a1->unkC);
        if (!actor) goto L16;
        Actor* actor2 = sead::DynamicCast<Actor>(actor);
        if (!actor2) goto L16;
        hitAttr = actor2->mHitAttr;
        if (!hitAttr) goto L16;
    }
    a1->unk18 = hitAttr;
    hitKind = mAttr.mHitKind;
    if ((u32)hitKind >= 0x13) {
        v = mAttr.unk12 & lsl(1, hitAttr->mLayer);
        if (v == 0) return v;
    } else {
        s16* p = &hitAttr->mDamages[0];
        if ((u32)hitKind < 0x12) p = &p[hitKind];
        s32 v2 = (u8)(u16)*p;
        if (v2 == 0) {
            v = 0;
            return v;
        }
        v = mAttr.unk12 & lsl(1, hitAttr->mLayer);
        if (v == 0) return v;
    }
L16:;
    v = 1;
    return v;
}
