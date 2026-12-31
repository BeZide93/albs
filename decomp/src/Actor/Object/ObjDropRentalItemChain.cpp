#include "Actor/Object/ObjDropRentalItemChain.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjDropRentalItem.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void ObjDropRentalItem::executeChain()
{
    s32 vectors[15];
    Actor* actor = sActorMgr->mTable.findById(mCarrierId);
    if (actor) {
        s32 x = bits(actor->mPosition.x);
        s32 y = bits(actor->mPosition.y);
        field<s32>(vectors, 0x20) = bits(actor->mPosition.z);
        field<s32>(vectors, 0x18) = x;
        field<s32>(vectors, 0x1C) = y;
        ((sead::Vector3f*)((s32)vectors + 0x24))->setSub(*(sead::Vector3f*)((s32)vectors + 0x18), mPosition);
        f32 dx = field<f32>(vectors, 0x24);
        f32 dy = field<f32>(vectors, 0x28);
        f32 dz = field<f32>(vectors, 0x2C);
        ((sead::Vector3f*)((s32)vectors + 0x24))->normalize();
        copy<3>((void*)((s32)vectors + 0x30), (void*)((s32)vectors + 0x24));
        ((sead::Vector3f*)((s32)vectors + 0x30))->setMul(*(sead::Vector3f*)((s32)vectors + 0x30), (__builtin_sqrtf(dx * dx + dy * dy + dz * dz) - 0.6f) * 0.1f);
        mVelocity.setAdd(mVelocity, *(sead::Vector3f*)((s32)vectors + 0x30));
        mVelocity.y -= 0.02f;
        mVelocity.setMul(mVelocity, 0.8f);
        mPosition.setAdd(mPosition, mVelocity);
        f32 groundY = mStartPosition.y;
        if (mPosition.y < groundY) mPosition.y = groundY;
        f32 chainLength = mChainLength;
        mChainLength = chainLength + (0.6f - chainLength) * 0.1f;
        ((sead::Vector3f*)vectors)->setSub(mPosition, *(sead::Vector3f*)((s32)vectors + 0x18));
        f32 chainLength2 = mChainLength;
        f32 offsetX = field<f32>(vectors, 0x0);
        f32 minLength = chainLength2 * 0.8f;
        f32 maxLength = chainLength2 * 1.2f;
        actor = (Actor*)((s32)vectors + 4);
        f32 offsetY = field<f32>(vectors, 0x4);
        f32 offsetZ = field<f32>(vectors, 0x8);
        f32 lengthSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
        if (!(maxLength * maxLength < lengthSquared)) {
            if (!(minLength * minLength > lengthSquared)) return;
            if (__builtin_sqrtf(lengthSquared) > 0.0f) {
                f32 stretchRate = minLength / __builtin_sqrtf(lengthSquared);
                field<f32>(vectors, 0x0) = offsetX * stretchRate;
                field<f32>(vectors, 0x4) = offsetY * stretchRate;
                field<f32>(vectors, 0x8) = offsetZ * stretchRate;
            }
        } else if (__builtin_sqrtf(lengthSquared) > 0.0f) {
            f32 shrinkRate = maxLength / __builtin_sqrtf(lengthSquared);
            field<f32>(vectors, 0x8) = offsetZ * shrinkRate;
            field<f32>(vectors, 0x0) = offsetX * shrinkRate;
            field<f32>(vectors, 0x4) = offsetY * shrinkRate;
        }
        actor = (Actor*)&mPosition;
        ((sead::Vector3f*)actor)->setAdd(*(sead::Vector3f*)((s32)vectors + 0x18), *(sead::Vector3f*)vectors);
    }
}
