#include "Actor/Boss/BlackShueyesFirePillarFilter.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/BlackShueyesBallGroup.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticArrays5.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

bool BlackShueyesFirePillarFilter::isMatch(ActorBase* actor)
{
    s32 vectors[35];
    s32 isInside;
    f32 x;
    s32 actorId = ((Actor*)actor)->getActorId();
    if (actorId == cActorId_ObjFirePillar) {
        field<s32>(vectors, 0x70) = (s32)&sead::DynamicCast<Actor>(actor)->mPosition;
        __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)vectors + 0x24), (void*)&constructVector3f, 0xC, 3);
        __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)vectors + 0x48), (void*)&constructVector3f, 0xC, 3);
        for (s32 i = 0; i < 3; i++) {
            BlackShueyesBallGroup* ballGroup = mBallGroup;
            s32 mask = lsl(1, i);
            s32 v4 = i * 3;
            sead::Vector3f* corner = (sead::Vector3f*)((s32)vectors + (v4 << 2) + 0x48);
            if ((ballGroup->mCalculatedMask & mask) == 0) {
                ballGroup->mFormation.calcBallPosition(corner, i);
                s32 x13 = bits(corner->x);
                s32 y = bits(corner->y);
                s32 v7 = (s32)((u8*)ballGroup + ((u32)i < 3 ? v4 : 0) * 4 + 0x4);
                field<s32>(v7, 0x8) = bits(corner->z);
                field<s32>(v7, 0x0) = x13;
                field<s32>(v7, 0x4) = y;
                ballGroup->mCalculatedMask |= mask;
            } else {
                s32 v8 = (s32)((u8*)ballGroup + ((u32)i < 3 ? v4 : 0) * 4 + 0x4);
                f32 x14 = field<f32>(v8, 0x8);
                copy<2>(corner, (void*)v8);
                corner->z = x14;
            }
            ((sead::Vector3f*)((s32)vectors + (v4 << 2) + 0x24))->setSub(*(sead::Vector3f*)field<s32>(vectors, 0x70), *corner);
        }
        __aeabi_vec_ctor_nocookie_nodtor(vectors, (void*)&constructVector3f, 0xC, 3);
        ((sead::Vector3f*)vectors)->setSub(*(sead::Vector3f*)((s32)vectors + 0x54), *(sead::Vector3f*)((s32)vectors + 0x48));
        ((sead::Vector3f*)((s32)vectors + 0xC))->setSub(*(sead::Vector3f*)((s32)vectors + 0x60), *(sead::Vector3f*)((s32)vectors + 0x54));
        ((sead::Vector3f*)((s32)vectors + 0x18))->setSub(*(sead::Vector3f*)((s32)vectors + 0x48), *(sead::Vector3f*)((s32)vectors + 0x60));
        s32 insideNum = 0;
        s32 outsideEdge = -1;
        f32 x35 = field<f32>(vectors, 0xC);
        f32 x36 = field<f32>(vectors, 0x38);
        f32 x37 = field<f32>(vectors, 0x14) * field<f32>(vectors, 0x30);
        if (0.0f < field<f32>(vectors, 0x8) * field<f32>(vectors, 0x24) - field<f32>(vectors, 0x0) * field<f32>(vectors, 0x2C)) {
            insideNum = 1;
        } else {
            outsideEdge = 0;
        }
        f32 x38 = field<f32>(vectors, 0x18);
        f32 x39 = field<f32>(vectors, 0x44);
        f32 x40 = field<f32>(vectors, 0x20) * field<f32>(vectors, 0x3C);
        if (x37 - x35 * x36 > 0.0f) {
            insideNum++;
        } else {
            outsideEdge = 1;
        }
        if (x40 - x38 * x39 > 0.0f) {
            insideNum++;
        } else {
            outsideEdge = 2;
        }
        if (insideNum != 3) {
            if (insideNum != 2 || outsideEdge < 0 || outsideEdge >= 3) goto LBB;
            ActorShapeParam* shape = actor->mProfile->mShapeTable.getShape(0);
            s32 v11 = outsideEdge * 3;
            f32 radius = shape->mSize.x;
            sead::Vector3f* nearest = (sead::Vector3f*)((s32)vectors + (v11 << 2));
            nearest->normalize();
            s32 v12 = (s32)vectors + (v11 << 2) + 0x24;
            nearest->setMul(*nearest, field<f32>(v12, 0x0) * nearest->x + field<f32>(v12, 0x8) * nearest->z);
            nearest->setAdd(*nearest, *(sead::Vector3f*)((s32)vectors + (v11 << 2) + 0x48));
            s32 position = field<s32>(vectors, 0x70);
            f32 distanceX = nearest->x - field<f32>(position, 0x0);
            f32 distanceZ = nearest->z - field<f32>(position, 0x8);
            if (!(distanceX * distanceX + distanceZ * distanceZ <= radius * radius)) goto LBB;
        }
        isInside = 1;
        return isInside;
    }
LBB:;
    isInside = 0;
    return isInside;
}
