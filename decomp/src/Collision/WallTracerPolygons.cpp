#include "Collision/WallTracerPolygons.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/AreaNoCalcWallNrm.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CheckShapes.hpp"
#include "Collision/ClipPlane.hpp"
#include "Collision/ClipTriangle.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/DynamicMeshTexCoords.hpp"
#include "Collision/DynamicMeshTriangle.hpp"
#include "Collision/FrescoSegmentArray.hpp"
#include "Collision/KclPolygonDelegate.hpp"
#include "Collision/KclShape.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Collision/TriangleStartArray.hpp"
#include "Collision/WallStepState.hpp"
#include "Collision/WallTracerCompare.hpp"
#include "Collision/WallTracerPolygonDelegate.hpp"
#include "Collision/WallTracerShapeDelegate.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Collision/WallTracerWork.hpp"
#include "Cutscene/DemoActorBase.hpp"
#include "Field/Course.hpp"
#include "Gfx/BillboardUpright.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PerspectiveProjectionParts.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/NormalizeVector.hpp"
#include "Math/Orthonormalize.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/PanParam.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_006874EC();
extern s32 sTriangleStartsGuard;
extern s32 sNoCornerPointsGuard;
extern TriangleStartArray sTriangleStarts;
extern s32 sTriangleStartBuffer[32];
extern sead::Vector2f sNoCornerPoints[3];

void WallTracer::addKclPolygon(KclShape* shape, s32 a2, s32 a3)
{
    s32 bb4[34];
    s32 i;
    void* freePolygons;
    f32 x;
    sead::PtrArrayImpl* ignoredActors = mIgnoredActors;
    if (ignoredActors) {
        s32 ptrNum = ignoredActors->mPtrNum;
        i = 0;
        for (;;) {
            s32 v = i;
            if (ptrNum <= v) break;
            void** p = (u32)ptrNum > (u32)v ? &ignoredActors->mPtrs[i] : ignoredActors->mPtrs;
            a3 = shape->mOwnerId;
            if ((u32)(s32)*p == (u32)a3) return;
            i++;
        }
    }
    TransformedKclShape* transformedKclShape = sead::DynamicCast<TransformedKclShape>(shape);
    TransformedKclShape* transformedKclShape2 = transformedKclShape ? transformedKclShape : transformedKclShape;
    field<s32>(bb4, 0x1C) = 0;
    field<s32>(bb4, 0x20) = 0;
    field<s32>(bb4, 0x24) = 0;
    field<f32>(bb4, 0x34) = 1.0f;
    field<u16>(bb4, 0x80) = 0x1F;
    if (transformedKclShape2) a3 = (s32)&transformedKclShape2->mPolygonCache[444];
    ((CollisionTriangle*)((s32)bb4 + 0x1C))->set(shape->mData, shape->mPrism, transformedKclShape2 ? (CollisionModel*)(a3 + 0xA4) : NULL, &shape->mPosition);
    field<u16>(bb4, 0x80) = (0x1F & ~shape->mAttributeOverride) != 0 ? field<s32>(shape, 0x64) : field<s32>(bb4, 0x80);
    s32 ownerId = shape->mOwnerId;
    f32 rangeRadius = mRangeRadius;
    ((sead::Vector3f*)bb4)->setSub(mRangeCenter, *(sead::Vector3f*)((s32)bb4 + 0x38));
    f32 x9 = field<f32>(bb4, 0x0);
    f32 x10 = field<f32>(bb4, 0x4);
    f32 x11 = field<f32>(bb4, 0x8);
    i = (s32)(s32)0xFF7FFFFF;
    if (!(x9 * field<f32>(bb4, 0x50) + x10 * field<f32>(bb4, 0x54) + x11 * field<f32>(bb4, 0x58) > rangeRadius) && !(x9 * field<f32>(bb4, 0x5C) + x10 * field<f32>(bb4, 0x60) + x11 * field<f32>(bb4, 0x64) > rangeRadius) && !(x9 * field<f32>(bb4, 0x68) + x10 * field<f32>(bb4, 0x6C) + x11 * field<f32>(bb4, 0x70) > field<f32>(bb4, 0x7C) + rangeRadius)) {
        f32 x12 = field<f32>(bb4, 0x44);
        f32 x13 = field<f32>(bb4, 0x48);
        f32 x14 = field<f32>(bb4, 0x4C);
        f32 x15 = -(x9 * x12 + x10 * x13 + x11 * x14);
        if (!(x15 < -rangeRadius) && !(x15 > rangeRadius) && bits(x15) != i) {
            s32 v4 = (u16)field<s32>(bb4, 0x80);
            i = v4 & 0x1F;
            if (i != 4 || (v4 & 0x7E0) != 0x260) {
                s32 v5 = 0;
                if (i == 4) {
                    i = mIgnoresObstacles;
                    if (i != 0) return;
                } else if ((lsl(1, field<s32>(bb4, 0x80) & 0x1F) & 9) != 0) {
                    f32 x16 = x12 * sead::Vector3f::ey.x + x13 * flt((s32)data_007A9240) + x14 * flt((s32)data_007A9244);
                    if (x16 < 0.707f && x16 > -0.3f) v5 = 1;
                }
                CollisionBody* checkedBody = getCheckedBody();
                s32 layer = checkedBody->mLayer;
                if (v5 == 0) {
                    if ((lsl(1, layer) & 5) == 0) {
                        i = field<s32>(bb4, 0x48);
                        if (!(flt(i) > 0.0f)) i = bits(-flt(i));
                        if (i > 0x3F7FFFEF) return;
                    }
                    sead::PtrArray<WallPolygon>* otherPolygons = mOtherPolygons;
                    i = otherPolygons->mPtrNum;
                    if (i >= otherPolygons->mPtrNumMax) return;
                    freePolygons = (void*)field<s32>(otherPolygons, 0xC);
                    if (freePolygons) {
                        field<s32>(otherPolygons, 0xC) = field<s32>(freePolygons, 0x0);
                        __aeabi_memclr(freePolygons, 128);
                        field<s32>(freePolygons, 0x0) = 0;
                        field<s32>(freePolygons, 0x8) = 0;
                        field<s32>(freePolygons, 0xC) = 0;
                        field<s32>(freePolygons, 0x10) = 0;
                        field<f32>(freePolygons, 0x20) = 1.0f;
                        field<u16>(bb4, 0xC) = 0x1F;
                        field<s32>(bb4, 0xC) = 0x1F;
                        field<u16>(freePolygons, 0x6C) = field<u16>(bb4, 0xC);
                        field<s32>(freePolygons, 0x70) = 0;
                        field<s32>(freePolygons, 0x74) = 0;
                        field<s32>(freePolygons, 0x78) = 0;
                        field<s32>(freePolygons, 0x7C) = 0;
                    }
                    otherPolygons->pushBack((WallPolygon*)freePolygons);
                } else {
                    WallTracerWork* work = mWork;
                    if (work->mPolygons.mPtrNumMax <= work->mPolygons.mPtrNum) {
                        freePolygons = NULL;
                    } else {
                        freePolygons = work->mFreePolygons;
                        if (freePolygons) {
                            work->mFreePolygons = (WallPolygon*)field<s32>(freePolygons, 0x0);
                            __aeabi_memclr(freePolygons, 128);
                            field<s32>(freePolygons, 0x0) = 0;
                            field<s32>(freePolygons, 0x8) = 0;
                            field<s32>(freePolygons, 0xC) = 0;
                            field<s32>(freePolygons, 0x10) = 0;
                            field<f32>(freePolygons, 0x20) = 1.0f;
                            field<u16>(bb4, 0xC) = 0x1F;
                            field<s32>(bb4, 0xC) = 0x1F;
                            field<u16>(freePolygons, 0x6C) = field<u16>(bb4, 0xC);
                            field<s32>(freePolygons, 0x70) = 0;
                            field<s32>(freePolygons, 0x74) = 0;
                            field<s32>(freePolygons, 0x78) = 0;
                            field<s32>(freePolygons, 0x7C) = 0;
                        }
                        work->mPolygons.pushBack((WallPolygon*)freePolygons);
                    }
                }
                void* p2 = freePolygons;
                field<s32>(freePolygons, 0x8) = field<s32>(bb4, 0x1C);
                field<s32>(freePolygons, 0xC) = field<s32>(bb4, 0x20);
                field<s32>(freePolygons, 0x10) = field<s32>(bb4, 0x24);
                field<s32>(freePolygons, 0x14) = field<s32>(bb4, 0x28);
                field<s32>(freePolygons, 0x18) = field<s32>(bb4, 0x2C);
                field<s32>(freePolygons, 0x1C) = field<s32>(bb4, 0x30);
                field<s32>(freePolygons, 0x20) = field<s32>(bb4, 0x34);
                field<s32>(freePolygons, 0x24) = field<s32>(bb4, 0x38);
                field<s32>(freePolygons, 0x28) = field<s32>(bb4, 0x3C);
                field<s32>(freePolygons, 0x2C) = field<s32>(bb4, 0x40);
                field<s32>(freePolygons, 0x30) = field<s32>(bb4, 0x44);
                field<s32>(freePolygons, 0x34) = field<s32>(bb4, 0x48);
                field<s32>(freePolygons, 0x38) = field<s32>(bb4, 0x4C);
                field<s32>(freePolygons, 0x3C) = field<s32>(bb4, 0x50);
                field<s32>(freePolygons, 0x40) = field<s32>(bb4, 0x54);
                field<s32>(freePolygons, 0x44) = field<s32>(bb4, 0x58);
                field<s32>(freePolygons, 0x48) = field<s32>(bb4, 0x5C);
                field<s32>(freePolygons, 0x4C) = field<s32>(bb4, 0x60);
                field<s32>(freePolygons, 0x50) = field<s32>(bb4, 0x64);
                field<s32>(freePolygons, 0x54) = field<s32>(bb4, 0x68);
                field<s32>(freePolygons, 0x58) = field<s32>(bb4, 0x6C);
                field<s32>(freePolygons, 0x5C) = field<s32>(bb4, 0x70);
                field<s32>(freePolygons, 0x60) = field<s32>(bb4, 0x74);
                field<s32>(freePolygons, 0x64) = field<s32>(bb4, 0x78);
                field<s32>(freePolygons, 0x68) = field<s32>(bb4, 0x7C);
                field<u16>(freePolygons, 0x6C) = field<u16>(bb4, 0x80);
                field<s32>(p2, 0x4) = layer;
                field<s32>(p2, 0x0) = ownerId;
                i = (s32)mPolygon;
                if (i == 0 && v5 != 0) {
                    i = mActorId;
                    if (ownerId == i) {
                        if (field<s32>(bb4, 0x24) == mPolygonIndex) mPolygon = (WallPolygon*)p2;
                    }
                }
            }
        }
    }
}

// The same for the shapes of actors: boxes, cylinders and capsules are made of triangles first.
void WallTracer::addShapePolygons(CollisionShape* shape, s32* ownerId)
{
    s32 b1d0[103];
    f32 x;
    void* p4;
    void* p3;
    s32 v29;
    sead::PtrArrayImpl* ignoredActors = mIgnoredActors;
    if (ignoredActors) {
        s32 ptrNum = ignoredActors->mPtrNum;
        s32 i = 0;
        for (;;) {
            s32 v = i;
            if (ptrNum <= v) break;
            void** p = (u32)ptrNum > (u32)v ? &ignoredActors->mPtrs[i] : ignoredActors->mPtrs;
            if ((u32)(s32)*p == (u32)*ownerId) return;
            i++;
        }
    }
    CollisionShapeType type = shape->mType;
    if (type == cCollisionShapeType_Plane || type == cCollisionShapeType_Cylinder || type == cCollisionShapeType_Box || type == cCollisionShapeType_Capsule) {
        ShapeTriangles* shapeTriangles = &sShapeTriangles[type];
        field<s32>(b1d0, 0x78) = 0;
        field<u8>(b1d0, 0x120) = 0;
        copy<3>((void*)((s32)b1d0 + 0x7C), (void*)&sead::Vector3f::ones);
        field<f32>(b1d0, 0x88) = 1.0f;
        field<f32>(b1d0, 0x90) = 1.0f;
        field<f32>(b1d0, 0x94) = 0.0f;
        field<f32>(b1d0, 0x98) = 0.0f;
        field<f32>(b1d0, 0x9C) = 0.0f;
        field<f32>(b1d0, 0xA0) = 1.0f;
        field<f32>(b1d0, 0xA4) = 0.0f;
        field<f32>(b1d0, 0xA8) = 0.0f;
        field<f32>(b1d0, 0xAC) = 0.0f;
        field<f32>(b1d0, 0xB0) = 1.0f;
        field<f32>(b1d0, 0xB4) = 1.0f;
        field<f32>(b1d0, 0xB8) = 0.0f;
        field<f32>(b1d0, 0xBC) = 0.0f;
        field<f32>(b1d0, 0xC0) = 0.0f;
        field<f32>(b1d0, 0xC4) = 1.0f;
        field<f32>(b1d0, 0xC8) = 0.0f;
        field<f32>(b1d0, 0xCC) = 0.0f;
        field<f32>(b1d0, 0xD0) = 0.0f;
        field<f32>(b1d0, 0xD4) = 1.0f;
        field<f32>(b1d0, 0xD8) = 1.0f;
        field<f32>(b1d0, 0xDC) = 0.0f;
        field<f32>(b1d0, 0xE0) = 0.0f;
        field<f32>(b1d0, 0xE4) = 0.0f;
        field<f32>(b1d0, 0xE8) = 1.0f;
        field<f32>(b1d0, 0xEC) = 0.0f;
        field<f32>(b1d0, 0xF0) = 0.0f;
        field<f32>(b1d0, 0xF4) = 0.0f;
        field<f32>(b1d0, 0xF8) = 1.0f;
        field<f32>(b1d0, 0xFC) = 1.0f;
        field<f32>(b1d0, 0x100) = 0.0f;
        field<f32>(b1d0, 0x104) = 0.0f;
        field<f32>(b1d0, 0x108) = 0.0f;
        field<f32>(b1d0, 0x10C) = 1.0f;
        field<f32>(b1d0, 0x110) = 0.0f;
        field<f32>(b1d0, 0x114) = 0.0f;
        field<f32>(b1d0, 0x118) = 0.0f;
        field<f32>(b1d0, 0x11C) = 1.0f;
        CollisionShapeType type2 = shape->mType;
        if (type2 == cCollisionShapeType_Plane) {
            ((sead::Vector3f*)((s32)b1d0 + 0x154))->setMul(*(sead::Vector3f*)((u8*)shape + 0x58), field<f32>(shape, 0x64));
            copy<3>((void*)((s32)b1d0 + 0x148), (void*)((s32)b1d0 + 0x154));
            field<f32>(b1d0, 0x124) = 1.0f;
            field<f32>(b1d0, 0x128) = 0.0f;
            field<f32>(b1d0, 0x12C) = 0.0f;
            field<f32>(b1d0, 0x130) = 0.0f;
            field<f32>(b1d0, 0x134) = 1.0f;
            field<f32>(b1d0, 0x138) = 0.0f;
            field<f32>(b1d0, 0x13C) = 0.0f;
            field<f32>(b1d0, 0x140) = 0.0f;
            field<f32>(b1d0, 0x144) = 1.0f;
            s32 v2 = field<s32>(shape, 0x58);
            field<s32>(b1d0, 0x12C) = v2;
            s32 v3 = field<s32>(shape, 0x5C);
            field<s32>(b1d0, 0x138) = v3;
            s32 v4 = field<s32>(shape, 0x60);
            field<s32>(b1d0, 0x144) = v4;
            field<s32>(b1d0, 0x154) = v2;
            field<s32>(b1d0, 0x158) = v3;
            field<s32>(b1d0, 0x15C) = v4;
            field<f32>(b1d0, 0x0) = 1.0f;
            field<f32>(b1d0, 0x4) = 0.0f;
            field<f32>(b1d0, 0x8) = 0.0f;
            field<f32>(b1d0, 0x160) = 0.0f;
            field<f32>(b1d0, 0x164) = 1.0f;
            field<f32>(b1d0, 0x168) = 0.0f;
            ((sead::Vector3f*)((s32)b1d0 + 0x154))->normalize();
            crossProduct((sead::Vector3f*)((s32)b1d0 + 0x160), (sead::Vector3f*)((s32)b1d0 + 0x154), (sead::Vector3f*)b1d0);
            ((sead::Vector3f*)((s32)b1d0 + 0x160))->normalize();
            crossProduct((sead::Vector3f*)b1d0, (sead::Vector3f*)((s32)b1d0 + 0x160), (sead::Vector3f*)((s32)b1d0 + 0x154));
            field<s32>(b1d0, 0x12C) = field<s32>(b1d0, 0x154);
            field<s32>(b1d0, 0x138) = field<s32>(b1d0, 0x158);
            field<s32>(b1d0, 0x144) = field<s32>(b1d0, 0x15C);
            field<s32>(b1d0, 0x124) = field<s32>(b1d0, 0x0);
            field<s32>(b1d0, 0x130) = field<s32>(b1d0, 0x4);
            field<s32>(b1d0, 0x13C) = field<s32>(b1d0, 0x8);
            field<s32>(b1d0, 0x128) = field<s32>(b1d0, 0x160);
            field<s32>(b1d0, 0x134) = field<s32>(b1d0, 0x164);
            field<s32>(b1d0, 0x140) = field<s32>(b1d0, 0x168);
            ((CollisionModel*)((s32)b1d0 + 0x78))->setRotation((sead::Matrix33f*)((s32)b1d0 + 0x124));
        } else if (type2 == cCollisionShapeType_Cylinder) {
            if ((shape->mAttribute & 0x1F) != 4) return;
            ((CollisionModel*)((s32)b1d0 + 0x78))->setScale((sead::Vector3f*)((u8*)shape + 0x58));
            field<s32>(b1d0, 0x148) = bits(shape->mPosition.x);
            field<s32>(b1d0, 0x14C) = bits(shape->mPosition.y);
            field<s32>(b1d0, 0x150) = bits(shape->mPosition.z);
        } else if (type2 == cCollisionShapeType_Box) {
            ((CollisionModel*)((s32)b1d0 + 0x78))->setScale((sead::Vector3f*)((u8*)shape + 0x58));
            ((CollisionModel*)((s32)b1d0 + 0x78))->setRotation((sead::Matrix33f*)((u8*)shape + 0x64));
            field<s32>(b1d0, 0x148) = bits(shape->mPosition.x);
            field<s32>(b1d0, 0x14C) = bits(shape->mPosition.y);
            field<s32>(b1d0, 0x150) = bits(shape->mPosition.z);
        } else if (type2 == cCollisionShapeType_Capsule) {
            if ((shape->mAttribute & 0x1F) != 4) return;
            ((sead::Vector3f*)((s32)b1d0 + 0x148))->setAdd(*(sead::Vector3f*)((u8*)shape + 0x58), *(sead::Vector3f*)((u8*)shape + 0x64));
            ((sead::Vector3f*)((s32)b1d0 + 0x148))->setMul(*(sead::Vector3f*)((s32)b1d0 + 0x148), 0.5f);
            ((sead::Vector3f*)((s32)b1d0 + 0x168))->setSub(*(sead::Vector3f*)((u8*)shape + 0x64), *(sead::Vector3f*)((u8*)shape + 0x58));
            copy<3>(b1d0, (void*)((s32)b1d0 + 0x168));
            f32 x50 = normalizeVector((sead::Vector3f*)((s32)b1d0 + 0x174), *(sead::Vector3f*)b1d0);
            bool v11 = makeVectorRotation((sead::Quatf*)((s32)b1d0 + 0x188), &sead::Vector3f::ey, (sead::Vector3f*)((s32)b1d0 + 0x174));
            if (!v11) {
                field<f32>(b1d0, 0x124) = 1.0f;
                field<f32>(b1d0, 0x128) = 0.0f;
                field<f32>(b1d0, 0x12C) = 0.0f;
                field<f32>(b1d0, 0x130) = 0.0f;
                field<f32>(b1d0, 0x134) = 1.0f;
                field<f32>(b1d0, 0x138) = 0.0f;
                field<f32>(b1d0, 0x13C) = 0.0f;
                field<f32>(b1d0, 0x140) = 0.0f;
                field<f32>(b1d0, 0x144) = 1.0f;
            } else {
                makeMatrix((sead::Matrix33f*)((s32)b1d0 + 0x124), (sead::Quatf*)((s32)b1d0 + 0x188));
            }
            ((CollisionModel*)((s32)b1d0 + 0x78))->setRotation((sead::Matrix33f*)((s32)b1d0 + 0x124));
            f32 x63 = field<f32>(shape, 0x70) * 2.0f;
            field<f32>(b1d0, 0x164) = x63;
            field<f32>(b1d0, 0x15C) = x63;
            field<f32>(b1d0, 0x160) = field<f32>(shape, 0x70) + x50;
            ((CollisionModel*)((s32)b1d0 + 0x78))->setScale((sead::Vector3f*)((s32)b1d0 + 0x15C));
        }
        ((CollisionModel*)((s32)b1d0 + 0x78))->updateMatrices();
        field<s32>(b1d0, 0x10) = 0;
        field<s32>(b1d0, 0x14) = 0;
        field<s32>(b1d0, 0x18) = 0;
        field<f32>(b1d0, 0x28) = 1.0f;
        field<u16>(b1d0, 0x0) = 0x1F;
        field<s32>(b1d0, 0x0) = 0x1F;
        s32 j = 0;
        field<u16>(b1d0, 0x74) = field<u16>(b1d0, 0x0);
        if (shapeTriangles->mNum > 0) {
            field<s32>(b1d0, 0x13C) = (s32)&mPolygonIndex;
            do {
                ((CollisionTriangle*)((s32)b1d0 + 16))->setTransformed((u32)shapeTriangles->mNum <= (u32)j ? shapeTriangles->mTriangles : &shapeTriangles->mTriangles[j], (CollisionModel*)((s32)b1d0 + 0x78), (sead::Vector3f*)((s32)b1d0 + 0x148));
                field<s32>(b1d0, 0x18) = j;
                field<s32>(b1d0, 0x0) = field<s32>(shape, 0x28);
                field<u16>(b1d0, 0x74) = field<u16>(b1d0, 0x0);
                s32 ownerId2 = *ownerId;
                f32 rangeRadius = mRangeRadius;
                ((sead::Vector3f*)((s32)b1d0 + 0x154))->setSub(mRangeCenter, *(sead::Vector3f*)((s32)b1d0 + 0x2C));
                f32 x80 = field<f32>(b1d0, 0x154);
                f32 x81 = field<f32>(b1d0, 0x158);
                f32 x82 = field<f32>(b1d0, 0x15C);
                if (!(x80 * field<f32>(b1d0, 0x44) + x81 * field<f32>(b1d0, 0x48) + x82 * field<f32>(b1d0, 0x4C) > rangeRadius) && !(x80 * field<f32>(b1d0, 0x50) + x81 * field<f32>(b1d0, 0x54) + x82 * field<f32>(b1d0, 0x58) > rangeRadius) && !(x80 * field<f32>(b1d0, 0x5C) + x81 * field<f32>(b1d0, 0x60) + x82 * field<f32>(b1d0, 0x64) > field<f32>(b1d0, 0x70) + rangeRadius)) {
                    f32 x83 = field<f32>(b1d0, 0x38);
                    f32 x84 = field<f32>(b1d0, 0x3C);
                    f32 x85 = field<f32>(b1d0, 0x40);
                    s32 v21 = bits(-(x80 * x83 + x81 * x84 + x82 * x85));
                    if (!(flt(v21) < -rangeRadius) && !(flt(v21) > rangeRadius) && v21 + 0x800001 != 0) {
                        s32 v22 = (u16)field<s32>(b1d0, 0x74);
                        if ((v22 & 0x1F) != 4 || (v22 & 0x7E0) != 0x260) {
                            field<s32>(b1d0, 0x140) = 0;
                            if ((v22 & 0x1F) == 4) {
                                if (mIgnoresObstacles) goto L233;
                            } else if ((lsl(1, field<s32>(b1d0, 0x74) & 0x1F) & 9) != 0) {
                                s32 v23 = bits(x83 * sead::Vector3f::ey.x + x84 * flt((s32)data_007A9240) + x85 * flt((s32)data_007A9244));
                                if (0x3F34FDF4 > v23 && (u32)v23 < (u32)(s32)(s32)0xBE99999A) field<s32>(b1d0, 0x140) = 1;
                            }
                            CollisionBody* checkedBody = getCheckedBody();
                            s32 v24 = field<s32>(b1d0, 0x140);
                            field<s32>(b1d0, 0x8) = checkedBody->mLayer;
                            if (v24 == 0) {
                                if ((lsl(1, field<s32>(b1d0, 0x8)) & 5) == 0) {
                                    f32 x86 = field<f32>(b1d0, 0x3C);
                                    if (!(x86 > 0.0f)) x86 = -x86;
                                    if (x86 > 0.999999f) goto L233;
                                }
                                sead::PtrArray<WallPolygon>* otherPolygons = mOtherPolygons;
                                if (otherPolygons->mPtrNum >= otherPolygons->mPtrNumMax) goto L233;
                                field<s32>(b1d0, 0x4) = (s32)otherPolygons;
                                void* p2 = (void*)field<s32>(otherPolygons, 0xC);
                                if (p2) {
                                    field<s32>(field<s32>(b1d0, 0x4), 0xC) = field<s32>(p2, 0x0);
                                    field<s32>(b1d0, 0x128) = (s32)p2;
                                    __aeabi_memclr(p2, 128);
                                    s32 v27 = field<s32>(b1d0, 0x128);
                                    field<s32>(v27, 0x0) = 0;
                                    field<s32>(v27, 0x8) = 0;
                                    field<s32>(v27, 0xC) = 0;
                                    field<s32>(v27, 0x10) = 0;
                                    field<f32>(v27, 0x20) = 1.0f;
                                    field<u16>(b1d0, 0x0) = 0x1F;
                                    field<s32>(b1d0, 0x0) = 0x1F;
                                    field<u16>(v27, 0x6C) = field<u16>(b1d0, 0x0);
                                    field<s32>(v27, 0x70) = 0;
                                    field<s32>(v27, 0x74) = 0;
                                    field<s32>(v27, 0x78) = 0;
                                    field<s32>(v27, 0x7C) = 0;
                                    p2 = (void*)field<s32>(b1d0, 0x128);
                                }
                                p3 = p2;
                                s32 v28 = field<s32>(b1d0, 0x4);
                                v29 = field<s32>(v28, 0x0);
                                if (v29 >= field<s32>(v28, 0x4)) goto L1B1;
                            } else {
                                WallTracerWork* work = mWork;
                                field<s32>(b1d0, 0x4) = (s32)work;
                                if (work->mPolygons.mPtrNumMax <= work->mPolygons.mPtrNum) {
                                    p4 = NULL;
                                    goto L1B2;
                                }
                                void* p5 = (void*)field<s32>(field<s32>(b1d0, 0x4), 0xC);
                                if (p5) {
                                    field<s32>(field<s32>(b1d0, 0x4), 0xC) = field<s32>(p5, 0x0);
                                    field<s32>(b1d0, 0x128) = (s32)p5;
                                    __aeabi_memclr(p5, 128);
                                    s32 v32 = field<s32>(b1d0, 0x128);
                                    field<s32>(v32, 0x0) = 0;
                                    field<s32>(v32, 0x8) = 0;
                                    field<s32>(v32, 0xC) = 0;
                                    field<s32>(v32, 0x10) = 0;
                                    field<f32>(v32, 0x20) = 1.0f;
                                    field<u16>(b1d0, 0x0) = 0x1F;
                                    field<s32>(b1d0, 0x0) = 0x1F;
                                    field<u16>(v32, 0x6C) = field<u16>(b1d0, 0x0);
                                    field<s32>(v32, 0x70) = 0;
                                    field<s32>(v32, 0x74) = 0;
                                    field<s32>(v32, 0x78) = 0;
                                    field<s32>(v32, 0x7C) = 0;
                                    p5 = (void*)field<s32>(b1d0, 0x128);
                                }
                                p3 = p5;
                                s32 v33 = field<s32>(b1d0, 0x4);
                                v29 = field<s32>(v33, 0x0);
                                if (v29 >= field<s32>(v33, 0x4)) goto L1B1;
                            }
                            field<s32>(field<s32>(field<s32>(b1d0, 0x4), 0x8), v29 * 4) = (s32)p3;
                            field<s32>(field<s32>(b1d0, 0x4), 0x0)++;
                        L1B1:;
                            p4 = p3;
                        L1B2:;
                            void* p6 = p4;
                            field<s32>(p4, 0x8) = field<s32>(b1d0, 0x10);
                            field<s32>(p4, 0xC) = field<s32>(b1d0, 0x14);
                            field<s32>(p4, 0x10) = field<s32>(b1d0, 0x18);
                            field<s32>(p4, 0x14) = field<s32>(b1d0, 0x1C);
                            field<s32>(p4, 0x18) = field<s32>(b1d0, 0x20);
                            field<s32>(p4, 0x1C) = field<s32>(b1d0, 0x24);
                            field<s32>(p4, 0x20) = field<s32>(b1d0, 0x28);
                            field<s32>(p4, 0x24) = field<s32>(b1d0, 0x2C);
                            field<s32>(p4, 0x28) = field<s32>(b1d0, 0x30);
                            field<s32>(p4, 0x2C) = field<s32>(b1d0, 0x34);
                            field<s32>(p4, 0x30) = field<s32>(b1d0, 0x38);
                            field<s32>(p4, 0x34) = field<s32>(b1d0, 0x3C);
                            field<s32>(p4, 0x38) = field<s32>(b1d0, 0x40);
                            field<s32>(p4, 0x3C) = field<s32>(b1d0, 0x44);
                            field<s32>(p4, 0x40) = field<s32>(b1d0, 0x48);
                            field<s32>(p4, 0x44) = field<s32>(b1d0, 0x4C);
                            field<s32>(p4, 0x48) = field<s32>(b1d0, 0x50);
                            field<s32>(p4, 0x4C) = field<s32>(b1d0, 0x54);
                            field<s32>(p4, 0x50) = field<s32>(b1d0, 0x58);
                            field<s32>(p4, 0x54) = field<s32>(b1d0, 0x5C);
                            field<s32>(p4, 0x58) = field<s32>(b1d0, 0x60);
                            field<s32>(p4, 0x5C) = field<s32>(b1d0, 0x64);
                            field<s32>(p4, 0x60) = field<s32>(b1d0, 0x68);
                            field<s32>(p4, 0x64) = field<s32>(b1d0, 0x6C);
                            field<s32>(p4, 0x68) = field<s32>(b1d0, 0x70);
                            field<u16>(p4, 0x6C) = field<u16>(b1d0, 0x74);
                            field<s32>(p6, 0x0) = ownerId2;
                            field<s32>(p6, 0x4) = field<s32>(b1d0, 0x8);
                            if (!mPolygon && field<s32>(b1d0, 0x140) != 0 && ownerId2 == mActorId && field<s32>(b1d0, 0x18) == field<s32>(field<s32>(b1d0, 0x13C), 0x0)) mPolygon = (WallPolygon*)p6;
                        }
                    }
                }
            L233:;
                j++;
            } while (shapeTriangles->mNum > j);
        }
    }
}

WallPolygon* WallTracer::findHitPolygon(f32* outDistance, sead::OffsetListHead* polygons, sead::Ray3f* ray, f32 length)
{
    sead::Vector3f work3;
    sead::Vector3f work2;
    sead::Vector3f hitPosition;
    sead::Vector3f step;
    sead::Vector3f work;
    f32 distance;
    s32 endPolygon = (s32)((u8*)polygons + -polygons->mOffset);
    s32 offset = polygons->mOffset;
    s32 polygon = (s32)((u8*)polygons->mStartEnd.mNext + -offset);
    if (polygon != endPolygon) {
        for (;;) {
            f32 x = field<f32>(polygon, 0x30);
            f32 y = ray->mDir.y;
            f32 x2 = field<f32>(polygon, 0x34);
            f32 x3 = ray->mDir.x * x;
            f32 z = ray->mDir.z;
            f32 x4 = field<f32>(polygon, 0x38);
            s32 triangle = polygon + 8;
            f32 facing = x3 + y * x2 + z * x4;
            if (!(facing > 0.0f) && -facing >= 0.001f) {
                f32 slope = x3 + y * x2 + z * x4;
                if (!(-0.001f <= slope) || !(0.001f >= slope)) {
                    distance = (x * field<f32>(triangle, 0x1C) + x2 * field<f32>(triangle, 0x20) + x4 * field<f32>(triangle, 0x24) - (x * ray->mPos.x + x2 * ray->mPos.y + x4 * ray->mPos.z)) / slope;
                    if (distance - length <= 0.001f && !(distance < 0.0f)) {
                        work.setMul(ray->mDir, distance);
                        step = work;
                        work2.setAdd(ray->mPos, step);
                        hitPosition = work2;
                        work3.setSub(hitPosition, *(sead::Vector3f*)(triangle + 0x1C));
                        f32 hitX = work3.x;
                        f32 hitY = work3.y;
                        f32 hitZ = work3.z;
                        if (hitX * field<f32>(triangle, 0x34) + hitY * field<f32>(triangle, 0x38) + hitZ * field<f32>(triangle, 0x3C) <= 0.001f && hitX * field<f32>(triangle, 0x40) + hitY * field<f32>(triangle, 0x44) + hitZ * field<f32>(triangle, 0x48) <= 0.001f && !(hitX * field<f32>(triangle, 0x4C) + hitY * field<f32>(triangle, 0x50) + hitZ * field<f32>(triangle, 0x54) > field<f32>(triangle, 0x60) + 0.001f) && bits(distance) + 0x800001 != 0) break;
                    }
                }
            }
            polygon = field<s32>(polygon, offset + 0x4) - offset;
            if (polygon == endPolygon) return NULL;
        }
        *outDistance = distance;
        return (WallPolygon*)polygon;
    }
    return NULL;
}

namespace {
const f32 cMax = 3.40282347e38f;
const f32 cEpsilon = 1.1920929e-7f;
const f32 cMinMove = 0.001f;
const f32 cBottomMargin = 0.065f;    // how far the picture may hang over the edge of a wall

enum Edge { cEdge_A = 1, cEdge_B = 2, cEdge_C = 4 };

enum { cAttributeMask_Kind = 0x1F, cAttributeMask_Wall = 0x7E0, cWallAttribute_NoExit = 0x1E0 };

// Takes the flag back however the function ends.
struct ScopedFlag {
    bool* mFlag;

    ScopedFlag(bool* flag, bool isOn) : mFlag(flag)
    {
        if (isOn) *mFlag = true;
    }
    ~ScopedFlag() { *mFlag = false; }
};
} // namespace

static f32 absolute(f32 value)
{
    return value > 0.0f ? value : -value;
}

static bool isNearZero(f32 value, f32 tolerance)
{
    return -tolerance <= value && value <= tolerance;
}

static f32 dot(const sead::Vector3f& a, const sead::Vector3f& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static sead::Vector3f cross(const sead::Vector3f& a, const sead::Vector3f& b)
{
    sead::Vector3f out = {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    return out;
}

static f32 calcSqDistance(const sead::Vector3f& a, const sead::Vector3f& b)
{
    const sead::Vector3f offset = {a.x - b.x, a.y - b.y, a.z - b.z};
    return dot(offset, offset);
}

static void negate(sead::Vector3f* vector)
{
    vector->x = -vector->x;
    vector->y = -vector->y;
    vector->z = -vector->z;
}

static sead::Vector3f& row(sead::Matrix33f& axes, s32 index)
{
    return *(sead::Vector3f*)axes.m[index];
}

static void resetBox(sead::BoundBox3f* box)
{
    box->mMin.x = box->mMin.y = box->mMin.z = cMax;
    box->mMax.x = box->mMax.y = box->mMax.z = -cMax;
}

// The free polygons are linked through their first word.
static void freePolygon(WallPolygon** freePolygons, WallPolygon* polygon)
{
    *(WallPolygon**)polygon = *freePolygons;
    *freePolygons = polygon;
}

static void clearPolygons(sead::PtrArray<WallPolygon>* polygons, WallPolygon** freePolygons)
{
    for (s32 i = 0; i < polygons->mPtrNum; i++) freePolygon(freePolygons, polygons->unsafeAt(i));
    polygons->mPtrNum = 0;
}

static void removePolygon(sead::PtrArray<WallPolygon>* polygons, WallPolygon** freePolygons, s32 index)
{
    if (index + 1 <= polygons->mPtrNum) freePolygon(freePolygons, polygons->unsafeAt(index));
    polygons->erase(index, 1);
}

static WallPolygon* addPolygon(WallTracerWork* work)
{
    if (work->mPolygons.mPtrNum >= work->mPolygons.mPtrNumMax) return NULL;
    WallPolygon* polygon = work->mFreePolygons;
    if (polygon) {
        work->mFreePolygons = *(WallPolygon**)polygon;
        __aeabi_memclr(polygon, sizeof(WallPolygon));
        polygon->mTriangle.mKclTriangle.mThickness = 1.0f;
        polygon->mTriangle.mAttribute = 0x1F;
    }
    work->mPolygons.pushBack(polygon);
    return polygon;
}

static void setPolygon(WallPolygon* polygon, const AreaWall& wall)
{
    CollisionTriangle& triangle = polygon->mTriangle;
    triangle.mKclTriangle = wall.mTriangle.mKclTriangle;
    triangle.mPosition = wall.mTriangle.mPosition;
    triangle.mNormal = wall.mTriangle.mNormal;
    triangle.mEdgeNormalA = wall.mTriangle.mEdgeNormalA;
    triangle.mEdgeNormalB = wall.mTriangle.mEdgeNormalB;
    triangle.mEdgeNormalC = wall.mTriangle.mEdgeNormalC;
    triangle.mThickness = wall.mTriangle.mThickness;
    triangle.mThicknessSq = wall.mTriangle.mThicknessSq;
    triangle.mHeight = wall.mTriangle.mHeight;
    triangle.mAttribute = wall.mTriangle.mAttribute;
    polygon->mOwnerId = wall.mOwnerId;
    polygon->mLayer = wall.mLayer;
}

static void pushFront(sead::OffsetListHead* list, WallPolygon* polygon)
{
    list->mStartEnd.insertFront((sead::ListNode*)((u8*)polygon + list->mOffset));
    list->mCount++;
}

static void resetUpPolygons(WallTracer* tracer)
{
    tracer->mUpPolygons.clear();
    for (s32 i = 0; i < tracer->mWork->mPolygons.mPtrNum; i++) pushFront(&tracer->mUpPolygons, tracer->mWork->mPolygons.at(i));
}

static void startStepRight(WallTracer* tracer, WallStepResult* result, WallStep* step)
{
    tracer->mSidePolygons.clear();
    tracer->mUpPolygons.clear();
    for (s32 i = 0; i < tracer->mWork->mPolygons.mPtrNum; i++) {
        pushFront(&tracer->mSidePolygons, tracer->mWork->mPolygons.at(i));
        pushFront(&tracer->mUpPolygons, tracer->mWork->mPolygons.at(i));
    }
    tracer->stepRight(result, step);
}

static void getCorners(sead::Vector3f* corners, const CollisionTriangle& triangle)
{
    corners[0] = triangle.mPosition;
    const sead::Vector3f edges[2] = {cross(triangle.mEdgeNormalA, triangle.mNormal), cross(triangle.mNormal, triangle.mEdgeNormalB)};
    for (s32 i = 0; i < 2; i++) {
        const f32 slope = dot(edges[i], triangle.mEdgeNormalC);
        sead::Vector3f* corner = &corners[i + 1];
        *corner = triangle.mPosition;
        if (slope > 0.0f) {
            const f32 length = triangle.mHeight / slope;
            corner->x += edges[i].x * length;
            corner->y += edges[i].y * length;
            corner->z += edges[i].z * length;
        }
    }
}

static bool isInRange(const sead::BoundBox3f& range, const CollisionTriangle& triangle)
{
    sead::Vector3f corners[3];
    getCorners(corners, triangle);
    sead::BoundBox3f box;
    resetBox(&box);
    for (s32 i = 0; i < 3; i++) box.merge(&corners[i]);
    return range.mMin.x <= box.mMax.x && box.mMin.x <= range.mMax.x && range.mMin.y <= box.mMax.y && box.mMin.y <= range.mMax.y
        && range.mMin.z <= box.mMax.z && box.mMin.z <= range.mMax.z;
}

// Whether a point is no further than that from a triangle.
static bool isNear(const CollisionTriangle& triangle, const sead::Vector3f& point, f32 margin)
{
    sead::Vector3f offset;
    offset.setSub(point, triangle.mPosition);
    if (dot(offset, triangle.mEdgeNormalA) > margin || dot(offset, triangle.mEdgeNormalB) > margin
        || dot(offset, triangle.mEdgeNormalC) > triangle.mHeight + margin) return false;
    const f32 depth = -dot(offset, triangle.mNormal);
    return !(depth < -margin) && !(depth > margin) && depth != -cMax;
}

// Whether a sphere touches a triangle, and how deep it is in it. With a move, the way there counts, too.
static bool checkSphere(f32* outDepth, const CollisionTriangle& triangle, const CollisionShapeSphere& sphere, const sead::Vector3f* move, f32 moveLength, bool isFrontOnly)
{
    const f32 radius = sphere.mRadius;
    f32 thickness = triangle.mThickness;
    sead::Vector3f offset;
    offset.setSub(sphere.mPosition, triangle.mPosition);
    sead::Vector3f start = {0.0f, 0.0f, 0.0f};
    if (move) {
        start.setSub(sphere.mPosition, *move);
        start.setSub(start, triangle.mPosition);
        if (dot(start, triangle.mNormal) < 0.0f) return false;
        const f32 reach = moveLength + radius * 2.0f;
        if (!(thickness > reach)) thickness = reach;
    }
    const f32 distance = dot(offset, triangle.mNormal);
    f32 depth = radius - distance;
    if (depth <= 0.0f || depth >= thickness) return false;

    s32 outside = 0;
    f32 distanceB, distanceC;
    f32 distanceA = dot(offset, triangle.mEdgeNormalA);
    if (radius < distanceA) {
        outside = cEdge_A;
    } else {
        distanceB = dot(offset, triangle.mEdgeNormalB);
        if (distanceB > radius) {
            outside = cEdge_B;
        } else {
            distanceC = dot(offset, triangle.mEdgeNormalC) - triangle.mHeight;
            if (distanceC > radius) outside = cEdge_C;
        }
    }
    if (outside) {
        if (!move) return false;
        // Beside it now: where the way went through its plane counts instead.
        sead::Vector3f startOffset, endOffset;
        startOffset.setSub(start, triangle.mPosition);
        endOffset.setSub(sphere.mPosition, triangle.mPosition);
        const f32 startDistance = absolute(dot(startOffset, triangle.mNormal));
        const f32 endDistance = absolute(dot(endOffset, triangle.mNormal));
        const f32 way = startDistance + endDistance;
        if (way > 0.0f) {
            sead::Vector3f point = *move;
            point.setMul(point, -(endDistance / way));
            point.setAdd(point, sphere.mPosition);
            offset.setSub(point, triangle.mPosition);
            if (outside & cEdge_A) {
                distanceA = dot(offset, triangle.mEdgeNormalA);
                if (distanceA > radius) return false;
            }
            if (outside & (cEdge_A | cEdge_B)) {
                distanceB = dot(offset, triangle.mEdgeNormalB);
                if (distanceB > radius) return false;
            }
            distanceC = dot(offset, triangle.mEdgeNormalC) - triangle.mHeight;
            if (distanceC > radius) return false;
        }
    }

    // The two edges that it is the furthest beyond.
    f32 edgeDistance, otherDistance;
    const sead::Vector3f* edge;
    const sead::Vector3f* other;
    if (distanceA > distanceB) {
        if (distanceA > distanceC) {
            edgeDistance = distanceA;
            edge = &triangle.mEdgeNormalA;
            otherDistance = distanceB > distanceC ? distanceB : distanceC;
            other = distanceB > distanceC ? &triangle.mEdgeNormalB : &triangle.mEdgeNormalC;
        } else {
            edgeDistance = distanceC;
            edge = &triangle.mEdgeNormalC;
            otherDistance = distanceA;
            other = &triangle.mEdgeNormalA;
        }
    } else if (distanceA > distanceC) {
        edgeDistance = distanceB;
        edge = &triangle.mEdgeNormalB;
        otherDistance = distanceA;
        other = &triangle.mEdgeNormalA;
    } else if (distanceB > distanceC) {
        edgeDistance = distanceB;
        edge = &triangle.mEdgeNormalB;
        otherDistance = distanceC;
        other = &triangle.mEdgeNormalC;
    } else {
        edgeDistance = distanceC;
        edge = &triangle.mEdgeNormalC;
        otherDistance = distanceB;
        other = &triangle.mEdgeNormalB;
    }
    if (edgeDistance <= 0.0f) {
        *outDepth = depth;
        return true;
    }

    f32 depthSq;
    const f32 cosine = dot(*edge, *other);
    if (cosine * edgeDistance > otherDistance) {
        if (isFrontOnly && edgeDistance > distance) return false;
        depthSq = radius * radius - edgeDistance * edgeDistance;
    } else {
        const f32 divisor = cosine * cosine - 1.0f;
        if (divisor >= -cEpsilon) return false;
        const f32 rate = (cosine * otherDistance - edgeDistance) / divisor;
        sead::Vector3f alongEdge, alongOther, corner;
        alongEdge.setMul(*edge, rate);
        alongOther.setMul(*other, otherDistance - rate * cosine);
        corner.setAdd(alongEdge, alongOther);
        const f32 cornerDistanceSq = dot(corner, corner);
        depthSq = radius * radius - cornerDistanceSq;
        if (depthSq <= 0.0f) return false;
        if (isFrontOnly && cornerDistanceSq > distance * distance * 2.0f) return false;
    }
    if (distance * distance > depthSq) return false;
    depth = __builtin_sqrtf(depthSq) - distance;
    if (depth <= 0.0f) return false;
    *outDepth = depth;
    return true;
}

// Where the edges of a triangle are level with a point: at no more than two places.
static s32 findLevelPoints(sead::Vector3f* points, const sead::Vector3f* corners, const sead::Vector3f& center)
{
    s32 num = 0;
    sead::Vector3f offset;
    offset.setSub(corners[0], center);
    const f32 firstHeight = dot(sead::Vector3f::ey, offset);
    f32 height = firstHeight;
    for (s32 i = 0; i < 3 && num < 2; i++) {
        const sead::Vector3f& from = corners[i];
        const sead::Vector3f* to = &corners[0];
        f32 nextHeight = firstHeight;
        if (i != 2) {
            to = &corners[i + 1];
            offset.setSub(*to, center);
            nextHeight = dot(sead::Vector3f::ey, offset);
        }
        if (nextHeight == 0.0f) {
            points[num++] = *to;
        } else if (height > 0.0f) {
            if (nextHeight < 0.0f) {
                sead::Vector3f edge;
                edge.setSub(*to, from);
                points[num++].setMulAdd(height / (height - nextHeight), edge, from);
            }
        } else if (height < 0.0f && nextHeight > 0.0f) {
            sead::Vector3f edge;
            edge.setSub(*to, from);
            points[num++].setMulAdd(-height / (nextHeight - height), edge, from);
        }
        height = nextHeight;
    }
    return num;
}

// The place of a line that is the nearest to a point. Returns the distance to an end, but 0 if it lies between them.
static f32 findNearestPoint(sead::Vector3f* outNearest, const sead::Vector3f& start, const sead::Vector3f& end, sead::Vector3f* point)
{
    sead::Vector3f line, direction;
    line.setSub(end, start);
    const f32 length = normalizeVector(&direction, line);
    f32 distance;
    calcSqDistanceToLine(point, const_cast<sead::Vector3f*>(&start), &direction, &distance);
    if (distance < 0.0f) {
        *outNearest = start;
        return calcSqDistance(*point, start);
    }
    if (distance > length) {
        *outNearest = end;
        return calcSqDistance(*point, end);
    }
    sead::Vector3f offset;
    offset.setMul(direction, distance);
    outNearest->setAdd(start, offset);
    return 0.0f;
}

static WallPolygon* findNearestPolygon(WallTracer* tracer, sead::Vector3f* outPosition, sead::Vector3f* outNormal, CollisionShapeSphere* sphere, const sead::Vector3f* approach)
{
    WallPolygon* nearest = NULL;
    f32 nearestSqDistance = cMax;
    f32 nearestReach = cMax;
    f32 nearestFacing = 0.0f;
    for (s32 i = 0; i < tracer->mWork->mPolygons.mPtrNum; i++) {
        const CollisionTriangle& triangle = tracer->mWork->mPolygons.at(i)->mTriangle;
        sead::Vector3f lift;
        lift.setMul(triangle.mNormal, 0.01f);
        sphere->mPosition.setAdd(tracer->mTracePosition, lift);
        f32 depth;
        if (!checkSphere(&depth, triangle, *sphere, approach, 0.0f, false)) continue;
        const f32 reach = absolute(sphere->mRadius - depth);
        if (reach - 0.1f > nearestReach) continue;

        sead::Vector3f corners[3];
        getCorners(corners, triangle);
        sead::Vector3f points[3];
        const s32 pointNum = findLevelPoints(points, corners, sphere->mPosition);
        sead::Vector3f position;
        f32 sqDistance;
        if (pointNum == 1) {
            position = points[0];
            sqDistance = calcSqDistance(tracer->mTracePosition, position);
        } else if (pointNum == 2) {
            sqDistance = findNearestPoint(&position, points[0], points[1], &tracer->mTracePosition);
        } else {
            continue;
        }
        if (nearestSqDistance < sqDistance) continue;
        const f32 facing = dot(row(tracer->mTraceAxes, 2), triangle.mNormal);
        if (isNearZero(nearestSqDistance - sqDistance, cEpsilon) && facing > nearestFacing) continue;
        nearestFacing = facing;
        nearestSqDistance = sqDistance;
        nearestReach = reach;
        nearest = tracer->mWork->mPolygons.at(i);
        *outPosition = position;
        *outNormal = triangle.mNormal;
        tracer->mTraceActorId = nearest->mOwnerId;
    }
    return nearest;
}

// Whether the wall that it was on is still there.
static bool findPolygonAgain(WallTracer* tracer, sead::Vector3f* outPosition, sead::Vector3f* outNormal, CollisionShapeSphere* sphere)
{
    const f32 cMargin = 0.01f;
    const CollisionTriangle& triangle = tracer->mPolygon->mTriangle;
    sead::Vector3f lift;
    lift.setMul(triangle.mNormal, cMargin);
    sphere->mPosition.setAdd(tracer->mTracePosition, lift);
    f32 depth;
    if (!checkSphere(&depth, triangle, *sphere, NULL, 0.0f, false)) return false;
    const f32 distance = sphere->mRadius - depth - cMargin;
    if (!(absolute(triangle.mNormal.y) > 0.001f)) {
        sead::Vector3f offset;
        offset.setSub(sphere->mPosition, triangle.mPosition);
        offset.setMul(triangle.mNormal, dot(triangle.mNormal, offset));
        sead::Vector3f foot;
        foot.setSub(sphere->mPosition, offset);
        if (!isNear(triangle, foot, cMargin)) return false;
    }
    if (cMax < absolute(distance)) return false;
    if (isNearZero(cMax - absolute(distance), cEpsilon) && 0.0f > dot(row(tracer->mTraceAxes, 2), triangle.mNormal)) return false;

    *outNormal = triangle.mNormal;
    sead::Vector3f offset;
    offset.setMul(triangle.mNormal, distance);
    outPosition->setSub(tracer->mTracePosition, offset);
    tracer->mTraceActorId = tracer->mPolygon->mOwnerId;
    return true;
}

static void turnAxesTo(WallTracer* tracer, const sead::Vector3f& normal)
{
    row(tracer->mTraceAxes, 2) = normal;
    row(tracer->mTraceAxes, 1) = sead::Vector3f::ey;
    orthonormalizeFromZ(&row(tracer->mTraceAxes, 0));
}

static void turnAround(WallTracer* tracer)
{
    negate(&row(tracer->mTraceAxes, 0));
    negate(&row(tracer->mTraceAxes, 2));
}

static bool enterStepResult(WallTracer* tracer, const WallStepResult& result)
{
    if (!result.mPolygon) return false;
    tracer->mTraceActorId = result.mPolygon->mOwnerId;
    tracer->mTracePosition = result.mPosition;
    if (tracer->mPolygon != result.mPolygon) {
        tracer->mPolygon = result.mPolygon;
        turnAxesTo(tracer, result.mPolygon->mTriangle.mNormal);
    }
    return true;
}

static void moveUp(WallTracer* tracer, f32 move)
{
    resetUpPolygons(tracer);
    WallStepResult result;
    WallStep step;
    step.mPolygon = tracer->mPolygon;
    step.mPosition = tracer->mTracePosition;
    step.mDirection.setMul(row(tracer->mTraceAxes, 1), move >= 0.0f ? 1.0f : -1.0f);
    step.mNormal = tracer->mPolygon->mTriangle.mNormal;
    step.mUp = &row(tracer->mTraceAxes, 0);
    step.mLength = absolute(move);
    step.mPolygons = &tracer->mUpPolygons;
    step.mSegment = -1;
    tracer->stepUp(&result, &step);
    enterStepResult(tracer, result);
}

// Goes up from the position by the height of the picture.
static bool findTop(WallTracer* tracer)
{
    WallStepResult result;
    result.mTopPosition = &tracer->mTopPosition;
    resetUpPolygons(tracer);
    WallStep step;
    step.mPolygon = tracer->mPolygon;
    step.mPosition = tracer->mTracePosition;
    step.mDirection = row(tracer->mTraceAxes, 1);
    step.mNormal = tracer->mPolygon->mTriangle.mNormal;
    step.mUp = &row(tracer->mTraceAxes, 0);
    step.mLength = tracer->mHeight;
    step.mPolygons = &tracer->mUpPolygons;
    step.mSegment = result.mSegments ? result.mSegments->mNum - 1 : -1;
    const WallStepState state = tracer->stepUp(&result, &step);
    if (state != cWallStepState_Done && state != cWallStepState_Stopped) return false;
    if (result.mTopPosition) {
        *result.mTopPosition = result.mPosition;
        tracer->mTopPolygon = result.mPolygon;
    }
    return true;
}

static void moveSideways(WallTracer* tracer, f32 move)
{
    WallStepResult result;
    sead::Vector3f topPosition;
    result.mTopPosition = &topPosition;
    result.mSegments = NULL;
    result.mStepNum = 0;
    WallStep step;
    step.mPolygon = tracer->mPolygon;
    step.mPosition = tracer->mTracePosition;
    step.mDirection = row(tracer->mTraceAxes, 0);
    step.mNormal = tracer->mPolygon->mTriangle.mNormal;
    step.mUp = &sead::Vector3f::ey;
    step.mPolygons = &tracer->mSidePolygons;
    if (move > 0.0f) {
        tracer->mRestTolerance = move * 0.11f;
        step.mLength = move;
        startStepRight(tracer, &result, &step);
        tracer->mMovedLength += move - result.mRest;
    } else {
        tracer->mRestTolerance = -move * 0.11f;
        negate(&step.mDirection);
        step.mLength = -move;
        tracer->startStepLeft(&result, &step);
        tracer->mMovedLength -= -move - result.mRest;
    }
    if (enterStepResult(tracer, result)) tracer->mTopPosition = topPosition;
}

static void addPush(sead::BoundBox3f* push, const WallPolygon* polygon, const CollisionShapeSphere& sphere, const sead::Vector3f& move, const sead::Vector3f& normal)
{
    if (dot(polygon->mTriangle.mNormal, normal) >= 0.0f) return;
    f32 depth;
    if (!checkSphere(&depth, polygon->mTriangle, sphere, &move, 0.05f, true)) return;
    sead::Vector3f correction;
    correction.setMul(polygon->mTriangle.mNormal, depth);
    push->merge(&correction);
}

// Whether there is room in front of the wall to come out of it.
static bool isExitFree(WallTracer* tracer, f32 radius)
{
    const sead::Vector3f& normal = row(tracer->mTraceAxes, 2);
    sead::Vector3f move;
    move.setMul(normal, 0.05f);
    CollisionShapeSphere sphere;
    sead::Vector3f offset;
    offset.setMul(normal, 0.05f);
    sphere.mPosition.setSub(tracer->mTracePosition, offset);
    sphere.mRadius = radius;

    sead::BoundBox3f push;
    push.mMin.x = push.mMin.y = push.mMin.z = 0.0f;
    push.mMax.x = push.mMax.y = push.mMax.z = 0.0f;
    sead::Vector3f sum;
    for (s32 i = 0; i < tracer->mWork->mPolygons.mPtrNum; i++) {
        const WallPolygon* polygon = tracer->mWork->mPolygons.at(i);
        if (tracer->mPolygon != polygon) addPush(&push, polygon, sphere, move, normal);
    }
    sum.setAdd(push.mMin, push.mMax);
    if (dot(sum, normal) < -0.01f) return false;
    for (s32 i = 0; i < tracer->mOtherPolygons->mPtrNum; i++) addPush(&push, tracer->mOtherPolygons->at(i), sphere, move, normal);
    sum.setAdd(push.mMin, push.mMax);
    return dot(sum, normal) >= -0.01f;
}

static void setModelMatrix(ActorModel* model, const WallTracer* tracer)
{
    model->mFlags |= 0x40000000;
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 3; j++) model->mMatrix.m[i][j] = tracer->mTraceAxes.m[j][i];
    }
    model->mMatrix.m[0][3] = tracer->mTracePosition.x;
    model->mMatrix.m[1][3] = tracer->mTracePosition.y;
    model->mMatrix.m[2][3] = tracer->mTracePosition.z;
}

static DynamicMesh* startMesh(DynamicMeshModel* model)
{
    model->mCurrentBuffer = 1 - model->mCurrentBuffer;
    model->mBuffers[safeIndex(model->mCurrentBuffer, 2)].getMesh(model->mMesh, 0);
    DynamicMesh* mesh = model->mMesh;
    mesh->mTriangleNum = 0;
    mesh->mNormalNum = 0;
    mesh->mTexCoordNum = 0;
    return mesh;
}

static void collectClipTriangles(const sead::PtrArray<WallPolygon>& polygons)
{
    sWallTracerWork->mClipTriangleNum = 0;
    for (s32 i = 0; i < polygons.mPtrNum; i++) {
        WallTracerWork* work = sWallTracerWork;
        ClipTriangle* clipTriangle = work->mClipTriangleNum >= work->mClipTriangleMax ? NULL : &work->mClipTriangles[work->mClipTriangleNum++];
        const CollisionTriangle& triangle = polygons.at(i)->mTriangle;
        clipTriangle->mTriangle.mKclTriangle.mData = triangle.mKclTriangle.mData;
        clipTriangle->mTriangle.mKclTriangle.mPrism = triangle.mKclTriangle.mPrism;
        memcpy(&clipTriangle->mTriangle.mPosition, &triangle.mPosition, 0x48);
        getCorners(clipTriangle->mCorners, clipTriangle->mTriangle);
        if ((sNoCornerPointsGuard & 1) == 0 && __cxa_guard_acquire(&sNoCornerPointsGuard) != 0) {
            for (s32 j = 0; j < 3; j++) sNoCornerPoints[j] = sVector2Zero;
        }
        memcpy(clipTriangle->mCornerPoints, sNoCornerPoints, sizeof(clipTriangle->mCornerPoints));
        clipTriangle->unkA4 = 0;
    }
}

static FrescoSegment* segmentAt(const WallTracer* tracer, s32 index)
{
    return (u32)tracer->mSegmentNum > (u32)index ? &tracer->mSegments[index] : tracer->mSegments;
}

static DynamicMeshTriangle* triangleAt(const DynamicMesh* mesh, s32 index)
{
    return (u32)mesh->mTriangleNum > (u32)index ? &mesh->mTriangles[index] : mesh->mTriangles;
}

static s32 triangleStartAt(s32 index)
{
    return (u32)sTriangleStarts.mNum > (u32)index ? sTriangleStarts.mValues[index] : sTriangleStarts.mValues[0];
}

static f32 calcDistanceInSegment(const FrescoSegment* segment, const sead::Vector3f& point)
{
    sead::Vector3f offset;
    offset.setSub(point, segment->mIsStartAdjusted ? segment->mTopStart : segment->mStartCorner);
    return dot(segment->mDirection, offset);
}

static void setPlane(ClipPlane* plane, const sead::Vector3f& position, const sead::Vector3f& normal)
{
    plane->mPosition = position;
    plane->mNormal = normal;
}

// The planes around the part of the picture that is on one segment.
static void setSegmentPlanes(ClipPlane* planes, FrescoSegment* segment)
{
    sead::Vector3f edge, normal;
    if (!segment->mIsEndAdjusted) {
        normal = segment->mDirection;
        negate(&normal);
    } else {
        edge.setSub(segment->mTopEnd, segment->mEndCorner);
        if (segment->mIsBottom) {
            crossProduct(&normal, &segment->mNormal, &edge);
        } else {
            crossProduct(&normal, &edge, &segment->mNormal);
        }
        normal.normalize();
    }
    setPlane(&planes[0], segment->mEndCorner, normal);

    if (!segment->mIsStartAdjusted) {
        normal = segment->mDirection;
    } else {
        edge.setSub(segment->mTopStart, segment->mStartCorner);
        if (segment->mIsBottom) {
            crossProduct(&normal, &edge, &segment->mNormal);
        } else {
            crossProduct(&normal, &segment->mNormal, &edge);
        }
        normal.normalize();
    }
    setPlane(&planes[1], segment->mStartCorner, normal);

    const f32 cThickness = 0.005f;
    sead::Vector3f offset, position;
    offset.setMul(segment->mNormal, cThickness);
    position.setAdd(segment->mEndCorner, offset);
    normal = segment->mNormal;
    negate(&normal);
    setPlane(&planes[4], position, normal);
    offset.setMul(segment->mNormal, cThickness);
    position.setSub(segment->mStartCorner, offset);
    setPlane(&planes[5], position, segment->mNormal);
}

static f32 interpolate(f32 x, f32 startX, f32 endX, f32 start, f32 end)
{
    const f32 length = endX - startX;
    return length == 0.0f ? start : (end - start) * (x - startX) / length + start;
}

// Cuts the picture out of the walls, one segment after the other, and lays the texture along them.
static void makeMesh(WallTracer* tracer, WallTraceArg* arg, DynamicMesh* mesh)
{
    if (tracer->mSegmentNum == 0) return;
    const f32 height = tracer->mHeight * arg->mSteepness;

    // The ends of the segment, the top, the bottom, in front of the wall and behind it.
    ClipPlane planes[6];
    sead::Vector3f offset, position, down;
    offset.setMul(sead::Vector3f::ey, cBottomMargin);
    position.setSub(tracer->mTracePosition, offset);
    setPlane(&planes[3], position, sead::Vector3f::ey);
    offset.setMul(sead::Vector3f::ey, height);
    position.setAdd(tracer->mTracePosition, offset);
    down = sead::Vector3f::ey;
    negate(&down);
    setPlane(&planes[2], position, down);
    const f32 bottomY = planes[3].mPosition.y;
    const f32 topY = planes[2].mPosition.y - 0.0001f;

    if ((sTriangleStartsGuard & 1) == 0 && __cxa_guard_acquire(&sTriangleStartsGuard) != 0) {
        sTriangleStarts.mMax = 32;
        sTriangleStarts.mValues = sTriangleStartBuffer;
    }
    sTriangleStarts.mNum = 0;

    f32 topLength = 0.0f;
    f32 bottomLength = 0.0f;
    for (s32 i = 0; i < tracer->mSegmentNum; i++) {
        FrescoSegment* segment = segmentAt(tracer, i);
        setSegmentPlanes(planes, segment);
        const s32 firstTriangle = mesh->mTriangleNum;
        if (sTriangleStarts.mNum < sTriangleStarts.mMax) sTriangleStarts.mValues[sTriangleStarts.mNum++] = firstTriangle;
        for (s32 j = 0; j < sWallTracerWork->mClipTriangleNum; j++) sWallTracerWork->mClipTriangles[j].clip(mesh, planes, 6, 0.0001f, false);
        mesh->keepFacing(&segment->mNormal, firstTriangle, 0.1f);

        const f32 length = segment->mEndU - segment->mStartU;
        segment->mTopStartDistance = segment->mTopEndDistance = length;
        segment->mStartDistance = segment->mEndDistance = length;
        segment->mTopStartU = topLength;
        segment->mStartU = bottomLength;

        bool reachesTop = false;
        f32 minY = cMax;
        f32 start = cMax;
        f32 end = -cMax;
        for (s32 j = firstTriangle; j < mesh->mTriangleNum; j++) {
            const DynamicMeshTriangle* triangle = triangleAt(mesh, j);
            for (s32 k = 0; k < 3; k++) {
                const sead::Vector3f& point = triangle->mPoints[k];
                if (point.y >= topY) {
                    reachesTop = true;
                    const f32 distance = calcDistanceInSegment(segment, point);
                    if (end < distance) segment->mTopEndDistance = end = distance;
                    if (start > distance) segment->mTopStartDistance = start = distance;
                }
                if (point.y < minY) minY = point.y;
            }
        }
        if (isNearZero(end - start, 0.0001f)) reachesTop = false;
        if (reachesTop) {
            topLength += end - start;
            segment->mTopEndU = topLength;
        } else {
            segment->mTopStartDistance = 0.0f;
            segment->mTopEndDistance = 0.0f;
            segment->mTopEndU = segment->mTopStartU;
        }
        segment->mReachesTop = reachesTop;

        bool reachesBottom = false;
        start = cMax;
        end = -cMax;
        if (!(absolute(bottomY - minY) >= cBottomMargin)) {
            for (s32 j = firstTriangle; j < mesh->mTriangleNum; j++) {
                const DynamicMeshTriangle* triangle = triangleAt(mesh, j);
                for (s32 k = 0; k < 3; k++) {
                    const sead::Vector3f& point = triangle->mPoints[k];
                    if (point.y <= minY + cBottomMargin) {
                        reachesBottom = true;
                        const f32 distance = calcDistanceInSegment(segment, point);
                        if (end < distance) segment->mEndDistance = end = distance;
                        if (start > distance) segment->mStartDistance = start = distance;
                    }
                }
            }
        }
        if (reachesBottom) {
            bottomLength += end - start;
            segment->mEndU = bottomLength;
        } else {
            segment->mStartDistance = 0.0f;
            segment->mEndDistance = segment->mIsTriangle ? 0.0f : calcDistanceInSegment(segment, segment->mEndCorner);
            segment->mEndU = bottomLength + segment->mEndDistance;
        }
    }

    if (bottomLength <= 0.0f) bottomLength = tracer->mWidth;
    if (topLength <= 0.0f) topLength = tracer->mWidth;
    const f32 topRate = 1.0f / topLength;
    const f32 bottomRate = 1.0f / bottomLength;
    const f32 rightU = 0.5f + arg->mRightTexture * 0.5f;
    const f32 leftU = 0.5f - arg->mLeftTexture * 0.5f;
    for (s32 i = 0; i < tracer->mSegmentNum; i++) {
        FrescoSegment* segment = segmentAt(tracer, i);
        const s32 endTriangle = i == tracer->mSegmentNum - 1 ? mesh->mTriangleNum : triangleStartAt(i + 1);
        segment->mStartU *= bottomRate;
        segment->mEndU *= bottomRate;
        segment->mTopStartU *= topRate;
        segment->mTopEndU *= topRate;

        f32 startY = bottomY;
        f32 endY = bottomY + height + cBottomMargin;
        if (segment->mReachesTop) {
            if (segment->mIsTriangle) startY = segment->mTopStart.y;
        } else {
            const f32 y = segment->mIsBottom ? segment->mTopStart.y : segment->mEndCorner.y;
            endY = segment->mIsBottom ? segment->mTopEnd.y : segment->mStartCorner.y;
            if (y < endY) endY = y;
        }
        for (s32 j = triangleStartAt(i); j < endTriangle; j++) {
            const DynamicMeshTriangle* triangle = triangleAt(mesh, j);
            DynamicMeshTexCoords* texCoords = mesh->mTexCoordNum >= mesh->mTexCoordNumMax ? NULL : &mesh->mTexCoords[mesh->mTexCoordNum++];
            for (s32 k = 0; k < 3; k++) {
                const sead::Vector3f& point = triangle->mPoints[k];
                const f32 distance = calcDistanceInSegment(segment, point);
                const f32 bottomU = interpolate(distance, segment->mStartDistance, segment->mEndDistance, segment->mStartU, segment->mEndU);
                const f32 topU = interpolate(distance, segment->mTopStartDistance, segment->mTopEndDistance, segment->mTopStartU, segment->mTopEndU);
                const f32 u = interpolate(point.y, startY, endY, bottomU, topU);
                texCoords->mPoints[k].x = leftU + (rightU - leftU) * u;
                texCoords->mPoints[k].y = (point.y - bottomY) * (1.0f / (height + cBottomMargin));
            }
        }
    }
}

// The picture stays as it is; only the model moves.
static void moveModel(WallTracer* tracer, WallTraceArg* arg, DynamicMesh* mesh)
{
    tracer->mTraceAxes = arg->mAxes;
    const sead::Vector3f lastPosition = tracer->mTracePosition;
    sead::Vector3f position, move;
    position.setAdd(arg->mPosition, arg->mOffset);
    tracer->mTracePosition = position;
    move.setMul(row(tracer->mTraceAxes, 0), arg->mMove.x);
    tracer->mTracePosition.setAdd(tracer->mTracePosition, move);
    move.setMul(row(tracer->mTraceAxes, 1), arg->mMove.y);
    tracer->mTracePosition.setAdd(tracer->mTracePosition, move);
    tracer->mPosition = tracer->mTracePosition;
    tracer->mAxes = tracer->mTraceAxes;
    tracer->mSideNormals[1] = row(tracer->mTraceAxes, 2);
    tracer->mSideNormals[0] = tracer->mSideNormals[1];
    setModelMatrix(arg->mModel, tracer);
    move.setSub(tracer->mTracePosition, lastPosition);
    mesh->translate(&move);
}

void WallTracer::trace(WallTraceArg* arg)
{
    const u8 lastResult = mResult;
    if (arg->mKeepsMesh && lastResult) {
        DynamicMesh* mesh = ((DynamicMeshModel*)arg->mModel)->swapBuffers();
        if (mesh->mTriangleNum != 0) {
            moveModel(this, arg, mesh);
            return;
        }
    }

    ScopedFlag ignoresObstacles(&mIgnoresObstacles, arg->mIgnoresObstacles && lastResult);
    clearPolygons(&sWallTracerWork->mPolygons, &sWallTracerWork->mFreePolygons);
    clearPolygons(&sWallTracerWork->mBodyPolygons, &sWallTracerWork->mFreeBodyPolygons);
    sWallTracerWork->mClipTriangleNum = 0;

    const sead::Vector3f lastPosition = mPosition;
    const sead::Matrix33f lastAxes = mAxes;
    mTraceAxes = arg->mAxes;
    sead::Vector3f start;
    start.setAdd(arg->mPosition, arg->mOffset);
    mTracePosition = start;
    mWidth = arg->mRightWidth + arg->mLeftWidth;
    mHeight = arg->mHeight;
    mIgnoredActors = arg->mIgnoredActorNum == 0 ? NULL : (sead::PtrArrayImpl*)&arg->mIgnoredActorNum;
    mSidePolygons.clear();
    mUpPolygons.clear();
    mResult = 0;
    mActorId = arg->mActorId ? *arg->mActorId : 0;
    mPolygonIndex = arg->mPolygonIndex ? *arg->mPolygonIndex : -1;
    mHasHeightOffset = false;
    mIsWallUnknown = !arg->mActorId || !arg->mPolygonIndex;
    mMovedLength = 0.0f;
    mPolygon = NULL;

    const f32 reach = mWidth * arg->mRangeRate;
    resetBox(&mRange);
    sead::Vector3f corner;
    corner.x = reach;
    corner.y = arg->mMove.y > 0.0f ? arg->mHeight + arg->mMove.y * 1.1f : arg->mHeight;
    corner.z = reach;
    mRange.merge(&corner);
    corner.x = -reach;
    corner.y = arg->mMove.y < 0.0f ? arg->mMove.y * 1.1f : 0.0f;
    corner.z = -reach;
    mRange.merge(&corner);
    mRange.mMin.x += mTracePosition.x;
    mRange.mMin.y += mTracePosition.y;
    mRange.mMin.z += mTracePosition.z;
    mRange.mMax.x += mTracePosition.x;
    mRange.mMax.y += mTracePosition.y;
    mRange.mMax.z += mTracePosition.z;
    mWork = sWallTracerWork;
    mOtherPolygons = &sWallTracerWork->mBodyPolygons;
    mUnusedPolygons.mPtrNum = 0;

    sead::Vector3f center;
    center.x = (mRange.mMin.x + mRange.mMax.x) * 0.5f;
    center.y = (mRange.mMin.y + mRange.mMax.y) * 0.5f;
    center.z = (mRange.mMin.z + mRange.mMax.z) * 0.5f;
    const f32 sizeX = (mRange.mMax.x - mRange.mMin.x) * 0.5f;
    const f32 sizeY = (mRange.mMax.y - mRange.mMin.y) * 0.5f;
    const f32 sizeZ = (mRange.mMax.z - mRange.mMin.z) * 0.5f;
    f32 radius = sizeX > sizeY ? sizeX : sizeY;
    if (!(radius > sizeZ)) radius = sizeZ;
    mRangeCenter = center;
    mRangeRadius = radius;

    if (arg->mAreaWalls) {
        for (s32 i = 0; i < arg->mAreaWalls->mNum; i++) {
            const AreaWall& wall = arg->mAreaWalls->mWalls[i];
            if (!isNear(wall.mTriangle, mRangeCenter, mRangeRadius)) continue;
            WallPolygon* polygon = addPolygon(mWork);
            if (!mPolygon && wall.mOwnerId == mActorId && wall.mTriangle.mKclTriangle.mPrismIndex == mPolygonIndex) mPolygon = polygon;
            setPolygon(polygon, wall);
        }
    } else {
        WallTracerPolygonDelegate polygonDelegate;
        polygonDelegate.mOwner = this;
        (void (WallTracer::*&)(KclShape*, s32, s32))polygonDelegate.mFunction = &WallTracer::addKclPolygon;
        sCollisionMgr->visitPolygons(&center, (KclPolygonDelegate*)&polygonDelegate, 0x1F, radius, reach, 0xF, arg->mIsCacheUsed);
    }
    WallTracerShapeDelegate shapeDelegate;
    shapeDelegate.mOwner = this;
    (void (WallTracer::*&)(CollisionShape*, s32*))shapeDelegate.mFunction = &WallTracer::addShapePolygons;
    sCollisionMgr->visitShapes(&center, (CollisionShapeDelegate*)&shapeDelegate, 0x1F, radius, 0.0f, 0xF);
    if (mWork->mPolygons.mPtrNum == 0) return;

    CollisionShapeSphere sphere;
    sphere.mPosition = mTracePosition;
    sphere.mRadius = arg->mReach;
    sead::Vector3f position, normal;
    if (mPolygon) {
        if (!findPolygonAgain(this, &position, &normal, &sphere)) {
            mPolygon = NULL;
            turnAround(this);
        }
    } else if (arg->mActorId && *arg->mActorId != 0) {
        turnAround(this);
    }
    if (!mPolygon) {
        WallPolygon* nearest = findNearestPolygon(this, &position, &normal, &sphere, arg->mApproach);
        if (!nearest) return;
        mPolygon = nearest;
    }
    mTracePosition = position;
    turnAxesTo(this, normal);

    if (!isNearZero(arg->mMove.y, cMinMove)) moveUp(this, arg->mMove.y);
    if (!findTop(this)) return;
    mHasHeightOffset = !isNearZero(arg->mOffset.y, cMinMove);

    for (s32 i = 0; i < mWork->mPolygons.mPtrNum;) {
        const WallPolygon* polygon = mWork->mPolygons.at(i);
        if (isInRange(mRange, polygon->mTriangle)) {
            i++;
            continue;
        }
        if (mPolygon == polygon) return;
        removePolygon(&mWork->mPolygons, &mWork->mFreePolygons, i);
    }
    for (s32 i = 0; i < mOtherPolygons->mPtrNum;) {
        if (isInRange(mRange, mOtherPolygons->at(i)->mTriangle)) {
            i++;
        } else {
            removePolygon(mOtherPolygons, &mWork->mFreeBodyPolygons, i);
        }
    }

    if (!isNearZero(arg->mMove.x, cMinMove)) {
        moveSideways(this, arg->mMove.x);
        mIsMovingRight = arg->mMove.x > 0.0f;
    }
    mSegmentNum = 0;
    mTopSegmentNum = 0;
    const bool hasModel = arg->mModel != NULL;
    const f32 rest = mIsMovingRight ? traceRightFirst(false, hasModel, arg->mRightWidth, arg->mLeftWidth)
                                    : traceLeftFirst(false, hasModel, arg->mLeftWidth, arg->mRightWidth);
    if (rest > cMinMove) {
        mPosition = lastPosition;
        mAxes = lastAxes;
        mResult = lastResult ? 2 : 0;
        mActorId = arg->mActorId ? *arg->mActorId : 0;
        mPolygonIndex = arg->mPolygonIndex ? *arg->mPolygonIndex : -1;
        return;
    }

    mResult = 1;
    mActorId = mTraceActorId;
    mPolygonIndex = mPolygon->mTriangle.mKclTriangle.mPrismIndex;
    mPosition = mTracePosition;
    mAxes = mTraceAxes;
    u16 attribute = mPolygon->mTriangle.mAttribute;
    if ((attribute & cAttributeMask_Wall) != cWallAttribute_NoExit && !isExitFree(this, arg->mExitRadius)) {
        attribute = attribute & cAttributeMask_Kind | cWallAttribute_NoExit;
    }
    mAttribute = attribute;

    if (arg->mModel) {
        DynamicMesh* mesh = startMesh((DynamicMeshModel*)arg->mModel);
        collectClipTriangles(mWork->mPolygons);
        makeMesh(this, arg, mesh);
        setModelMatrix(arg->mModel, this);
        if (arg->mIsOnWall) mesh->smoothNormals(0.005f);
    }
}

void WallTracer::clearActor()
{
    mActorId = 0;
    mPolygonIndex = -1;
}

FrescoSegment::FrescoSegment()
{
    mCornerLength = 0.0f;
    mStartU = 0.0f;
    mEndU = 0.0f;
    mTopStartU = 0.0f;
    mTopEndU = 0.0f;
    mIsRight = 1;
    mIsStartAdjusted = false;
    mIsEndAdjusted = false;
}

void FrescoSegment::copyFrom(FrescoSegment* other)
{
    mDirection = other->mDirection;
    mUp = other->mUp;
    mNormal = other->mNormal;
    mStart = other->mStart;
    mEnd = other->mEnd;
    mStartCorner = other->mStartCorner;
    mEndCorner = other->mEndCorner;
    mTopStart = other->mTopStart;
    mTopEnd = other->mTopEnd;
    mCornerLength = other->mCornerLength;
    mStartU = other->mStartU;
    mEndU = other->mEndU;
    mTopStartU = other->mTopStartU;
    mTopEndU = other->mTopEndU;
    mTopStartDistance = other->mTopStartDistance;
    mTopEndDistance = other->mTopEndDistance;
    mStartDistance = other->mStartDistance;
    mEndDistance = other->mEndDistance;
    mIsRight = (u8)other->mIsRight;
    mIsStartAdjusted = other->mIsStartAdjusted;
    mIsEndAdjusted = other->mIsEndAdjusted;
    mIsBottom = other->mIsBottom;
    mHasStartCorner = other->mHasStartCorner;
    mHasEndCorner = other->mHasEndCorner;
    mReachesTop = other->mReachesTop;
    mIsTriangle = other->mIsTriangle;
    mHasNoTop = other->mHasNoTop;
}

WallStepResult::WallStepResult()
{
    mRest = 0.0f;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mPosition.x = sead::Vector3f::zero.x;
    mPosition.y = y;
    mPosition.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mDirection.x = sead::Vector3f::zero.x;
    mDirection.y = y2;
    mDirection.z = z2;
    mTopPosition = NULL;
    mPolygon = NULL;
    mSegments = NULL;
    mStepNum = 0;
    mTurns = NULL;
}

WallTracer::WallTracer()
{
    f32 x;
    __aeabi_vec_ctor_nocookie_nodtor(&mSidePolygons, (void*)&func_006874EC, 16, 2);
    mRange.mMin.x = 3.40282347e38f;
    mRange.mMin.y = 3.40282347e38f;
    mRange.mMin.z = 3.40282347e38f;
    mRange.mMax.x = -3.40282347e38f;
    mRange.mMax.y = -3.40282347e38f;
    mRange.mMax.z = -3.40282347e38f;
    mRangeCenter = *&sead::Vector3f::zero;
    mRangeRadius = 0.0f;
    mSegmentNum = 0;
    mSegmentMax = 0x30;
    mSegments = NULL;
    if (mSegmentBuffer) mSegments = &mSegmentBuffer[0];
    mTopSegmentNum = 0;
    mTopSegmentMax = 0x30;
    mTopSegments = NULL;
    if (mTopSegmentBuffer) mTopSegments = &mTopSegmentBuffer[0];
    mTraceActorId = 0;
    mActorId = 0;
    mAttribute = 0x1F;
    mUnusedPolygons.mPtrNum = 0;
    mUnusedPolygons.mPtrNumMax = 0;
    mUnusedPolygons.mPtrs = NULL;
    mUnusedPolygons.setBuffer(128, (void*)mUnusedPolygonBuffer);
    mIsMovingRight = true;
    field<u8>(this, (0x3DC0 | 0x3DC0 >> 0xD)) = 0;
    mSidePolygons.mOffset = 0x70;
    mUpPolygons.mOffset = 0x78;
    mSegmentNum = 0;
}

StageLocation::StageLocation()
{
    mCourse = cCourse_FieldLight;
    mStage = 0;
    mEntrance = 0;
    mHasEntrance = false;
}

bool DemoActorBase::createModel(const sead::SafeString& name)
{
    s32 createArg[15];
    s32 isCreated;
    ModelData* modelData = mResource->findModel(name);
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mModelData = modelData;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->mModelKind = 0;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
    mModel = actorModel;
    if (actorModel) {
        EventPlayer* eventPlayer = getEventPlayer();
        if (eventPlayer) eventPlayer->mModel = mModel;
        s32 rootJoint = mModel->findJoint("skl_root");
        if (rootJoint - 0xFF00 != 0xFF) mCenterNode = rootJoint;
        if (mModel) {
            isCreated = 1;
            return isCreated;
        }
    }
    isCreated = 0;
    return isCreated;
}

void DemoActorBase::setBaseAnimSpeed(f32 speed)
{
    Animator* baseAnimator = mBaseAnimator;
    if (baseAnimator) baseAnimator->mTracks->mSpeed = speed;
}

void DemoActorBase::playMaterialAnim(s32 index, s32 frame)
{
    f32 speed;
    AnimTrack* tracks;
    mIsMaterialPlaying = true;
    AnimRequest request(index, 0, false);
    mMaterialAnimator->play(&request);
    if (frame < 0) {
        speed = 1.0f;
        tracks = mMaterialAnimator->mTracks;
    } else {
        AnimTrack* tracks2 = mMaterialAnimator->mTracks;
        if (tracks2->mFrame != (f32)frame) {
            tracks2->mFrame = (f32)frame;
            tracks2->mIsFrameSet = true;
        }
        speed = 0.0f;
        tracks = mMaterialAnimator->mTracks;
    }
    tracks->mSpeed = speed;
}
