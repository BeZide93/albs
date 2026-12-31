#include "Gfx/Shadow.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShadowModelVolume.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void Shadow::setPosition(sead::Vector3f* position)
{
    sead::Vector3f vector;
    ShadowVolume* volume = mVolume;
    vector.setAdd(*position, mOffset);
    volume->mPosition = vector;
    volume->mIsScaleChanged = true;
}

void Shadow::followActor()
{
    sead::Vector3f vector;
    ShadowVolume* volume = mVolume;
    vector.setAdd(mActor->mPosition, mOffset);
    volume->mPosition = vector;
    volume->mIsScaleChanged = true;
}

sead::Matrix33f* Shadow::editRotation()
{
    ShadowVolume* volume = mVolume;
    volume->mIsScaleChanged = true;
    return &volume->mRotation;
}

void Shadow::setRotation(sead::Matrix33f* rotation)
{
    ShadowVolume* volume = mVolume;
    copyMatrix(&volume->mRotation, rotation);
    volume->mIsScaleChanged = true;
}

void Shadow::updateScale2()
{
    ShadowVolume* volume = mVolume;
    volume->mIsScaleChanged = true;
    multiplyComponents(&volume->mScale, &mActor->mStartScale, &mScale);
}

Shadow::Shadow(Actor* actor, s32 kind)
{
    f32 x;
    void* p;
    s32 v3;
    s32 v9;
    mActor = actor;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mOffset.x = sead::Vector3f::zero.x;
    mOffset.y = y;
    mOffset.z = z;
    x = sead::Vector3f::ones.x;
    f32 vector3f2 = flt((s32)data_007A9258);
    f32 vector3f = flt((s32)data_007A925C);
    mVolume = NULL;
    mScale.x = x;
    mScale.y = vector3f2;
    mScale.z = vector3f;
    switch (kind) {
    case 0:
        p = operator new(0xA8);
        if (!p) goto L1F;
        new (p) ShadowVolume(0);
        goto L1F;
    case 1:
        p = operator new(0xA8);
        if (!p) goto L1F;
        v3 = 1;
        break;
    case 2:
        p = operator new(0xA8);
        if (!p) goto L1F;
        v3 = 2;
        break;
    case 3:
        p = operator new(0xA8);
        if (!p) goto L1F;
        v3 = 3;
        break;
    case 4:
        p = operator new(0xA8);
        if (!p) goto L1F;
        v3 = 4;
        break;
    case 5:
        p = operator new(0xAC);
        if (!p) goto L1F;
        new (p) ShadowModelVolume(5);
        goto L1F;
    case 6:
        p = operator new(0xAC);
        if (!p) goto L1F;
        v9 = 6;
        goto L48;
    case 7:
        p = operator new(0xAC);
        if (!p) goto L1F;
        v9 = 7;
        goto L48;
    default:
        return;
    }
    new (p) ShadowVolume(v3);
    goto L1F;
L48:;
    new (p) ShadowModelVolume(v9);
L1F:;
    mVolume = (ShadowVolume*)p;
}
