#include "Collision/WallTracerStepRight.hpp"

#include "Collision/CollisionTriangle.hpp"
#include "Collision/FrescoSegmentArray.hpp"
#include "Collision/WallCandidateArray.hpp"
#include "Collision/WallStepState.hpp"
#include "Collision/WallTracerCompare.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Collision/WallTracerWork.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Math/Orthonormalize.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Like stepRightAnyHeight, but where it ends, the wall must also be as high as the painting; at a slanted edge it goes back to where the wall is high enough.
WallStepState WallTracer::stepRight(WallStepResult* result, WallStep* step)
{
    s32 b460[252];
    s32 m;
    f32 side2;
    f32 side;
    s32 candidate;
    s32 neighbor;
    WallTurn* wallTurn;
    s32 state;
    f32 x29;
    s32 v40;
    s32 polygonIndex2;
    s32 v44;
    WallStepState upState2;
    s32 upTopPosition;
    s32 topPosition;
    FrescoSegmentArray* segments5;
    sead::OffsetListHead* polygons5;
    sead::ListNode* stepNode;
    s32 reachesLength;
    WallPolygon* hitPolygon;
    f32 otherDistance;
    f32 restLength;
    s32 v66;
    f32 y;
    s32 v67;
    sead::OffsetListHead* polygons;
    sead::OffsetListHead* polygons2;
    sead::OffsetListHead* polygons3;
    s32 offset;
    if (result) result->mStepNum++;
    sead::Vector3f* flatNormal = NULL;
    copy<3>((void*)((s32)b460 + 0x238), (void*)&sead::Vector3f::zero);
    copy<3>((void*)((s32)b460 + 0x244), (void*)&sead::Vector3f::ex);
    s32 x = bits(sead::Vector3f::zero.x);
    s32 z = bits(sead::Vector3f::zero.z);
    field<s32>(b460, 0x254) = bits(sead::Vector3f::zero.y);
    field<s32>(b460, 0x250) = x;
    field<s32>(b460, 0x258) = z;
    s32 x2 = bits(sead::Vector3f::ex.x);
    sead::Vector3f* vector3f2 = data_007A9234;
    field<s32>(b460, 0x264) = (s32)data_007A9238;
    field<s32>(b460, 0x25C) = x2;
    field<s32>(b460, 0x260) = (s32)vector3f2;
    field<s32>(b460, 0x238) = bits(step->mPosition.x);
    field<s32>(b460, 0x23C) = bits(step->mPosition.y);
    field<s32>(b460, 0x240) = bits(step->mPosition.z);
    field<s32>(b460, 0x244) = bits(step->mDirection.x);
    field<s32>(b460, 0x248) = bits(step->mDirection.y);
    field<s32>(b460, 0x24C) = bits(step->mDirection.z);
    new ((void*)((s32)b460 + 32)) WallCandidateArray();
    field<s32>(b460, 0x340) = 0;
    field<s32>(b460, 0x304) = 0;
    ((sead::Vector3f*)((s32)b460 + 8))->setMul(step->mNormal, 0.01f);
    copy<3>((void*)((s32)b460 + 0x2BC), (void*)((s32)b460 + 8));
    ((sead::Vector3f*)((s32)b460 + 8))->setAdd(step->mPosition, *(sead::Vector3f*)((s32)b460 + 0x2BC));
    copy<3>((void*)((s32)b460 + 0x14), (void*)((s32)b460 + 8));
    ((sead::Vector3f*)((s32)b460 + 4))->setMul(*(sead::Vector3f*)mTraceAxes.m[1], 0.01f);
    copy<3>((void*)((s32)b460 + 0x2C8), (void*)((s32)b460 + 4));
    ((sead::Vector3f*)b460)->setAdd(*(sead::Vector3f*)((s32)b460 + 0x14), *(sead::Vector3f*)((s32)b460 + 0x2C8));
    copy<3>((void*)((s32)b460 + 0x250), b460);
    field<s32>(b460, 0x25C) = bits(step->mDirection.x);
    field<s32>(b460, 0x260) = bits(step->mDirection.y);
    field<s32>(b460, 0x264) = bits(step->mDirection.z);
    field<s32>(b460, 0x284) = 0;
    ((sead::Vector3f*)((s32)b460 + 8))->setMul(step->mNormal, 0.01f);
    copy<3>((void*)((s32)b460 + 0x324), (void*)((s32)b460 + 8));
    ((sead::Vector3f*)((s32)b460 + 8))->setAdd(step->mPosition, *(sead::Vector3f*)((s32)b460 + 0x324));
    copy<3>((void*)((s32)b460 + 0x250), (void*)((s32)b460 + 8));
    field<s32>(b460, 0x25C) = bits(step->mDirection.x);
    field<s32>(b460, 0x260) = bits(step->mDirection.y);
    field<s32>(b460, 0x264) = bits(step->mDirection.z);
    WallPolygon* polygon = step->mPolygon;
    f32 length = step->mLength;
    field<s32>(b460, 0x288) = 1;
    f32 x24 = field<f32>(b460, 0x244);
    f32 x25 = field<f32>(b460, 0x248);
    f32 x26 = field<f32>(b460, 0x24C);
    field<s32>(b460, 0x360) = (s32)b460 + 0x238;
    field<s32>(b460, 0xC) = (s32)&polygon->mTriangle.mPosition;
    f32 x27 = polygon->mTriangle.mNormal.x;
    y = polygon->mTriangle.mNormal.y;
    f32 z2 = polygon->mTriangle.mNormal.z;
    f32 x28 = x24 * x27 + x25 * y + x26 * z2;
    if (!(-0.01f <= x28) || !(x28 <= 0.01f)) {
        x29 = (x27 * polygon->mTriangle.mPosition.x + y * polygon->mTriangle.mPosition.y + z2 * polygon->mTriangle.mPosition.z - (x27 * field<f32>(b460, 0x238) + y * field<f32>(b460, 0x23C) + z2 * field<f32>(b460, 0x240))) / x28;
        if (x29 - length > 0.01f || x29 < -0.01f) goto L166;
        sead::Vector3f* vector3f3 = (sead::Vector3f*)field<s32>(b460, 0x360);
        ((sead::Vector3f*)((s32)b460 + 0x278))->setMul(*(sead::Vector3f*)((s32)b460 + 0x244), x29);
        copy<3>((void*)((s32)b460 + 0x308), (void*)((s32)b460 + 0x278));
        ((sead::Vector3f*)((s32)b460 + 0x278))->setAdd(*vector3f3, *(sead::Vector3f*)((s32)b460 + 0x308));
        sead::Vector3f* vector3f4 = (sead::Vector3f*)field<s32>(b460, 0xC);
        copy<3>((void*)((s32)b460 + 0x268), (void*)((s32)b460 + 0x278));
        ((sead::Vector3f*)((s32)b460 + 0x278))->setSub(*(sead::Vector3f*)((s32)b460 + 0x268), *vector3f4);
        f32 x41 = field<f32>(b460, 0x278);
        f32 x42 = field<f32>(b460, 0x27C);
        f32 x43 = field<f32>(b460, 0x280);
        if (x41 * polygon->mTriangle.mEdgeNormalA.x + x42 * polygon->mTriangle.mEdgeNormalA.y + x43 * polygon->mTriangle.mEdgeNormalA.z > 0.01f || x41 * polygon->mTriangle.mEdgeNormalB.x + x42 * polygon->mTriangle.mEdgeNormalB.y + x43 * polygon->mTriangle.mEdgeNormalB.z > 0.01f || x41 * polygon->mTriangle.mEdgeNormalC.x + x42 * polygon->mTriangle.mEdgeNormalC.y + x43 * polygon->mTriangle.mEdgeNormalC.z > polygon->mTriangle.mHeight + 0.01f) goto L166;
    } else {
        ((sead::Vector3f*)((s32)b460 + 0x278))->setSub(*(sead::Vector3f*)((s32)b460 + 0x238), *(sead::Vector3f*)field<s32>(b460, 0xC));
        f32 x48 = field<f32>(b460, 0x278);
        f32 x49 = field<f32>(b460, 0x27C);
        f32 x50 = field<f32>(b460, 0x280);
        f32 normalDistance = x48 * polygon->mTriangle.mNormal.x + x49 * polygon->mTriangle.mNormal.y + x50 * polygon->mTriangle.mNormal.z;
        if (!(normalDistance >= -0.01f) || !(normalDistance <= 0.01f)) {
            x29 = -3.40282347e38f;
        } else {
            x29 = 0.0f;
            field<s32>(b460, 0x268) = (s32)&polygon->mTriangle.mEdgeNormalA;
            field<s32>(b460, 0x26C) = (s32)&polygon->mTriangle.mEdgeNormalB;
            field<s32>(b460, 0x270) = (s32)&polygon->mTriangle.mEdgeNormalC;
            for (s32 i = 0; i < 3; i++) {
                s32 v = field<s32>(b460, i * 4 + 0x268);
                f32 x52 = field<f32>(v, 0x0);
                f32 x53 = field<f32>(v, 0x4);
                f32 x54 = field<f32>(v, 0x8);
                f32 x55 = field<f32>(b460, 0x244) * x52 + field<f32>(b460, 0x248) * x53 + field<f32>(b460, 0x24C) * x54;
                if (!(-0.01f <= x55) || !(x55 <= 0.01f)) {
                    f32 edgeDistance = (i == 2 ? polygon->mTriangle.mHeight - (x52 * x48 + x53 * x49 + x54 * x50) : -(x52 * x48 + x53 * x49 + x54 * x50)) / x55;
                    if (!(edgeDistance < 0.0f) && !(edgeDistance < x29)) {
                        if (edgeDistance >= length) {
                            edgeDistance = length;
                            reachesLength = 1;
                        } else {
                            reachesLength = 0;
                        }
                        ((sead::Vector3f*)((s32)b460 + 0x344))->setMul(*(sead::Vector3f*)((s32)b460 + 0x244), edgeDistance);
                        copy<3>((void*)((s32)b460 + 0x330), (void*)((s32)b460 + 0x344));
                        ((sead::Vector3f*)((s32)b460 + 0x350))->setAdd(*(sead::Vector3f*)field<s32>(b460, 0x360), *(sead::Vector3f*)((s32)b460 + 0x330));
                        copy<3>((void*)((s32)b460 + 0x308), (void*)((s32)b460 + 0x350));
                        ((sead::Vector3f*)((s32)b460 + 0x28C))->setSub(*(sead::Vector3f*)((s32)b460 + 0x308), *(sead::Vector3f*)field<s32>(b460, 0xC));
                        s32 v3 = field<s32>(b460, 0x268);
                        f32 x68 = field<f32>(b460, 0x28C);
                        f32 x69 = field<f32>(b460, 0x290);
                        f32 x70 = field<f32>(b460, 0x294);
                        if (!(x68 * field<f32>(v3, 0x0) + x69 * field<f32>(v3, 0x4) + x70 * field<f32>(v3, 0x8) > 0.01f)) {
                            s32 v4 = field<s32>(b460, 0x26C);
                            if (!(x68 * field<f32>(v4, 0x0) + x69 * field<f32>(v4, 0x4) + x70 * field<f32>(v4, 0x8) > 0.01f)) {
                                s32 v5 = field<s32>(b460, 0x270);
                                if (!(x68 * field<f32>(v5, 0x0) + x69 * field<f32>(v5, 0x4) + x70 * field<f32>(v5, 0x8) > polygon->mTriangle.mHeight + 0.01f)) {
                                    x29 = edgeDistance;
                                    if (reachesLength != 0) break;
                                }
                            }
                        }
                    }
                }
            }
            if (x29 == 0.0f) goto L166;
        }
    }
    if (bits(x29) + 0x800001 != 0 && x29 >= 0.001f) goto L169;
L166:;
    x29 = 0.0f;
    field<s32>(b460, 0x288) = 0;
L169:;
    field<s32>(b460, 0x280) = (s32)&mUnusedPolygonBuffer[80];
    bool v6 = mHasHeightOffset;
    if (v6) {
        hitPolygon = (WallPolygon*)field<s32>(b460, 0x304);
    } else {
        hitPolygon = findHitPolygon((f32*)((s32)b460 + 0x318), step->mPolygons, (sead::Ray3f*)((s32)b460 + 0x250), x29);
        field<s32>(b460, 0x304) = (s32)hitPolygon;
    }
    s32 fitsPolygon = field<s32>(b460, 0x288);
    if (((s32)hitPolygon | fitsPolygon) == 0) {
        if (!result || result->mStepNum != 1) {
            state = 3;
            return (WallStepState)state;
        }
        x29 = 0.0f;
        field<s32>(b460, 0x2D4) = field<s32>(b460, 0x238);
        field<s32>(b460, 0x2D8) = field<s32>(b460, 0x23C);
        field<s32>(b460, 0x2DC) = field<s32>(b460, 0x240);
    } else {
        if (field<s32>(b460, 0x304) != 0) {
            f32 hitDistance = field<f32>(b460, 0x318);
            if (x29 > hitDistance) {
                if (fitsPolygon != 0 && hitDistance == 0.0f && result->mStepNum > 1) {
                    field<f32>(b460, 0x318) = x29;
                } else {
                    if (field<u8>(field<s32>(b460, 0x280), 0xC4) == 0 && step->mLength - hitDistance > mRestTolerance) field<s32>(b460, 0x340) = 1;
                    x29 = hitDistance;
                }
            }
        }
        s32 j = 0;
        sead::PtrArray<WallPolygon>* otherPolygons = mOtherPolygons;
        f32 maxDistance = x29;
        s32 ptrNum = otherPolygons->mPtrNum;
        if (ptrNum > 0) {
            for (;;) {
                f32 x77 = field<f32>(b460, 0x260);
                f32 x78 = field<f32>(b460, 0x264);
                CollisionTriangle* otherTriangle = &((u32)ptrNum > (u32)j ? otherPolygons->unsafeAt(j) : NULL)->mTriangle;
                f32 x79 = otherTriangle->mNormal.x;
                f32 y2 = otherTriangle->mNormal.y;
                f32 z3 = otherTriangle->mNormal.z;
                f32 x80 = field<f32>(b460, 0x25C) * x79;
                f32 otherDot = x80 + x77 * y2 + x78 * z3;
                if (!(otherDot > 0.0f) && -otherDot >= 0.001f) {
                    field<s32>(b460, 0x4) = (s32)otherTriangle;
                    f32 x82 = x80 + x77 * y2 + x78 * z3;
                    if (!(-0.001f <= x82) || !(0.001f >= x82)) {
                        otherDistance = (x79 * otherTriangle->mPosition.x + y2 * otherTriangle->mPosition.y + z3 * otherTriangle->mPosition.z - (x79 * field<f32>(b460, 0x250) + y2 * field<f32>(b460, 0x254) + z3 * field<f32>(b460, 0x258))) / x82;
                        if (otherDistance - maxDistance <= 0.001f && !(otherDistance < 0.0f)) {
                            field<s32>(b460, 0x278) = (s32)b460 + 0x250;
                            ((sead::Vector3f*)((s32)b460 + 0x308))->setMul(*(sead::Vector3f*)((s32)b460 + 0x25C), otherDistance);
                            copy<3>((void*)((s32)b460 + 0x288), (void*)((s32)b460 + 0x308));
                            ((sead::Vector3f*)((s32)b460 + 0x330))->setAdd(*(sead::Vector3f*)field<s32>(b460, 0x278), *(sead::Vector3f*)((s32)b460 + 0x288));
                            copy<3>((void*)((s32)b460 + 0x268), (void*)((s32)b460 + 0x330));
                            ((sead::Vector3f*)((s32)b460 + 0x344))->setSub(*(sead::Vector3f*)((s32)b460 + 0x268), otherTriangle->mPosition);
                            f32 x95 = field<f32>(b460, 0x344);
                            f32 x96 = field<f32>(b460, 0x348);
                            s32 v10 = field<s32>(b460, 0x4) + 0x34;
                            f32 x97 = field<f32>(b460, 0x34C);
                            if (x95 * field<f32>(v10, 0x0) + x96 * field<f32>(v10, 0x4) + x97 * field<f32>(v10, 0x8) <= 0.001f) {
                                s32 v11 = field<s32>(b460, 0x4);
                                if (x95 * field<f32>(v11, 0x40) + x96 * field<f32>(v11, 0x44) + x97 * field<f32>(v11, 0x48) <= 0.001f) {
                                    s32 v12 = field<s32>(b460, 0x4);
                                    if (!(x95 * field<f32>(v12, 0x4C) + x96 * field<f32>(v12, 0x50) + x97 * field<f32>(v12, 0x54) > field<f32>(v12, 0x60) + 0.001f) && bits(otherDistance) + 0x800001 != 0) break;
                                }
                            }
                        }
                    }
                }
                ptrNum = otherPolygons->mPtrNum;
                j++;
                if (ptrNum <= j) goto L24A;
            }
            field<f32>(b460, 0x318) = otherDistance;
            if ((u32)otherPolygons->mPtrNum > (u32)j && otherPolygons->unsafeAt(j) && (field<u8>(field<s32>(b460, 0x280), 0xC4) != 0 || !(step->mLength - otherDistance > mRestTolerance))) {
                x29 = otherDistance;
                field<s32>(b460, 0x284) = 1;
            }
        }
    L24A:;
        ((sead::Vector3f*)((s32)b460 + 4))->setMul(*(sead::Vector3f*)((s32)b460 + 0x244), x29);
        copy<3>((void*)((s32)b460 + 0x324), (void*)((s32)b460 + 4));
        ((sead::Vector3f*)((s32)b460 + 0x2D4))->setAdd(*(sead::Vector3f*)((s32)b460 + 0x238), *(sead::Vector3f*)((s32)b460 + 0x324));
        f32 length2 = step->mLength;
        restLength = length2 - x29;
        s32 isBlocked = field<s32>(b460, 0x284);
        s32 isDone = !(-0.005f <= x29 - length2) || !(x29 - length2 <= 0.005f) ? 0 : 1;
        if ((isBlocked & ~isDone) != 0) goto L65C;
        if (isDone != 0) {
            new ((void*)((s32)b460 + 0x360)) WallStepResult();
            if (field<s32>(b460, 0x284) == 0) {
                field<f32>(b460, 0x360) = 0.0f;
            } else {
                field<f32>(b460, 0x360) = step->mLength - x29;
            }
            field<s32>(b460, 0x380) = (s32)step->mPolygon;
            field<s32>(b460, 0x364) = field<s32>(b460, 0x2D4);
            field<s32>(b460, 0x368) = field<s32>(b460, 0x2D8);
            field<s32>(b460, 0x36C) = field<s32>(b460, 0x2DC);
            field<s32>(b460, 0x370) = bits(step->mDirection.x);
            field<s32>(b460, 0x374) = bits(step->mDirection.y);
            field<s32>(b460, 0x378) = bits(step->mDirection.z);
            field<s32>(b460, 0x384) = (s32)result->mSegments;
            field<s32>(b460, 0x37C) = (s32)result->mTopPosition;
            new ((void*)((s32)b460 + 0x308)) WallStepResult();
            field<s32>(b460, 0x32C) = field<s32>(b460, 0x384);
            field<s32>(b460, 0x324) = field<s32>(b460, 0x37C);
            crossProduct((sead::Vector3f*)((s32)b460 + 0x350), (sead::Vector3f*)(field<s32>(b460, 0x380) + 0x30), (sead::Vector3f*)((s32)b460 + 0x370));
            ((sead::Vector3f*)((s32)b460 + 0x350))->normalize();
            s32 v58 = field<s32>(b460, 0x380);
            ((sead::ListImpl*)&mUpPolygons)->clear();
            s32 polygonIndex = 0;
            for (;;) {
                WallTracerWork* work2 = mWork;
                WallPolygon** ptrNum3 = (WallPolygon**)work2->mPolygons.mPtrNum;
                WallPolygon** p2 = ptrNum3;
                s32 v61 = polygonIndex;
                if ((s32)p2 <= v61) break;
                if ((u32)(s32)p2 > (u32)v61) ptrNum3 = work2->mPolygons.ptrs();
                mUpPolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)((u32)(s32)p2 > (u32)v61 ? ptrNum3[polygonIndex] : NULL) + mUpPolygons.mOffset));
                polygonIndex++;
                mUpPolygons.mCount++;
            }
            s32 v62 = field<s32>(b460, 0x364);
            field<s32>(b460, 0x390) = v58;
            field<s32>(b460, 0x394) = v62;
            field<s32>(b460, 0x398) = field<s32>(b460, 0x368);
            field<s32>(b460, 0x39C) = field<s32>(b460, 0x36C);
            field<s32>(b460, 0x3A0) = field<s32>(b460, 0x350);
            field<s32>(b460, 0x3A4) = field<s32>(b460, 0x354);
            field<s32>(b460, 0x3A8) = field<s32>(b460, 0x358);
            field<s32>(b460, 0x3AC) = field<s32>(v58, 0x30);
            field<s32>(b460, 0x3B0) = field<s32>(v58, 0x34);
            field<s32>(b460, 0x3B4) = field<s32>(v58, 0x38);
            field<s32>(b460, 0x3B8) = (s32)&mTraceAxes;
            field<s32>(b460, 0x3BC) = bits(mHeight);
            field<s32>(b460, 0x3C0) = (s32)&mUpPolygons;
            s32 v63 = field<s32>(b460, 0x32C);
            field<s32>(b460, 0x3C4) = v63 != 0 ? field<s32>(v63, 0x0) - 1 : -1;
            WallStepState upState = stepUp((WallStepResult*)((s32)b460 + 0x308), (WallStep*)((s32)b460 + 0x390));
            if (upState != cWallStepState_Done && upState != cWallStepState_Stopped) {
                s32 topPolygon = field<s32>(b460, 0x328);
                if (topPolygon != 0) {
                    f32 x306 = field<f32>(b460, 0x308);
                    field<s32>(b460, 0x3C8) = topPolygon + 0x3C;
                    field<s32>(b460, 0x3CC) = topPolygon + 0x48;
                    field<s32>(b460, 0x3D0) = topPolygon + 0x54;
                    ((sead::Vector3f*)((s32)b460 + 0x268))->setSub(*(sead::Vector3f*)((s32)b460 + 0x30C), *(sead::Vector3f*)(topPolygon + 0x24));
                    f32 x311 = field<f32>(b460, 0x268);
                    f32 x312 = field<f32>(b460, 0x26C);
                    f32 x313 = field<f32>(b460, 0x270);
                    field<f32>(b460, 0x344) = x311;
                    field<f32>(b460, 0x348) = x312;
                    field<f32>(b460, 0x34C) = x313;
                    f32 nearestOffset = 3.40282347e38f;
                    f32 x315 = field<f32>(b460, 0x370);
                    f32 x316 = field<f32>(b460, 0x374);
                    f32 x317 = field<f32>(b460, 0x378);
                    s32 slantedEdge = -1;
                    for (s32 edge = 0; edge < 3; edge++) {
                        s32 edgeNormal = field<s32>(b460, edge * 4 + 0x3C8);
                        f32 x318 = field<f32>(edgeNormal, 0x0);
                        f32 x319 = field<f32>(edgeNormal, 0x4);
                        f32 x320 = field<f32>(edgeNormal, 0x8);
                        if ((u32)(bits(x318 * x315 + x319 * x316 + x320 * x317) + (s32)(s32)0xC2333333) < 0x199999A) {
                            f32 edgeOffset = x311 * x318 + x312 * x319 + x313 * x320;
                            if (edge == 2) edgeOffset -= field<f32>(topPolygon, 0x68);
                            if (edgeOffset < 0.0f) edgeOffset = -edgeOffset;
                            f32 x322 = edgeOffset;
                            if (x322 < 0.001f && x322 < nearestOffset) {
                                nearestOffset = x322;
                                slantedEdge = edge;
                            }
                        }
                    }
                    if (slantedEdge >= 0) {
                        crossProduct((sead::Vector3f*)((s32)b460 + 0x344), (sead::Vector3f*)((s32)b460 + 0x370), (sead::Vector3f*)field<s32>(b460, slantedEdge * 4 + 0x3C8));
                        crossProduct((sead::Vector3f*)((s32)b460 + 0x338), (sead::Vector3f*)((s32)b460 + 0x344), (sead::Vector3f*)field<s32>(b460, slantedEdge * 4 + 0x3C8));
                        ((sead::Vector3f*)((s32)b460 + 0x338))->normalize();
                        f32 edgeUpDot = field<f32>(b460, 0x338) * mTraceAxes.m[1][0] + field<f32>(b460, 0x33C) * mTraceAxes.m[1][1] + field<f32>(b460, 0x340) * mTraceAxes.m[1][2];
                        if (!(edgeUpDot <= 0.0f)) {
                            f32 x336 = x306 / edgeUpDot;
                            f32 backLength = __builtin_sqrtf(x336 * x336 - x306 * x306);
                            if (!(backLength > mWidth * 0.5f)) {
                                new ((void*)((s32)b460 + 0x268)) WallStepResult();
                                field<s32>(b460, 0x28C) = field<s32>(b460, 0x384);
                                field<s32>(b460, 0x290) = field<s32>(b460, 0x388);
                                field<s32>(b460, 0x284) = field<s32>(b460, 0x37C);
                                field<s32>(b460, 0x390) = field<s32>(b460, 0x380);
                                field<s32>(b460, 0x394) = field<s32>(b460, 0x364);
                                field<s32>(b460, 0x398) = field<s32>(b460, 0x368);
                                field<s32>(b460, 0x39C) = field<s32>(b460, 0x36C);
                                f32 x338 = -field<f32>(b460, 0x378);
                                f32 x339 = -field<f32>(b460, 0x374);
                                field<f32>(b460, 0x3A0) = -field<f32>(b460, 0x370);
                                field<f32>(b460, 0x3A4) = x339;
                                field<f32>(b460, 0x3A8) = x338;
                                s32 v73 = field<s32>(b460, 0x390);
                                field<s32>(b460, 0x3AC) = field<s32>(v73, 0x30);
                                field<s32>(b460, 0x3B0) = field<s32>(v73, 0x34);
                                field<s32>(b460, 0x3B4) = field<s32>(v73, 0x38);
                                field<s32>(b460, 0x3B8) = (s32)&sead::Vector3f::ey;
                                field<f32>(b460, 0x3BC) = backLength;
                                field<s32>(b460, 0x3C0) = (s32)&mSidePolygons;
                                s32 v74 = field<s32>(b460, 0x384);
                                field<s32>(b460, 0x3C4) = v74 != 0 ? field<s32>(v74, 0x0) - 1 : -1;
                                startStepLeft((WallStepResult*)((s32)b460 + 0x268), (WallStep*)((s32)b460 + 0x390));
                                s32 v77 = field<s32>(b460, 0x26C);
                                field<s32>(b460, 0x380) = field<s32>(b460, 0x288);
                                field<s32>(b460, 0x364) = v77;
                                field<s32>(b460, 0x368) = field<s32>(b460, 0x270);
                                field<s32>(b460, 0x36C) = field<s32>(b460, 0x274);
                                f32 x344 = -field<f32>(b460, 0x27C);
                                f32 x345 = -field<f32>(b460, 0x280);
                                field<f32>(b460, 0x370) = -field<f32>(b460, 0x278);
                                field<f32>(b460, 0x374) = x344;
                                field<f32>(b460, 0x378) = x345;
                                field<f32>(b460, 0x360) = backLength - field<f32>(b460, 0x268);
                                goto L391;
                            }
                        }
                    }
                }
                polygons5 = step->mPolygons;
                stepNode = (sead::ListNode*)((u8*)step->mPolygon + polygons5->mOffset);
                if (!stepNode->mNext && !stepNode->mPrev) goto L3C4;
                goto L3BF;
            }
            v66 = field<s32>(b460, 0x324);
            if (v66 != 0) {
                field<s32>(v66, 0x0) = field<s32>(b460, 0x30C);
                field<s32>(v66, 0x4) = field<s32>(b460, 0x310);
                field<s32>(v66, 0x8) = field<s32>(b460, 0x314);
                mTopPolygon = (WallPolygon*)field<s32>(b460, 0x328);
            }
            v67 = field<s32>(b460, 0x37C);
            if (v67 != 0) {
                field<s32>(v67, 0x0) = field<s32>(b460, 0x30C);
                field<s32>(v67, 0x4) = field<s32>(b460, 0x310);
                field<s32>(v67, 0x8) = field<s32>(b460, 0x314);
                mTopPolygon = (WallPolygon*)field<s32>(b460, 0x328);
            }
        L391:;
            result->mDirection.x = field<f32>(b460, 0x370);
            result->mDirection.y = field<f32>(b460, 0x374);
            result->mDirection.z = field<f32>(b460, 0x378);
            result->mPosition.x = field<f32>(b460, 0x364);
            result->mPosition.y = field<f32>(b460, 0x368);
            result->mPosition.z = field<f32>(b460, 0x36C);
            result->mRest = field<f32>(b460, 0x360);
            result->mPolygon = (WallPolygon*)field<s32>(b460, 0x380);
            FrescoSegmentArray* segments6 = result->mSegments;
            if (!segments6) goto L647;
            s32 segment3 = step->mSegment;
            FrescoSegment* segments7 = segments6->mSegments;
            if ((u32)segments6->mNum > (u32)segment3) segments7 = &segments7[segment3];
            segments7->mEnd = result->mPosition;
            segments7->mEndU = result->mRest;
            goto L647;
        }
        if (field<s32>(b460, 0x340) != 0) goto L3D1;
    }
    polygons = step->mPolygons;
    ((sead::ListNode*)((u8*)step->mPolygon + polygons->mOffset))->erase();
    polygons->mCount--;
L3D1:;
    polygons2 = step->mPolygons;
    restLength = step->mLength - x29;
    field<s32>(b460, 0x280) = (s32)((u8*)polygons2 + -polygons2->mOffset);
    polygons3 = step->mPolygons;
    offset = polygons3->mOffset;
    neighbor = (s32)((u8*)polygons3->mStartEnd.mNext + -offset);
    while (neighbor != field<s32>(b460, 0x280)) {
        s32 v17 = neighbor + 8;
        if (field<f32>(neighbor, 0x30) * step->mNormal.x + field<f32>(neighbor, 0x34) * step->mNormal.y + field<f32>(neighbor, 0x38) * step->mNormal.z >= -0.9f) {
            ((sead::Vector3f*)((s32)b460 + 0x3D4))->setSub(*(sead::Vector3f*)((s32)b460 + 0x2D4), *(sead::Vector3f*)(v17 + 0x1C));
            f32 x110 = field<f32>(b460, 0x3D4);
            f32 x111 = field<f32>(b460, 0x3D8);
            f32 x112 = field<f32>(b460, 0x3DC);
            if (!(x110 * field<f32>(v17, 0x34) + x111 * field<f32>(v17, 0x38) + x112 * field<f32>(v17, 0x3C) > 0.01f) && !(x110 * field<f32>(v17, 0x40) + x111 * field<f32>(v17, 0x44) + x112 * field<f32>(v17, 0x48) > 0.01f) && !(x110 * field<f32>(v17, 0x4C) + x111 * field<f32>(v17, 0x50) + x112 * field<f32>(v17, 0x54) > field<f32>(v17, 0x60) + 0.01f)) {
                f32 planeDistance = -(x110 * field<f32>(v17, 0x28) + x111 * field<f32>(v17, 0x2C) + x112 * field<f32>(v17, 0x30));
                if (planeDistance < -0.01f || planeDistance > 0.01f) planeDistance = -3.40282347e38f;
                if (bits(planeDistance) + 0x800001 != 0) {
                    field<f32>(b460, 0x26C) = field<f32>(neighbor, 0x30) * step->mDirection.x + field<f32>(neighbor, 0x34) * step->mDirection.y + field<f32>(neighbor, 0x38) * step->mDirection.z;
                    if (!flatNormal) {
                        crossProduct((sead::Vector3f*)((s32)b460 + 0x284), &sead::Vector3f::ey, &step->mNormal);
                        flatNormal = (sead::Vector3f*)((s32)b460 + 0x3E0);
                        crossProduct(flatNormal, (sead::Vector3f*)((s32)b460 + 0x284), &sead::Vector3f::ey);
                    }
                    s32 directionDot = field<s32>(b460, 0x26C);
                    if ((u32)directionDot <= (u32)(s32)(s32)0xBA83126F) {
                        if (directionDot > 0x3A83126F) {
                            s32 v19 = neighbor + 8;
                            ((sead::Vector3f*)((s32)b460 + 0x284))->setMul(*flatNormal, -1.0f);
                            f32 x125 = field<f32>(b460, 0x284);
                            f32 x126 = field<f32>(b460, 0x288);
                            f32 x127 = field<f32>(b460, 0x28C);
                            field<f32>(b460, 0x2E0) = field<f32>(v19, 0x1C);
                            field<s32>(b460, 0x2E4) = field<s32>(v19, 0x20);
                            field<s32>(b460, 0x2E8) = field<s32>(v19, 0x24);
                            f32 x128 = field<f32>(v19, 0x30);
                            f32 x129 = field<f32>(v19, 0x38);
                            f32 x130 = field<f32>(v19, 0x3C);
                            f32 x131 = field<f32>(v19, 0x2C);
                            f32 x132 = field<f32>(v19, 0x28);
                            f32 x133 = field<f32>(v19, 0x34);
                            f32 x134 = x128 * x129 - x131 * x130;
                            f32 x135 = x132 * x130 - x128 * x133;
                            f32 x136 = x131 * x133 - x132 * x129;
                            f32 x137 = x134 * field<f32>(v19, 0x4C) + x135 * field<f32>(v19, 0x50) + x136 * field<f32>(v19, 0x54);
                            if (!(x137 > 0.0f)) {
                                field<s32>(b460, 0x2EC) = field<s32>(v19, 0x1C);
                                field<s32>(b460, 0x2F0) = field<s32>(v19, 0x20);
                                field<s32>(b460, 0x2F4) = field<s32>(v19, 0x24);
                            } else {
                                f32 x138 = field<f32>(v19, 0x60) / x137;
                                field<f32>(b460, 0x2EC) = field<f32>(v19, 0x1C) + x134 * x138;
                                field<f32>(b460, 0x2F0) = field<f32>(v19, 0x20) + x135 * x138;
                                field<f32>(b460, 0x2F4) = field<f32>(v19, 0x24) + x136 * x138;
                            }
                            f32 x139 = field<f32>(v19, 0x48);
                            f32 x140 = field<f32>(v19, 0x2C);
                            f32 x141 = field<f32>(v19, 0x40);
                            f32 x142 = field<f32>(v19, 0x30);
                            f32 x143 = field<f32>(v19, 0x44);
                            f32 x144 = field<f32>(v19, 0x28);
                            f32 x145 = x139 * x140 - x143 * x142;
                            f32 x146 = x141 * x142 - x139 * x144;
                            f32 x147 = x143 * x144 - x141 * x140;
                            f32 x148 = x145 * field<f32>(v19, 0x4C) + x146 * field<f32>(v19, 0x50) + x147 * field<f32>(v19, 0x54);
                            if (!(x148 > 0.0f)) {
                                field<s32>(b460, 0x2F8) = field<s32>(v19, 0x1C);
                                field<s32>(b460, 0x2FC) = field<s32>(v19, 0x20);
                                field<s32>(b460, 0x300) = field<s32>(v19, 0x24);
                            } else {
                                f32 x149 = field<f32>(v19, 0x60) / x148;
                                field<f32>(b460, 0x2F8) = field<f32>(v19, 0x1C) + x145 * x149;
                                field<f32>(b460, 0x2FC) = field<f32>(v19, 0x20) + x146 * x149;
                                field<f32>(b460, 0x300) = field<f32>(v19, 0x24) + x147 * x149;
                            }
                            ((sead::Vector3f*)((s32)b460 + 0x304))->setSub(*(sead::Vector3f*)((s32)b460 + 0x2E0), step->mPosition);
                            s32 k = 0;
                            f32 previousSide = x125 * field<f32>(b460, 0x304) + x126 * field<f32>(b460, 0x308) + x127 * field<f32>(b460, 0x30C);
                            f32 firstSide = previousSide;
                            for (;;) {
                                if (k == 2) {
                                    side = firstSide;
                                } else {
                                    ((sead::Vector3f*)((s32)b460 + 0x304))->setSub(*(sead::Vector3f*)((s32)b460 + (k + (k + 1) * 2 + 1) * 4 + 0x2E0), step->mPosition);
                                    side = x125 * field<f32>(b460, 0x304) + x126 * field<f32>(b460, 0x308) + x127 * field<f32>(b460, 0x30C);
                                }
                                if (!(previousSide <= 0.0f) || !(side <= 0.0f)) break;
                                previousSide = side;
                                k++;
                                if (k >= 3) goto L569;
                            }
                        }
                    } else {
                        s32 v20 = neighbor + 0x54;
                        field<s32>(b460, 0x298) = field<s32>(neighbor, 0x24);
                        s32 v21 = neighbor + 8;
                        field<s32>(b460, 0x29C) = field<s32>(neighbor, 0x28);
                        s32 v22 = neighbor + 0x24;
                        field<s32>(b460, 0x2A0) = field<s32>(neighbor, 0x2C);
                        f32 x161 = field<f32>(neighbor, 0x38);
                        f32 x162 = field<f32>(neighbor, 0x40);
                        f32 x163 = field<f32>(neighbor, 0x30);
                        f32 x164 = field<f32>(neighbor, 0x44);
                        f32 x165 = field<f32>(neighbor, 0x34);
                        f32 x166 = field<f32>(neighbor, 0x3C);
                        s32 v23 = neighbor + 0x30;
                        s32 v24 = neighbor + 0x48;
                        f32 x167 = x161 * x162 - x165 * x164;
                        f32 x168 = x163 * x164 - x161 * x166;
                        f32 x169 = x165 * x166 - x163 * x162;
                        f32 x170 = x167 * field<f32>(neighbor, 0x54) + x168 * field<f32>(v20, 0x4) + x169 * field<f32>(v20, 0x8);
                        if (!(x170 > 0.0f)) {
                            field<s32>(b460, 0x2A4) = field<s32>(v22, 0x0);
                            field<s32>(b460, 0x2A8) = field<s32>(v22, 0x4);
                            field<s32>(b460, 0x2AC) = field<s32>(v22, 0x8);
                        } else {
                            f32 x171 = field<f32>(v21, 0x60) / x170;
                            field<f32>(b460, 0x2A4) = field<f32>(v22, 0x0) + x167 * x171;
                            field<f32>(b460, 0x2A8) = field<f32>(v22, 0x4) + x168 * x171;
                            field<f32>(b460, 0x2AC) = field<f32>(v22, 0x8) + x169 * x171;
                        }
                        f32 x172 = field<f32>(v24, 0x8);
                        f32 x173 = field<f32>(v23, 0x4);
                        f32 x174 = field<f32>(v23, 0x8);
                        f32 x175 = field<f32>(v24, 0x4);
                        f32 x176 = field<f32>(v24, 0x0);
                        f32 x177 = field<f32>(v23, 0x0);
                        f32 x178 = x172 * x173 - x175 * x174;
                        f32 x179 = x176 * x174 - x172 * x177;
                        f32 x180 = x175 * x177 - x176 * x173;
                        f32 x181 = x178 * field<f32>(v20, 0x0) + x179 * field<f32>(v20, 0x4) + x180 * field<f32>(v20, 0x8);
                        if (!(x181 > 0.0f)) {
                            field<s32>(b460, 0x2B0) = field<s32>(v22, 0x0);
                            field<s32>(b460, 0x2B4) = field<s32>(v22, 0x4);
                            field<s32>(b460, 0x2B8) = field<s32>(v22, 0x8);
                        } else {
                            f32 x182 = field<f32>(v21, 0x60) / x181;
                            field<f32>(b460, 0x2B0) = field<f32>(v22, 0x0) + x178 * x182;
                            field<f32>(b460, 0x2B4) = field<f32>(v22, 0x4) + x179 * x182;
                            field<f32>(b460, 0x2B8) = field<f32>(v22, 0x8) + x180 * x182;
                        }
                        ((sead::Vector3f*)((s32)b460 + 0x304))->setSub(*(sead::Vector3f*)((s32)b460 + 0x298), step->mPosition);
                        m = 0;
                        f32 previousSide2 = flatNormal->x * field<f32>(b460, 0x304) + flatNormal->y * field<f32>(b460, 0x308) + flatNormal->z * field<f32>(b460, 0x30C);
                        f32 firstSide2 = previousSide2;
                        for (;;) {
                            if (m == 2) {
                                side2 = firstSide2;
                            } else {
                                ((sead::Vector3f*)((s32)b460 + 4))->setSub(*(sead::Vector3f*)((s32)b460 + (m + (m + 1) * 2 + 1) * 4 + 0x298), step->mPosition);
                                side2 = flatNormal->x * field<f32>(b460, 0x4) + flatNormal->y * field<f32>(b460, 0x8) + flatNormal->z * field<f32>(b460, 0xC);
                            }
                            if (!(previousSide2 <= 0.0f) || !(side2 <= 0.0f)) break;
                            previousSide2 = side2;
                            m++;
                            if (m >= 3) goto L569;
                        }
                    }
                    if (field<s32>(b460, 0x20) >= field<s32>(b460, 0x24)) {
                        candidate = 0;
                    } else {
                        candidate = field<s32>(b460, 0x2C);
                        if (candidate != 0) {
                            field<s32>(b460, 0x2C) = field<s32>(candidate, 0x0);
                            field<s32>(candidate, 0x0) = 0;
                            field<s32>(candidate, 0x4) = 0;
                            field<s32>(candidate, 0x8) = 0;
                        }
                        if (field<s32>(b460, 0x20) < field<s32>(b460, 0x24)) {
                            field<s32>(field<s32>(b460, 0x28), field<s32>(b460, 0x20) * 4) = candidate;
                            field<s32>(b460, 0x20)++;
                        }
                    }
                    field<s32>(candidate, 0x0) = neighbor;
                    field<f32>(candidate, 0x4) = field<f32>(b460, 0x26C);
                    if (!(planeDistance > 0.0f)) planeDistance = -planeDistance;
                    field<f32>(candidate, 0x8) = planeDistance;
                    if (planeDistance < 0.0001f) field<f32>(candidate, 0x8) = 0.0f;
                }
            }
        }
    L569:;
        neighbor = field<s32>(neighbor, offset + 0x4) - offset;
    }
    if (field<s32>(b460, 0x20) != 0) {
        WallTurnArray* turns = result->mTurns;
        if (!turns) {
            FrescoSegmentArray* segments = result->mSegments;
            if (segments) {
                s32 segment = step->mSegment;
                FrescoSegment* frescoSegment = (u32)segments->mNum <= (u32)segment ? segments->mSegments : &segments->mSegments[segment];
                frescoSegment->mEnd.x = field<f32>(b460, 0x2D4);
                frescoSegment->mEnd.y = field<f32>(b460, 0x2D8);
                frescoSegment->mEnd.z = field<f32>(b460, 0x2DC);
                frescoSegment->mEndU = restLength;
            }
        } else {
            s32 num = turns->mNum;
            if (num >= turns->mMax) {
                wallTurn = NULL;
            } else {
                WallTurn* turns2 = turns->mTurns;
                turns->mNum = num + 1;
                wallTurn = &turns2[num];
            }
            wallTurn->mLength = x29;
            wallTurn->mNormal = step->mNormal;
        }
        sortPtrArray((sead::PtrArrayImpl*)((s32)b460 + 32), (void*)&compareWallCandidates);
        field<s32>(b460, 0x330) = (s32)step->mUp;
        field<f32>(b460, 0x334) = restLength;
        field<s32>(b460, 0x338) = (s32)step->mPolygons;
        for (s32 n = 0; field<s32>(b460, 0x20) > n; n++) {
            sead::OffsetListHead* polygons4 = step->mPolygons;
            s32 nextPolygon = field<s32>((u32)field<s32>(b460, 0x20) > (u32)n ? field<s32>(field<s32>(b460, 0x28), n * 4) : 0, 0x0);
            s32 offset2 = polygons4->mOffset;
            if (field<s32>(offset2, nextPolygon + 0x4) != 0 || field<s32>(offset2, nextPolygon) != 0) {
                if (field<s32>(b460, 0x340) != 0) {
                    WallPolygon* polygon2 = step->mPolygon;
                    if ((u32)(s32)polygon2 == (u32)nextPolygon) {
                        if (field<s32>(polygon2, offset2 + 0x4) == 0 && field<s32>(polygon2, offset2) == 0) goto L658;
                        ((sead::ListNode*)((u8*)polygon2 + offset2))->erase();
                        polygons4->mCount--;
                        goto L658;
                    }
                }
                field<f32>(b460, 0x324) = field<f32>(nextPolygon, 0x30);
                field<f32>(b460, 0x328) = field<f32>(nextPolygon, 0x34);
                field<f32>(b460, 0x32C) = field<f32>(nextPolygon, 0x38);
                field<s32>(b460, 0x308) = nextPolygon;
                ((sead::Vector3f*)((s32)b460 + 0x350))->setSub(*(sead::Vector3f*)((s32)b460 + 0x2D4), *(sead::Vector3f*)(nextPolygon + 0x24));
                f32 x202 = field<f32>(b460, 0x350);
                f32 x203 = field<f32>(b460, 0x354);
                f32 x204 = field<f32>(b460, 0x358);
                field<f32>(b460, 0x284) = x202;
                field<f32>(b460, 0x288) = x203;
                field<f32>(b460, 0x28C) = x204;
                ((sead::Vector3f*)((s32)b460 + 0x35C))->setMul(*(sead::Vector3f*)((s32)b460 + 0x324), field<f32>(b460, 0x324) * x202 + field<f32>(b460, 0x328) * x203 + field<f32>(b460, 0x32C) * x204);
                f32 x208 = field<f32>(b460, 0x360);
                f32 x209 = field<f32>(b460, 0x364);
                field<f32>(b460, 0x270) = field<f32>(b460, 0x35C);
                field<f32>(b460, 0x274) = x208;
                field<f32>(b460, 0x278) = x209;
                ((sead::Vector3f*)((s32)b460 + 0x368))->setSub(*(sead::Vector3f*)((s32)b460 + 0x2D4), *(sead::Vector3f*)((s32)b460 + 0x270));
                f32 x214 = field<f32>(b460, 0x36C);
                f32 x215 = field<f32>(b460, 0x370);
                field<f32>(b460, 0x30C) = field<f32>(b460, 0x368);
                field<f32>(b460, 0x310) = x214;
                field<f32>(b460, 0x314) = x215;
                crossProduct((sead::Vector3f*)((s32)b460 + 0x318), step->mUp, (sead::Vector3f*)((s32)b460 + 0x324));
                ((sead::Vector3f*)((s32)b460 + 0x318))->normalize();
                ((sead::Vector3f*)((s32)b460 + 0x344))->setAdd(*(sead::Vector3f*)((s32)b460 + 0x30C), *(sead::Vector3f*)((s32)b460 + 0x318));
                f32 x228 = field<f32>(b460, 0x348);
                f32 x229 = field<f32>(b460, 0x34C);
                field<f32>(b460, 0x284) = field<f32>(b460, 0x344);
                field<f32>(b460, 0x288) = x228;
                field<f32>(b460, 0x28C) = x229;
                ((sead::Vector3f*)((s32)b460 + 4))->setSub(*(sead::Vector3f*)((s32)b460 + 0x284), step->mPosition);
                if (!(field<f32>(b460, 0x32C) * field<f32>(b460, 0x4) - field<f32>(b460, 0x324) * field<f32>(b460, 0xC) <= 0.0f)) {
                    if (result) {
                        FrescoSegmentArray* segments2 = result->mSegments;
                        if (segments2) {
                            s32 num2 = segments2->mNum;
                            FrescoSegment* segments3 = segments2->mSegments;
                            s32 v29 = num2 * 7 + (num2 << 5);
                            s32 segmentMax = segments2->mMax;
                            s8 isRight = field<s8>(segments3, v29 * 4 - 0xC);
                            if (segmentMax > num2) segments2->mNum = num2 + 1;
                            sead::Vector3f* nextSegment = segmentMax <= num2 ? NULL : (sead::Vector3f*)((u8*)segments3 + v29 * 4);
                            field<s32>(nextSegment, 0x24) = field<s32>(b460, 0x30C);
                            field<s32>(nextSegment, 0x28) = field<s32>(b460, 0x310);
                            field<s32>(nextSegment, 0x2C) = field<s32>(b460, 0x314);
                            field<f32>(nextSegment, 0x70) = restLength;
                            field<u8>(nextSegment, 0x90) = isRight;
                            nextSegment->x = field<f32>(b460, 0x318);
                            nextSegment->y = field<f32>(b460, 0x31C);
                            nextSegment->z = field<f32>(b460, 0x320);
                            field<s32>(nextSegment, 0x18) = field<s32>(b460, 0x324);
                            field<s32>(nextSegment, 0x1C) = field<s32>(b460, 0x328);
                            field<s32>(nextSegment, 0x20) = field<s32>(b460, 0x32C);
                            orthonormalizeFromX(nextSegment);
                            field<s32>(b460, 0x33C) = result->mSegments->mNum - 1;
                        }
                    }
                    WallStepState nextState = stepRight(result, (WallStep*)((s32)b460 + 0x308));
                    if (nextState == cWallStepState_Done || nextState == cWallStepState_Stopped) goto L647;
                    if (result) {
                        FrescoSegmentArray* segments4 = result->mSegments;
                        if (segments4) {
                            s32 lastSegment = segments4->mNum - 1;
                            if ((u32)lastSegment <= (u32)segments4->mMax) segments4->mNum = lastSegment;
                        }
                    }
                    if (nextState == cWallStepState_NoWallAbove) {
                        sead::ListNode* node = (sead::ListNode*)(field<s32>(field<s32>(b460, 0x338), 0xC) + nextPolygon);
                        if (node->mNext || node->mPrev) {
                            s32 polygonList = field<s32>(b460, 0x338);
                            node->erase();
                            field<s32>(polygonList, 0x8)--;
                        }
                    }
                    field<s32>(b460, 0x340) = 0;
                }
            }
        L658:;
        }
    }
L65C:;
    new ((void*)((s32)b460 + 0x308)) WallStepResult();
    field<f32>(b460, 0x308) = restLength;
    field<s32>(b460, 0x328) = (s32)step->mPolygon;
    field<s32>(b460, 0x30C) = field<s32>(b460, 0x2D4);
    field<s32>(b460, 0x310) = field<s32>(b460, 0x2D8);
    field<s32>(b460, 0x314) = field<s32>(b460, 0x2DC);
    field<s32>(b460, 0x318) = bits(step->mDirection.x);
    field<s32>(b460, 0x31C) = bits(step->mDirection.y);
    field<s32>(b460, 0x320) = bits(step->mDirection.z);
    field<s32>(b460, 0x32C) = (s32)result->mSegments;
    field<s32>(b460, 0x324) = (s32)result->mTopPosition;
    new ((void*)((s32)b460 + 0x390)) WallStepResult();
    field<s32>(b460, 0x3B4) = field<s32>(b460, 0x32C);
    field<s32>(b460, 0x3AC) = field<s32>(b460, 0x324);
    crossProduct((sead::Vector3f*)((s32)b460 + 0x338), (sead::Vector3f*)(field<s32>(b460, 0x328) + 0x30), (sead::Vector3f*)((s32)b460 + 0x318));
    ((sead::Vector3f*)((s32)b460 + 0x338))->normalize();
    v40 = field<s32>(b460, 0x328);
    ((sead::ListImpl*)&mUpPolygons)->clear();
    polygonIndex2 = 0;
    for (;;) {
        WallTracerWork* work = mWork;
        WallPolygon** ptrNum2 = (WallPolygon**)work->mPolygons.mPtrNum;
        WallPolygon** p = ptrNum2;
        s32 v43 = polygonIndex2;
        if ((s32)p <= v43) break;
        if ((u32)(s32)p > (u32)v43) ptrNum2 = work->mPolygons.ptrs();
        mUpPolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)((u32)(s32)p > (u32)v43 ? ptrNum2[polygonIndex2] : NULL) + mUpPolygons.mOffset));
        polygonIndex2++;
        mUpPolygons.mCount++;
    }
    field<s32>(b460, 0x348) = v40;
    field<s32>(b460, 0x34C) = field<s32>(b460, 0x30C);
    field<s32>(b460, 0x350) = field<s32>(b460, 0x310);
    field<s32>(b460, 0x354) = field<s32>(b460, 0x314);
    field<s32>(b460, 0x358) = field<s32>(b460, 0x338);
    field<s32>(b460, 0x35C) = field<s32>(b460, 0x33C);
    field<s32>(b460, 0x360) = field<s32>(b460, 0x340);
    field<s32>(b460, 0x364) = field<s32>(v40, 0x30);
    field<s32>(b460, 0x368) = field<s32>(v40, 0x34);
    field<s32>(b460, 0x36C) = field<s32>(v40, 0x38);
    field<s32>(b460, 0x370) = (s32)&mTraceAxes;
    field<s32>(b460, 0x374) = bits(mHeight);
    field<s32>(b460, 0x378) = (s32)&mUpPolygons;
    v44 = field<s32>(b460, 0x3B4);
    field<s32>(b460, 0x37C) = v44 != 0 ? field<s32>(v44, 0x0) - 1 : -1;
    upState2 = stepUp((WallStepResult*)((s32)b460 + 0x390), (WallStep*)((s32)b460 + 0x348));
    if (upState2 != cWallStepState_Done && upState2 != cWallStepState_Stopped) {
        s32 topPolygon2 = field<s32>(b460, 0x3B0);
        if (topPolygon2 != 0) {
            f32 x254 = field<f32>(b460, 0x390);
            field<s32>(b460, 0x3C0) = topPolygon2 + 0x3C;
            field<s32>(b460, 0x3C4) = topPolygon2 + 0x48;
            field<s32>(b460, 0x3C8) = topPolygon2 + 0x54;
            ((sead::Vector3f*)((s32)b460 + 0x268))->setSub(*(sead::Vector3f*)((s32)b460 + 0x394), *(sead::Vector3f*)(topPolygon2 + 0x24));
            f32 x259 = field<f32>(b460, 0x268);
            f32 x260 = field<f32>(b460, 0x26C);
            f32 x261 = field<f32>(b460, 0x270);
            field<f32>(b460, 0x380) = x259;
            field<f32>(b460, 0x384) = x260;
            field<f32>(b460, 0x388) = x261;
            f32 nearestOffset2 = 3.40282347e38f;
            f32 x263 = field<f32>(b460, 0x318);
            f32 x264 = field<f32>(b460, 0x31C);
            f32 x265 = field<f32>(b460, 0x320);
            s32 slantedEdge2 = -1;
            for (s32 edge2 = 0; edge2 < 3; edge2++) {
                s32 edgeNormal2 = field<s32>(b460, edge2 * 4 + 0x3C0);
                f32 x266 = field<f32>(edgeNormal2, 0x0);
                f32 x267 = field<f32>(edgeNormal2, 0x4);
                f32 x268 = field<f32>(edgeNormal2, 0x8);
                if ((u32)(bits(x266 * x263 + x267 * x264 + x268 * x265) + (s32)(s32)0xC2333333) < 0x199999A) {
                    f32 edgeOffset2 = x259 * x266 + x260 * x267 + x261 * x268;
                    if (edge2 == 2) edgeOffset2 -= field<f32>(topPolygon2, 0x68);
                    if (edgeOffset2 < 0.0f) edgeOffset2 = -edgeOffset2;
                    f32 x270 = edgeOffset2;
                    if (x270 < 0.001f && x270 < nearestOffset2) {
                        nearestOffset2 = x270;
                        slantedEdge2 = edge2;
                    }
                }
            }
            if (slantedEdge2 >= 0) {
                crossProduct((sead::Vector3f*)((s32)b460 + 0x380), (sead::Vector3f*)((s32)b460 + 0x318), (sead::Vector3f*)field<s32>(b460, slantedEdge2 * 4 + 0x3C0));
                crossProduct((sead::Vector3f*)((s32)b460 + 8), (sead::Vector3f*)((s32)b460 + 0x380), (sead::Vector3f*)field<s32>(b460, slantedEdge2 * 4 + 0x3C0));
                ((sead::Vector3f*)((s32)b460 + 8))->normalize();
                f32 edgeUpDot2 = field<f32>(b460, 0x8) * mTraceAxes.m[1][0] + field<f32>(b460, 0xC) * mTraceAxes.m[1][1] + field<f32>(b460, 0x10) * mTraceAxes.m[1][2];
                if (!(edgeUpDot2 <= 0.0f)) {
                    f32 x284 = x254 / edgeUpDot2;
                    f32 backLength2 = __builtin_sqrtf(x284 * x284 - x254 * x254);
                    if (!(backLength2 > mWidth * 0.5f)) {
                        new ((void*)((s32)b460 + 0x268)) WallStepResult();
                        field<s32>(b460, 0x28C) = field<s32>(b460, 0x32C);
                        field<s32>(b460, 0x290) = field<s32>(b460, 0x330);
                        field<s32>(b460, 0x284) = field<s32>(b460, 0x324);
                        field<s32>(b460, 0x348) = field<s32>(b460, 0x328);
                        field<s32>(b460, 0x34C) = field<s32>(b460, 0x30C);
                        field<s32>(b460, 0x350) = field<s32>(b460, 0x310);
                        field<s32>(b460, 0x354) = field<s32>(b460, 0x314);
                        f32 x286 = -field<f32>(b460, 0x31C);
                        f32 x287 = -field<f32>(b460, 0x320);
                        field<f32>(b460, 0x358) = -field<f32>(b460, 0x318);
                        field<f32>(b460, 0x35C) = x286;
                        field<f32>(b460, 0x360) = x287;
                        s32 v53 = field<s32>(b460, 0x348);
                        field<s32>(b460, 0x364) = field<s32>(v53, 0x30);
                        field<s32>(b460, 0x368) = field<s32>(v53, 0x34);
                        field<s32>(b460, 0x36C) = field<s32>(v53, 0x38);
                        field<s32>(b460, 0x370) = (s32)&sead::Vector3f::ey;
                        field<f32>(b460, 0x374) = backLength2;
                        s32 v54 = field<s32>(b460, 0x32C);
                        field<s32>(b460, 0x378) = (s32)&mSidePolygons;
                        field<s32>(b460, 0x37C) = v54 != 0 ? field<s32>(v54, 0x0) - 1 : -1;
                        startStepLeft((WallStepResult*)((s32)b460 + 0x268), (WallStep*)((s32)b460 + 0x348));
                        s32 v57 = field<s32>(b460, 0x26C);
                        field<s32>(b460, 0x328) = field<s32>(b460, 0x288);
                        field<s32>(b460, 0x30C) = v57;
                        field<s32>(b460, 0x310) = field<s32>(b460, 0x270);
                        field<s32>(b460, 0x314) = field<s32>(b460, 0x274);
                        f32 x292 = -field<f32>(b460, 0x278);
                        f32 x293 = -field<f32>(b460, 0x27C);
                        field<f32>(b460, 0x320) = -field<f32>(b460, 0x280);
                        field<f32>(b460, 0x318) = x292;
                        field<f32>(b460, 0x31C) = x293;
                        field<f32>(b460, 0x308) = backLength2 - field<f32>(b460, 0x268);
                        goto L783;
                    }
                }
            }
        }
        polygons5 = step->mPolygons;
        stepNode = (sead::ListNode*)((u8*)step->mPolygon + polygons5->mOffset);
        if (!stepNode->mNext && !stepNode->mPrev) goto L3C4;
        goto L3BF;
    }
    upTopPosition = field<s32>(b460, 0x3AC);
    if (upTopPosition != 0) {
        field<s32>(upTopPosition, 0x0) = field<s32>(b460, 0x394);
        field<s32>(upTopPosition, 0x4) = field<s32>(b460, 0x398);
        field<s32>(upTopPosition, 0x8) = field<s32>(b460, 0x39C);
        mTopPolygon = (WallPolygon*)field<s32>(b460, 0x3B0);
    }
    topPosition = field<s32>(b460, 0x324);
    if (topPosition != 0) {
        field<s32>(topPosition, 0x0) = field<s32>(b460, 0x394);
        field<s32>(topPosition, 0x4) = field<s32>(b460, 0x398);
        field<s32>(topPosition, 0x8) = field<s32>(b460, 0x39C);
        mTopPolygon = (WallPolygon*)field<s32>(b460, 0x3B0);
    }
L783:;
    result->mDirection.x = field<f32>(b460, 0x318);
    result->mDirection.y = field<f32>(b460, 0x31C);
    result->mDirection.z = field<f32>(b460, 0x320);
    result->mPosition.x = field<f32>(b460, 0x30C);
    result->mPosition.y = field<f32>(b460, 0x310);
    result->mPosition.z = field<f32>(b460, 0x314);
    result->mRest = field<f32>(b460, 0x308);
    result->mPolygon = (WallPolygon*)field<s32>(b460, 0x328);
    segments5 = result->mSegments;
    if (segments5) {
        s32 segment2 = step->mSegment;
        FrescoSegment* frescoSegment2 = (u32)segments5->mNum <= (u32)segment2 ? segments5->mSegments : &segments5->mSegments[segment2];
        frescoSegment2->mEnd = result->mPosition;
        frescoSegment2->mEndU = result->mRest;
    }
    state = 1;
    return (WallStepState)state;
L3BF:;
    stepNode->erase();
    polygons5->mCount--;
L3C4:;
    state = 2;
    return (WallStepState)state;
L647:;
    state = 0;
    return (WallStepState)state;
}
