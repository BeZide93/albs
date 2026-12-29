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

// Goes on from polygon to polygon until the length is used up or something stops it; wherever it ends, the wall must also reach up to the height of the painting, or be only a little too short at a slanted edge.
WallStepState WallTracer::stepLeft(WallStepResult* result, WallStep* step)
{
    s32 stack[253];
    s32 outcome;
    sead::OffsetListHead* polygons;
    sead::OffsetListHead* polygons2;
    s32 node;
    f32 rest;
    sead::OffsetListHead* polygons3;
    s32 offset;
    s32 m;
    f32 x189;
    f32 x156;
    s32 candidate;
    WallTurn* turn;
    f32 reachedLength;
    s32 reachedPolygon;
    s32 polygonIndex;
    s32 v42;
    WallStepState upState;
    s32 topPosition;
    s32 topPosition2;
    FrescoSegmentArray* segments5;
    sead::OffsetListHead* listOfPolygon;
    sead::ListNode* polygonNode;
    s32 v2;
    WallPolygon* hitPolygon;
    f32 blockDistance;
    s32 topPosition3;
    s32 topPosition4;
    f32 y;
    if (result) result->mStepNum++;
    sead::Vector3f* wallNormalFlat = NULL;
    copy<3>((void*)((s32)stack + 0x28C), (void*)&sead::Vector3f::zero);
    copy<3>((void*)((s32)stack + 0x298), (void*)&sead::Vector3f::ex);
    s32 x = bits(sead::Vector3f::zero.x);
    s32 z = bits(sead::Vector3f::zero.z);
    field<s32>(stack, 0x2A8) = bits(sead::Vector3f::zero.y);
    field<s32>(stack, 0x2A4) = x;
    field<s32>(stack, 0x2AC) = z;
    s32 x2 = bits(sead::Vector3f::ex.x);
    sead::Vector3f* vector3f2 = data_007A9238;
    field<s32>(stack, 0x2B4) = (s32)data_007A9234;
    field<s32>(stack, 0x2B0) = x2;
    field<s32>(stack, 0x2B8) = (s32)vector3f2;
    field<s32>(stack, 0x28C) = bits(step->mPosition.x);
    field<s32>(stack, 0x290) = bits(step->mPosition.y);
    field<s32>(stack, 0x294) = bits(step->mPosition.z);
    field<s32>(stack, 0x298) = bits(step->mDirection.x);
    field<s32>(stack, 0x29C) = bits(step->mDirection.y);
    field<s32>(stack, 0x2A0) = bits(step->mDirection.z);
    new ((void*)((s32)stack + 0x1C)) WallCandidateArray();
    field<s32>(stack, 0x32C) = 0;
    field<s32>(stack, 0x304) = 0;
    ((sead::Vector3f*)((s32)stack + 16))->setMul(step->mNormal, 0.01f);
    copy<3>((void*)((s32)stack + 0x2BC), (void*)((s32)stack + 16));
    ((sead::Vector3f*)((s32)stack + 16))->setAdd(step->mPosition, *(sead::Vector3f*)((s32)stack + 0x2BC));
    copy<3>(stack, (void*)((s32)stack + 16));
    ((sead::Vector3f*)((s32)stack + 0xC))->setMul(*(sead::Vector3f*)mTraceAxes.m[1], 0.01f);
    copy<3>((void*)((s32)stack + 0x2C8), (void*)((s32)stack + 0xC));
    ((sead::Vector3f*)((s32)stack + 0xC))->setAdd(*(sead::Vector3f*)stack, *(sead::Vector3f*)((s32)stack + 0x2C8));
    copy<3>((void*)((s32)stack + 0x2A4), (void*)((s32)stack + 0xC));
    field<s32>(stack, 0x2B0) = bits(step->mDirection.x);
    field<s32>(stack, 0x2B4) = bits(step->mDirection.y);
    field<s32>(stack, 0x2B8) = bits(step->mDirection.z);
    field<s32>(stack, 0x264) = 0;
    ((sead::Vector3f*)((s32)stack + 16))->setMul(step->mNormal, 0.01f);
    copy<3>((void*)((s32)stack + 0x278), (void*)((s32)stack + 16));
    ((sead::Vector3f*)((s32)stack + 16))->setAdd(step->mPosition, *(sead::Vector3f*)((s32)stack + 0x278));
    copy<3>((void*)((s32)stack + 0x2A4), (void*)((s32)stack + 16));
    field<s32>(stack, 0x2B0) = bits(step->mDirection.x);
    field<s32>(stack, 0x2B4) = bits(step->mDirection.y);
    field<s32>(stack, 0x2B8) = bits(step->mDirection.z);
    WallPolygon* polygon = step->mPolygon;
    f32 length = step->mLength;
    field<s32>(stack, 0x308) = 1;
    f32 x24 = field<f32>(stack, 0x298);
    f32 x25 = field<f32>(stack, 0x29C);
    f32 x26 = field<f32>(stack, 0x2A0);
    field<s32>(stack, 0x35C) = (s32)stack + 0x28C;
    f32 x27 = polygon->mTriangle.mNormal.x;
    y = polygon->mTriangle.mNormal.y;
    f32 z2 = polygon->mTriangle.mNormal.z;
    f32 facing = x24 * x27 + x25 * y + x26 * z2;
    if (!(-0.01f <= facing) || !(facing <= 0.01f)) {
        reachedLength = (x27 * polygon->mTriangle.mPosition.x + y * polygon->mTriangle.mPosition.y + z2 * polygon->mTriangle.mPosition.z - (x27 * field<f32>(stack, 0x28C) + y * field<f32>(stack, 0x290) + z2 * field<f32>(stack, 0x294))) / facing;
        if (reachedLength - length > 0.01f || reachedLength < -0.01f) goto L16A;
        sead::Vector3f* vector3f3 = (sead::Vector3f*)field<s32>(stack, 0x35C);
        ((sead::Vector3f*)((s32)stack + 0x31C))->setMul(*(sead::Vector3f*)((s32)stack + 0x298), reachedLength);
        copy<3>((void*)((s32)stack + 0x310), (void*)((s32)stack + 0x31C));
        ((sead::Vector3f*)((s32)stack + 0x31C))->setAdd(*vector3f3, *(sead::Vector3f*)((s32)stack + 0x310));
        copy<3>((void*)((s32)stack + 0x258), (void*)((s32)stack + 0x31C));
        ((sead::Vector3f*)((s32)stack + 0x31C))->setSub(*(sead::Vector3f*)((s32)stack + 0x258), polygon->mTriangle.mPosition);
        f32 x41 = field<f32>(stack, 0x31C);
        f32 x42 = field<f32>(stack, 0x320);
        f32 x43 = field<f32>(stack, 0x324);
        if (x41 * polygon->mTriangle.mEdgeNormalA.x + x42 * polygon->mTriangle.mEdgeNormalA.y + x43 * polygon->mTriangle.mEdgeNormalA.z > 0.01f || x41 * polygon->mTriangle.mEdgeNormalB.x + x42 * polygon->mTriangle.mEdgeNormalB.y + x43 * polygon->mTriangle.mEdgeNormalB.z > 0.01f || x41 * polygon->mTriangle.mEdgeNormalC.x + x42 * polygon->mTriangle.mEdgeNormalC.y + x43 * polygon->mTriangle.mEdgeNormalC.z > polygon->mTriangle.mHeight + 0.01f) goto L16A;
    } else {
        ((sead::Vector3f*)((s32)stack + 0x310))->setSub(*(sead::Vector3f*)((s32)stack + 0x28C), polygon->mTriangle.mPosition);
        f32 x48 = field<f32>(stack, 0x310);
        f32 x49 = field<f32>(stack, 0x314);
        f32 x50 = field<f32>(stack, 0x318);
        f32 x51 = x48 * polygon->mTriangle.mNormal.x + x49 * polygon->mTriangle.mNormal.y + x50 * polygon->mTriangle.mNormal.z;
        if (!(x51 >= -0.01f) || !(x51 <= 0.01f)) {
            reachedLength = -3.40282347e38f;
        } else {
            reachedLength = 0.0f;
            field<s32>(stack, 0x258) = (s32)&polygon->mTriangle.mEdgeNormalA;
            field<s32>(stack, 0x25C) = (s32)&polygon->mTriangle.mEdgeNormalB;
            field<s32>(stack, 0x260) = (s32)&polygon->mTriangle.mEdgeNormalC;
            for (s32 i = 0; i < 3; i++) {
                s32 v = field<s32>(stack, i * 4 + 0x258);
                f32 x52 = field<f32>(v, 0x0);
                f32 x53 = field<f32>(v, 0x4);
                f32 x54 = field<f32>(v, 0x8);
                f32 x55 = field<f32>(stack, 0x298) * x52 + field<f32>(stack, 0x29C) * x53 + field<f32>(stack, 0x2A0) * x54;
                if (!(-0.01f <= x55) || !(x55 <= 0.01f)) {
                    f32 x56 = (i == 2 ? polygon->mTriangle.mHeight - (x52 * x48 + x53 * x49 + x54 * x50) : -(x52 * x48 + x53 * x49 + x54 * x50)) / x55;
                    if (!(x56 < 0.0f) && !(x56 < reachedLength)) {
                        if (x56 >= length) {
                            x56 = length;
                            v2 = 1;
                        } else {
                            v2 = 0;
                        }
                        ((sead::Vector3f*)((s32)stack + 0x340))->setMul(*(sead::Vector3f*)((s32)stack + 0x298), x56);
                        copy<3>((void*)((s32)stack + 0x31C), (void*)((s32)stack + 0x340));
                        ((sead::Vector3f*)((s32)stack + 0x34C))->setAdd(*(sead::Vector3f*)field<s32>(stack, 0x35C), *(sead::Vector3f*)((s32)stack + 0x31C));
                        copy<3>((void*)((s32)stack + 0x334), (void*)((s32)stack + 0x34C));
                        ((sead::Vector3f*)((s32)stack + 0x268))->setSub(*(sead::Vector3f*)((s32)stack + 0x334), polygon->mTriangle.mPosition);
                        s32 v3 = field<s32>(stack, 0x258);
                        f32 x68 = field<f32>(stack, 0x268);
                        f32 x69 = field<f32>(stack, 0x26C);
                        f32 x70 = field<f32>(stack, 0x270);
                        if (!(x68 * field<f32>(v3, 0x0) + x69 * field<f32>(v3, 0x4) + x70 * field<f32>(v3, 0x8) > 0.01f)) {
                            s32 v4 = field<s32>(stack, 0x25C);
                            if (!(x68 * field<f32>(v4, 0x0) + x69 * field<f32>(v4, 0x4) + x70 * field<f32>(v4, 0x8) > 0.01f)) {
                                s32 v5 = field<s32>(stack, 0x260);
                                if (!(x68 * field<f32>(v5, 0x0) + x69 * field<f32>(v5, 0x4) + x70 * field<f32>(v5, 0x8) > polygon->mTriangle.mHeight + 0.01f)) {
                                    reachedLength = x56;
                                    if (v2 != 0) break;
                                }
                            }
                        }
                    }
                }
            }
            if (reachedLength == 0.0f) goto L16A;
        }
    }
    if (bits(reachedLength) + 0x800001 != 0 && reachedLength >= 0.001f) goto L16D;
L16A:;
    reachedLength = 0.0f;
    field<s32>(stack, 0x308) = 0;
L16D:;
    field<s32>(stack, 0x270) = (s32)&mUnusedPolygonBuffer[80];
    bool v6 = mHasHeightOffset;
    if (v6) {
        hitPolygon = (WallPolygon*)field<s32>(stack, 0x304);
    } else {
        hitPolygon = findHitPolygon((f32*)((s32)stack + 0x330), step->mPolygons, (sead::Ray3f*)((s32)stack + 0x2A4), reachedLength);
        field<s32>(stack, 0x304) = (s32)hitPolygon;
    }
    s32 isOnPolygon = field<s32>(stack, 0x308);
    if (((s32)hitPolygon | isOnPolygon) == 0) {
        if (!result || result->mStepNum != 1) {
            outcome = 3;
            return (WallStepState)outcome;
        }
        reachedLength = 0.0f;
        field<s32>(stack, 0x2D4) = field<s32>(stack, 0x28C);
        field<s32>(stack, 0x2D8) = field<s32>(stack, 0x290);
        field<s32>(stack, 0x2DC) = field<s32>(stack, 0x294);
    } else {
        if (field<s32>(stack, 0x304) != 0) {
            f32 hitDistance = field<f32>(stack, 0x330);
            if (reachedLength > hitDistance) {
                if (isOnPolygon != 0 && hitDistance == 0.0f && result->mStepNum > 1) {
                    field<f32>(stack, 0x330) = reachedLength;
                } else {
                    if (field<u8>(field<s32>(stack, 0x270), 0xC4) == 0 && step->mLength - hitDistance > mRestTolerance) field<s32>(stack, 0x32C) = 1;
                    reachedLength = hitDistance;
                }
            }
        }
        s32 other = 0;
        sead::PtrArray<WallPolygon>* otherPolygons = mOtherPolygons;
        f32 reachedBefore = reachedLength;
        s32 ptrNum = otherPolygons->mPtrNum;
        if (ptrNum > 0) {
            for (;;) {
                f32 x77 = field<f32>(stack, 0x2B4);
                f32 x78 = field<f32>(stack, 0x2B8);
                CollisionTriangle* otherTriangle = &((u32)ptrNum > (u32)other ? otherPolygons->unsafeAt(other) : NULL)->mTriangle;
                f32 x79 = otherTriangle->mNormal.x;
                f32 y2 = otherTriangle->mNormal.y;
                f32 z3 = otherTriangle->mNormal.z;
                f32 x80 = field<f32>(stack, 0x2B0) * x79;
                f32 x81 = x80 + x77 * y2 + x78 * z3;
                if (!(x81 > 0.0f) && -x81 >= 0.001f) {
                    f32 x82 = x80 + x77 * y2 + x78 * z3;
                    if (!(-0.001f <= x82) || !(0.001f >= x82)) {
                        blockDistance = (x79 * otherTriangle->mPosition.x + y2 * otherTriangle->mPosition.y + z3 * otherTriangle->mPosition.z - (x79 * field<f32>(stack, 0x2A4) + y2 * field<f32>(stack, 0x2A8) + z3 * field<f32>(stack, 0x2AC))) / x82;
                        if (blockDistance - reachedBefore <= 0.001f && !(blockDistance < 0.0f)) {
                            field<s32>(stack, 0x26C) = (s32)stack + 0x2A4;
                            ((sead::Vector3f*)((s32)stack + 0x310))->setMul(*(sead::Vector3f*)((s32)stack + 0x2B0), blockDistance);
                            copy<3>((void*)((s32)stack + 0x304), (void*)((s32)stack + 0x310));
                            ((sead::Vector3f*)((s32)stack + 0x31C))->setAdd(*(sead::Vector3f*)field<s32>(stack, 0x26C), *(sead::Vector3f*)((s32)stack + 0x304));
                            copy<3>((void*)((s32)stack + 16), (void*)((s32)stack + 0x31C));
                            ((sead::Vector3f*)((s32)stack + 0x338))->setSub(*(sead::Vector3f*)((s32)stack + 16), otherTriangle->mPosition);
                            f32 x95 = field<f32>(stack, 0x338);
                            f32 x96 = field<f32>(stack, 0x33C);
                            f32 x97 = field<f32>(stack, 0x340);
                            if (x95 * otherTriangle->mEdgeNormalA.x + x96 * otherTriangle->mEdgeNormalA.y + x97 * otherTriangle->mEdgeNormalA.z <= 0.001f && x95 * otherTriangle->mEdgeNormalB.x + x96 * otherTriangle->mEdgeNormalB.y + x97 * otherTriangle->mEdgeNormalB.z <= 0.001f && !(x95 * otherTriangle->mEdgeNormalC.x + x96 * otherTriangle->mEdgeNormalC.y + x97 * otherTriangle->mEdgeNormalC.z > otherTriangle->mHeight + 0.001f) && bits(blockDistance) + 0x800001 != 0) break;
                        }
                    }
                }
                ptrNum = otherPolygons->mPtrNum;
                other++;
                if (ptrNum <= other) goto L24E;
            }
            field<f32>(stack, 0x330) = blockDistance;
            if ((u32)otherPolygons->mPtrNum > (u32)other && otherPolygons->unsafeAt(other) && (field<u8>(field<s32>(stack, 0x270), 0xC4) != 0 || !(step->mLength - blockDistance > mRestTolerance))) {
                reachedLength = blockDistance;
                field<s32>(stack, 0x264) = 1;
            }
        }
    L24E:;
        ((sead::Vector3f*)((s32)stack + 0xC))->setMul(*(sead::Vector3f*)((s32)stack + 0x298), reachedLength);
        copy<3>((void*)((s32)stack + 0x278), (void*)((s32)stack + 0xC));
        ((sead::Vector3f*)((s32)stack + 0x2D4))->setAdd(*(sead::Vector3f*)((s32)stack + 0x28C), *(sead::Vector3f*)((s32)stack + 0x278));
        f32 length2 = step->mLength;
        rest = length2 - reachedLength;
        s32 isBlocked = field<s32>(stack, 0x264);
        s32 isAtEnd = !(-0.005f <= reachedLength - length2) || !(reachedLength - length2 <= 0.005f) ? 0 : 1;
        if ((isBlocked & ~isAtEnd) != 0) goto L689;
        if (isAtEnd != 0) {
            new ((void*)((s32)stack + 0x304)) WallStepResult();
            if (field<s32>(stack, 0x264) == 0) {
                field<f32>(stack, 0x304) = 0.0f;
            } else {
                field<f32>(stack, 0x304) = step->mLength - reachedLength;
            }
            field<s32>(stack, 0x324) = (s32)step->mPolygon;
            field<s32>(stack, 0x308) = field<s32>(stack, 0x2D4);
            field<s32>(stack, 0x30C) = field<s32>(stack, 0x2D8);
            field<s32>(stack, 0x310) = field<s32>(stack, 0x2DC);
            field<s32>(stack, 0x314) = bits(step->mDirection.x);
            field<s32>(stack, 0x318) = bits(step->mDirection.y);
            field<s32>(stack, 0x31C) = bits(step->mDirection.z);
            field<s32>(stack, 0x328) = (s32)result->mSegments;
            field<s32>(stack, 0x320) = (s32)result->mTopPosition;
            new ((void*)((s32)stack + 0x334)) WallStepResult();
            field<s32>(stack, 0x358) = field<s32>(stack, 0x328);
            field<s32>(stack, 0x350) = field<s32>(stack, 0x320);
            crossProduct((sead::Vector3f*)((s32)stack + 0x370), (sead::Vector3f*)((s32)stack + 0x314), (sead::Vector3f*)(field<s32>(stack, 0x324) + 0x30));
            ((sead::Vector3f*)((s32)stack + 0x370))->normalize();
            s32 reachedPolygon2 = field<s32>(stack, 0x324);
            ((sead::ListImpl*)&mUpPolygons)->clear();
            s32 polygonIndex3 = 0;
            for (;;) {
                WallTracerWork* work4 = mWork;
                WallPolygon** ptrNum4 = (WallPolygon**)work4->mPolygons.mPtrNum;
                WallPolygon** p3 = ptrNum4;
                s32 v63 = polygonIndex3;
                if ((s32)p3 <= v63) break;
                if ((u32)(s32)p3 > (u32)v63) ptrNum4 = work4->mPolygons.ptrs();
                mUpPolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)((u32)(s32)p3 > (u32)v63 ? ptrNum4[polygonIndex3] : NULL) + mUpPolygons.mOffset));
                polygonIndex3++;
                mUpPolygons.mCount++;
            }
            field<s32>(stack, 0x254) = reachedPolygon2;
            field<s32>(stack, 0x258) = field<s32>(stack, 0x308);
            field<s32>(stack, 0x25C) = field<s32>(stack, 0x30C);
            field<s32>(stack, 0x260) = field<s32>(stack, 0x310);
            field<s32>(stack, 0x264) = field<s32>(stack, 0x370);
            field<s32>(stack, 0x268) = field<s32>(stack, 0x374);
            field<s32>(stack, 0x26C) = field<s32>(stack, 0x378);
            field<s32>(stack, 0x270) = field<s32>(reachedPolygon2, 0x30);
            field<s32>(stack, 0x274) = field<s32>(reachedPolygon2, 0x34);
            field<s32>(stack, 0x278) = field<s32>(reachedPolygon2, 0x38);
            field<s32>(stack, 0x27C) = (s32)&mTraceAxes;
            field<s32>(stack, 0x280) = bits(mHeight);
            field<s32>(stack, 0x284) = (s32)&mUpPolygons;
            s32 v64 = field<s32>(stack, 0x358);
            field<s32>(stack, 0x288) = v64 != 0 ? field<s32>(v64, 0x0) - 1 : -1;
            WallStepState upState2 = stepUp((WallStepResult*)((s32)stack + 0x334), (WallStep*)((s32)stack + 0x254));
            if (upState2 != cWallStepState_Done && upState2 != cWallStepState_Stopped) {
                s32 lastPolygon2 = field<s32>(stack, 0x354);
                if (lastPolygon2 != 0) {
                    f32 missingHeight2 = field<f32>(stack, 0x334);
                    field<s32>(stack, 0x3CC) = lastPolygon2 + 0x3C;
                    field<s32>(stack, 0x3D0) = lastPolygon2 + 0x48;
                    field<s32>(stack, 0x3D4) = lastPolygon2 + 0x54;
                    ((sead::Vector3f*)((s32)stack + 0x254))->setSub(*(sead::Vector3f*)((s32)stack + 0x338), *(sead::Vector3f*)(lastPolygon2 + 0x24));
                    f32 x311 = field<f32>(stack, 0x254);
                    f32 x312 = field<f32>(stack, 0x258);
                    f32 x313 = field<f32>(stack, 0x25C);
                    field<f32>(stack, 0x37C) = x311;
                    field<f32>(stack, 0x380) = x312;
                    field<f32>(stack, 0x384) = x313;
                    f32 smallest2 = 3.40282347e38f;
                    f32 x315 = field<f32>(stack, 0x314);
                    f32 x316 = field<f32>(stack, 0x318);
                    f32 x317 = field<f32>(stack, 0x31C);
                    s32 nearestEdge2 = -1;
                    for (s32 edge2 = 0; edge2 < 3; edge2++) {
                        s32 v72 = field<s32>(stack, edge2 * 4 + 0x3CC);
                        f32 x318 = field<f32>(v72, 0x0);
                        f32 x319 = field<f32>(v72, 0x4);
                        f32 x320 = field<f32>(v72, 0x8);
                        if ((u32)(bits(x318 * x315 + x319 * x316 + x320 * x317) + (s32)(s32)0xC2333333) < 0x199999A) {
                            f32 x321 = x311 * x318 + x312 * x319 + x313 * x320;
                            if (edge2 == 2) x321 -= field<f32>(lastPolygon2, 0x68);
                            if (x321 < 0.0f) x321 = -x321;
                            f32 x322 = x321;
                            if (x322 < 0.001f && x322 < smallest2) {
                                smallest2 = x322;
                                nearestEdge2 = edge2;
                            }
                        }
                    }
                    if (nearestEdge2 >= 0) {
                        crossProduct((sead::Vector3f*)((s32)stack + 0x37C), (sead::Vector3f*)((s32)stack + 0x314), (sead::Vector3f*)field<s32>(stack, nearestEdge2 * 4 + 0x3CC));
                        crossProduct((sead::Vector3f*)((s32)stack + 0x364), (sead::Vector3f*)((s32)stack + 0x37C), (sead::Vector3f*)field<s32>(stack, nearestEdge2 * 4 + 0x3CC));
                        ((sead::Vector3f*)((s32)stack + 0x364))->normalize();
                        f32 slantCosine2 = field<f32>(stack, 0x364) * mTraceAxes.m[1][0] + field<f32>(stack, 0x368) * mTraceAxes.m[1][1] + field<f32>(stack, 0x36C) * mTraceAxes.m[1][2];
                        if (!(slantCosine2 <= 0.0f)) {
                            f32 slantLength2 = missingHeight2 / slantCosine2;
                            f32 backLength2 = __builtin_sqrtf(slantLength2 * slantLength2 - missingHeight2 * missingHeight2);
                            if (!(backLength2 > mWidth * 0.5f)) {
                                new ((void*)((s32)stack + 0x254)) WallStepResult();
                                field<s32>(stack, 0x278) = field<s32>(stack, 0x328);
                                field<s32>(stack, 0x27C) = field<s32>(stack, 0x32C);
                                field<s32>(stack, 0x270) = field<s32>(stack, 0x320);
                                field<s32>(stack, 0x394) = field<s32>(stack, 0x324);
                                field<s32>(stack, 0x398) = field<s32>(stack, 0x308);
                                field<s32>(stack, 0x39C) = field<s32>(stack, 0x30C);
                                field<s32>(stack, 0x3A0) = field<s32>(stack, 0x310);
                                f32 x338 = -field<f32>(stack, 0x318);
                                f32 x339 = -field<f32>(stack, 0x31C);
                                field<f32>(stack, 0x3A4) = -field<f32>(stack, 0x314);
                                field<f32>(stack, 0x3A8) = x338;
                                field<f32>(stack, 0x3AC) = x339;
                                s32 v74 = field<s32>(stack, 0x394);
                                field<s32>(stack, 0x3B0) = field<s32>(v74, 0x30);
                                field<s32>(stack, 0x3B4) = field<s32>(v74, 0x34);
                                field<s32>(stack, 0x3B8) = field<s32>(v74, 0x38);
                                field<s32>(stack, 0x3BC) = (s32)&sead::Vector3f::ey;
                                field<f32>(stack, 0x3C0) = backLength2;
                                s32 v75 = field<s32>(stack, 0x328);
                                field<s32>(stack, 0x3C4) = (s32)&mSidePolygons;
                                field<s32>(stack, 0x3C8) = v75 != 0 ? field<s32>(v75, 0x0) - 1 : -1;
                                ((sead::ListImpl*)&mSidePolygons)->clear();
                                ((sead::ListImpl*)&mUpPolygons)->clear();
                                s32 polygonIndex4 = 0;
                                for (;;) {
                                    WallTracerWork* work5 = mWork;
                                    s32 v79 = work5->mPolygons.mPtrNum;
                                    s32 v80 = polygonIndex4;
                                    if (v79 <= v80) break;
                                    if ((u32)v79 > (u32)v80) work5 = (WallTracerWork*)work5->mPolygons.ptrs();
                                    mSidePolygons.mStartEnd.insertFront((sead::ListNode*)(((u32)v79 > (u32)v80 ? field<s32>(work5, polygonIndex4 * 4) : 0) + mSidePolygons.mOffset));
                                    mSidePolygons.mCount++;
                                    WallTracerWork* work6 = mWork;
                                    mUpPolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)(work6->mPolygons.at(polygonIndex4)) + mUpPolygons.mOffset));
                                    polygonIndex4++;
                                    mUpPolygons.mCount++;
                                }
                                stepRight((WallStepResult*)((s32)stack + 0x254), (WallStep*)((s32)stack + 0x394));
                                s32 v83 = field<s32>(stack, 0x258);
                                field<s32>(stack, 0x324) = field<s32>(stack, 0x274);
                                field<s32>(stack, 0x308) = v83;
                                field<s32>(stack, 0x30C) = field<s32>(stack, 0x25C);
                                field<s32>(stack, 0x310) = field<s32>(stack, 0x260);
                                f32 x344 = -field<f32>(stack, 0x268);
                                f32 x345 = -field<f32>(stack, 0x26C);
                                field<f32>(stack, 0x314) = -field<f32>(stack, 0x264);
                                field<f32>(stack, 0x318) = x344;
                                field<f32>(stack, 0x31C) = x345;
                                field<f32>(stack, 0x304) = backLength2 - field<f32>(stack, 0x254);
                                goto L387;
                            }
                        }
                    }
                }
                listOfPolygon = step->mPolygons;
                polygonNode = (sead::ListNode*)((u8*)step->mPolygon + listOfPolygon->mOffset);
                if (!polygonNode->mNext && !polygonNode->mPrev) goto L3F1;
                goto L3EC;
            }
            topPosition3 = field<s32>(stack, 0x350);
            if (topPosition3 != 0) {
                field<s32>(topPosition3, 0x0) = field<s32>(stack, 0x338);
                field<s32>(topPosition3, 0x4) = field<s32>(stack, 0x33C);
                field<s32>(topPosition3, 0x8) = field<s32>(stack, 0x340);
                mTopPolygon = (WallPolygon*)field<s32>(stack, 0x354);
            }
            topPosition4 = field<s32>(stack, 0x320);
            if (topPosition4 != 0) {
                field<s32>(topPosition4, 0x0) = field<s32>(stack, 0x338);
                field<s32>(topPosition4, 0x4) = field<s32>(stack, 0x33C);
                field<s32>(topPosition4, 0x8) = field<s32>(stack, 0x340);
                mTopPolygon = (WallPolygon*)field<s32>(stack, 0x354);
            }
        L387:;
            result->mDirection.x = field<f32>(stack, 0x314);
            result->mDirection.y = field<f32>(stack, 0x318);
            result->mDirection.z = field<f32>(stack, 0x31C);
            result->mPosition.x = field<f32>(stack, 0x308);
            result->mPosition.y = field<f32>(stack, 0x30C);
            result->mPosition.z = field<f32>(stack, 0x310);
            result->mRest = field<f32>(stack, 0x304);
            result->mPolygon = (WallPolygon*)field<s32>(stack, 0x324);
            FrescoSegmentArray* segments6 = result->mSegments;
            if (!segments6) goto L674;
            s32 segment3 = step->mSegment;
            FrescoSegment* frescoSegment3 = (u32)segments6->mNum <= (u32)segment3 ? segments6->mSegments : &segments6->mSegments[segment3];
            frescoSegment3->mEnd = result->mPosition;
            frescoSegment3->mEndU = result->mRest;
            goto L674;
        }
        if (field<s32>(stack, 0x32C) != 0) goto L3FE;
    }
    polygons = step->mPolygons;
    ((sead::ListNode*)((u8*)step->mPolygon + polygons->mOffset))->erase();
    polygons->mCount--;
L3FE:;
    polygons2 = step->mPolygons;
    rest = step->mLength - reachedLength;
    field<s32>(stack, 0x27C) = (s32)((u8*)polygons2 + -polygons2->mOffset);
    polygons3 = step->mPolygons;
    offset = polygons3->mOffset;
    node = (s32)((u8*)polygons3->mStartEnd.mNext + -offset);
    while (node != field<s32>(stack, 0x27C)) {
        s32 triangle = node + 8;
        if (field<f32>(node, 0x30) * step->mNormal.x + field<f32>(node, 0x34) * step->mNormal.y + field<f32>(node, 0x38) * step->mNormal.z >= -0.9f) {
            ((sead::Vector3f*)((s32)stack + 0x3D8))->setSub(*(sead::Vector3f*)((s32)stack + 0x2D4), *(sead::Vector3f*)(triangle + 0x1C));
            f32 x110 = field<f32>(stack, 0x3D8);
            f32 x111 = field<f32>(stack, 0x3DC);
            f32 x112 = field<f32>(stack, 0x3E0);
            if (!(x110 * field<f32>(triangle, 0x34) + x111 * field<f32>(triangle, 0x38) + x112 * field<f32>(triangle, 0x3C) > 0.01f) && !(x110 * field<f32>(triangle, 0x40) + x111 * field<f32>(triangle, 0x44) + x112 * field<f32>(triangle, 0x48) > 0.01f) && !(x110 * field<f32>(triangle, 0x4C) + x111 * field<f32>(triangle, 0x50) + x112 * field<f32>(triangle, 0x54) > field<f32>(triangle, 0x60) + 0.01f)) {
                f32 planeDistance = -(x110 * field<f32>(triangle, 0x28) + x111 * field<f32>(triangle, 0x2C) + x112 * field<f32>(triangle, 0x30));
                if (planeDistance < -0.01f || planeDistance > 0.01f) planeDistance = -3.40282347e38f;
                if (bits(planeDistance) + 0x800001 != 0) {
                    field<f32>(stack, 0x264) = field<f32>(node, 0x30) * step->mDirection.x + field<f32>(node, 0x34) * step->mDirection.y + field<f32>(node, 0x38) * step->mDirection.z;
                    if (!wallNormalFlat) {
                        crossProduct((sead::Vector3f*)((s32)stack + 0x304), &sead::Vector3f::ey, &step->mNormal);
                        wallNormalFlat = (sead::Vector3f*)((s32)stack + 0x388);
                        crossProduct(wallNormalFlat, (sead::Vector3f*)((s32)stack + 0x304), &sead::Vector3f::ey);
                    }
                    s32 turnBits = field<s32>(stack, 0x264);
                    if ((u32)turnBits <= (u32)(s32)(s32)0xBA83126F) {
                        if (turnBits > 0x3A83126F) {
                            s32 triangle2 = node + 8;
                            ((sead::Vector3f*)((s32)stack + 0x268))->setMul(*wallNormalFlat, -1.0f);
                            f32 x125 = field<f32>(stack, 0x268);
                            f32 x126 = field<f32>(stack, 0x26C);
                            f32 x127 = field<f32>(stack, 0x270);
                            field<f32>(stack, 0x2E0) = field<f32>(triangle2, 0x1C);
                            field<s32>(stack, 0x2E4) = field<s32>(triangle2, 0x20);
                            field<s32>(stack, 0x2E8) = field<s32>(triangle2, 0x24);
                            f32 x128 = field<f32>(triangle2, 0x30);
                            f32 x129 = field<f32>(triangle2, 0x38);
                            f32 x130 = field<f32>(triangle2, 0x3C);
                            f32 x131 = field<f32>(triangle2, 0x2C);
                            f32 x132 = field<f32>(triangle2, 0x28);
                            f32 x133 = field<f32>(triangle2, 0x34);
                            f32 x134 = x128 * x129 - x131 * x130;
                            f32 x135 = x132 * x130 - x128 * x133;
                            f32 x136 = x131 * x133 - x132 * x129;
                            f32 x137 = x134 * field<f32>(triangle2, 0x4C) + x135 * field<f32>(triangle2, 0x50) + x136 * field<f32>(triangle2, 0x54);
                            if (!(x137 > 0.0f)) {
                                field<s32>(stack, 0x2EC) = field<s32>(triangle2, 0x1C);
                                field<s32>(stack, 0x2F0) = field<s32>(triangle2, 0x20);
                                field<s32>(stack, 0x2F4) = field<s32>(triangle2, 0x24);
                            } else {
                                f32 x138 = field<f32>(triangle2, 0x60) / x137;
                                field<f32>(stack, 0x2EC) = field<f32>(triangle2, 0x1C) + x134 * x138;
                                field<f32>(stack, 0x2F0) = field<f32>(triangle2, 0x20) + x135 * x138;
                                field<f32>(stack, 0x2F4) = field<f32>(triangle2, 0x24) + x136 * x138;
                            }
                            f32 x139 = field<f32>(triangle2, 0x48);
                            f32 x140 = field<f32>(triangle2, 0x2C);
                            f32 x141 = field<f32>(triangle2, 0x40);
                            f32 x142 = field<f32>(triangle2, 0x30);
                            f32 x143 = field<f32>(triangle2, 0x44);
                            f32 x144 = field<f32>(triangle2, 0x28);
                            f32 x145 = x139 * x140 - x143 * x142;
                            f32 x146 = x141 * x142 - x139 * x144;
                            f32 x147 = x143 * x144 - x141 * x140;
                            f32 x148 = x145 * field<f32>(triangle2, 0x4C) + x146 * field<f32>(triangle2, 0x50) + x147 * field<f32>(triangle2, 0x54);
                            if (!(x148 > 0.0f)) {
                                field<s32>(stack, 0x2F8) = field<s32>(triangle2, 0x1C);
                                field<s32>(stack, 0x2FC) = field<s32>(triangle2, 0x20);
                                field<s32>(stack, 0x300) = field<s32>(triangle2, 0x24);
                            } else {
                                f32 x149 = field<f32>(triangle2, 0x60) / x148;
                                field<f32>(stack, 0x2F8) = field<f32>(triangle2, 0x1C) + x145 * x149;
                                field<f32>(stack, 0x2FC) = field<f32>(triangle2, 0x20) + x146 * x149;
                                field<f32>(stack, 0x300) = field<f32>(triangle2, 0x24) + x147 * x149;
                            }
                            ((sead::Vector3f*)((s32)stack + 0x270))->setSub(*(sead::Vector3f*)((s32)stack + 0x2E0), step->mPosition);
                            s32 k = 0;
                            f32 x154 = x125 * field<f32>(stack, 0x270) + x126 * field<f32>(stack, 0x274) + x127 * field<f32>(stack, 0x278);
                            f32 x155 = x154;
                            for (;;) {
                                if (k == 2) {
                                    x156 = x155;
                                } else {
                                    ((sead::Vector3f*)((s32)stack + 0x304))->setSub(*(sead::Vector3f*)((s32)stack + (k + (k + 1) * 2 + 1) * 4 + 0x2E0), step->mPosition);
                                    x156 = x125 * field<f32>(stack, 0x304) + x126 * field<f32>(stack, 0x308) + x127 * field<f32>(stack, 0x30C);
                                }
                                if (!(x154 <= 0.0f) || !(x156 <= 0.0f)) break;
                                x154 = x156;
                                k++;
                                if (k >= 3) goto L597;
                            }
                        }
                    } else {
                        s32 v17 = node + 0x54;
                        field<s32>(stack, 0x230) = field<s32>(node, 0x24);
                        s32 v18 = node + 8;
                        field<s32>(stack, 0x234) = field<s32>(node, 0x28);
                        s32 v19 = node + 0x24;
                        field<s32>(stack, 0x238) = field<s32>(node, 0x2C);
                        f32 x161 = field<f32>(node, 0x38);
                        f32 x162 = field<f32>(node, 0x40);
                        f32 x163 = field<f32>(node, 0x30);
                        f32 x164 = field<f32>(node, 0x44);
                        f32 x165 = field<f32>(node, 0x34);
                        f32 x166 = field<f32>(node, 0x3C);
                        s32 v20 = node + 0x30;
                        s32 v21 = node + 0x48;
                        f32 x167 = x161 * x162 - x165 * x164;
                        f32 x168 = x163 * x164 - x161 * x166;
                        f32 x169 = x165 * x166 - x163 * x162;
                        f32 x170 = x167 * field<f32>(node, 0x54) + x168 * field<f32>(v17, 0x4) + x169 * field<f32>(v17, 0x8);
                        if (!(x170 > 0.0f)) {
                            field<s32>(stack, 0x23C) = field<s32>(v19, 0x0);
                            field<s32>(stack, 0x240) = field<s32>(v19, 0x4);
                            field<s32>(stack, 0x244) = field<s32>(v19, 0x8);
                        } else {
                            f32 x171 = field<f32>(v18, 0x60) / x170;
                            field<f32>(stack, 0x23C) = field<f32>(v19, 0x0) + x167 * x171;
                            field<f32>(stack, 0x240) = field<f32>(v19, 0x4) + x168 * x171;
                            field<f32>(stack, 0x244) = field<f32>(v19, 0x8) + x169 * x171;
                        }
                        f32 x172 = field<f32>(v21, 0x8);
                        f32 x173 = field<f32>(v20, 0x4);
                        f32 x174 = field<f32>(v20, 0x8);
                        f32 x175 = field<f32>(v21, 0x4);
                        f32 x176 = field<f32>(v21, 0x0);
                        f32 x177 = field<f32>(v20, 0x0);
                        f32 x178 = x172 * x173 - x175 * x174;
                        f32 x179 = x176 * x174 - x172 * x177;
                        f32 x180 = x175 * x177 - x176 * x173;
                        f32 x181 = x178 * field<f32>(v17, 0x0) + x179 * field<f32>(v17, 0x4) + x180 * field<f32>(v17, 0x8);
                        if (!(x181 > 0.0f)) {
                            field<s32>(stack, 0x248) = field<s32>(v19, 0x0);
                            field<s32>(stack, 0x24C) = field<s32>(v19, 0x4);
                            field<s32>(stack, 0x250) = field<s32>(v19, 0x8);
                        } else {
                            f32 x182 = field<f32>(v18, 0x60) / x181;
                            field<f32>(stack, 0x248) = field<f32>(v19, 0x0) + x178 * x182;
                            field<f32>(stack, 0x24C) = field<f32>(v19, 0x4) + x179 * x182;
                            field<f32>(stack, 0x250) = field<f32>(v19, 0x8) + x180 * x182;
                        }
                        ((sead::Vector3f*)((s32)stack + 0x280))->setSub(*(sead::Vector3f*)((s32)stack + 0x230), step->mPosition);
                        m = 0;
                        f32 x187 = wallNormalFlat->x * field<f32>(stack, 0x280) + wallNormalFlat->y * field<f32>(stack, 0x284) + wallNormalFlat->z * field<f32>(stack, 0x288);
                        f32 x188 = x187;
                        for (;;) {
                            if (m == 2) {
                                x189 = x188;
                            } else {
                                ((sead::Vector3f*)((s32)stack + 0x268))->setSub(*(sead::Vector3f*)((s32)stack + (m + (m + 1) * 2 + 1) * 4 + 0x230), step->mPosition);
                                x189 = wallNormalFlat->x * field<f32>(stack, 0x268) + wallNormalFlat->y * field<f32>(stack, 0x26C) + wallNormalFlat->z * field<f32>(stack, 0x270);
                            }
                            if (!(x187 <= 0.0f) || !(x189 <= 0.0f)) break;
                            x187 = x189;
                            m++;
                            if (m >= 3) goto L597;
                        }
                    }
                    if (field<s32>(stack, 0x1C) >= field<s32>(stack, 0x20)) {
                        candidate = 0;
                    } else {
                        candidate = field<s32>(stack, 0x28);
                        if (candidate != 0) {
                            field<s32>(stack, 0x28) = field<s32>(candidate, 0x0);
                            field<s32>(candidate, 0x0) = 0;
                            field<s32>(candidate, 0x4) = 0;
                            field<s32>(candidate, 0x8) = 0;
                        }
                        if (field<s32>(stack, 0x1C) < field<s32>(stack, 0x20)) {
                            field<s32>(field<s32>(stack, 0x24), field<s32>(stack, 0x1C) * 4) = candidate;
                            field<s32>(stack, 0x1C)++;
                        }
                    }
                    field<s32>(candidate, 0x0) = node;
                    field<f32>(candidate, 0x4) = field<f32>(stack, 0x264);
                    if (!(planeDistance > 0.0f)) planeDistance = -planeDistance;
                    field<f32>(candidate, 0x8) = planeDistance;
                    if (planeDistance < 0.0001f) field<f32>(candidate, 0x8) = 0.0f;
                }
            }
        }
    L597:;
        node = field<s32>(node, offset + 0x4) - offset;
    }
    if (field<s32>(stack, 0x1C) != 0) {
        WallTurnArray* turns = result->mTurns;
        if (!turns) {
            FrescoSegmentArray* segments = result->mSegments;
            if (segments) {
                s32 segment = step->mSegment;
                FrescoSegment* frescoSegment = (u32)segments->mNum <= (u32)segment ? segments->mSegments : &segments->mSegments[segment];
                frescoSegment->mEnd.x = field<f32>(stack, 0x2D4);
                frescoSegment->mEnd.y = field<f32>(stack, 0x2D8);
                frescoSegment->mEnd.z = field<f32>(stack, 0x2DC);
                frescoSegment->mEndU = rest;
            }
        } else {
            s32 num = turns->mNum;
            if (num >= turns->mMax) {
                turn = NULL;
            } else {
                WallTurn* turns2 = turns->mTurns;
                turns->mNum = num + 1;
                turn = &turns2[num];
            }
            turn->mLength = reachedLength;
            turn->mNormal = step->mNormal;
        }
        sortPtrArray((sead::PtrArrayImpl*)((s32)stack + 0x1C), (void*)&compareWallCandidates);
        field<s32>(stack, 0x27C) = (s32)step->mUp;
        field<f32>(stack, 0x280) = rest;
        field<s32>(stack, 0x284) = (s32)step->mPolygons;
        for (s32 candidateIndex = 0; field<s32>(stack, 0x1C) > candidateIndex; candidateIndex++) {
            sead::OffsetListHead* polygons4 = step->mPolygons;
            s32 nextPolygon = field<s32>((u32)field<s32>(stack, 0x1C) > (u32)candidateIndex ? field<s32>(field<s32>(stack, 0x24), candidateIndex * 4) : 0, 0x0);
            s32 offset2 = polygons4->mOffset;
            if (field<s32>(offset2, nextPolygon + 0x4) != 0 || field<s32>(offset2, nextPolygon) != 0) {
                if (field<s32>(stack, 0x32C) != 0) {
                    WallPolygon* polygon2 = step->mPolygon;
                    if ((u32)(s32)polygon2 == (u32)nextPolygon) {
                        if (field<s32>(polygon2, offset2 + 0x4) == 0 && field<s32>(polygon2, offset2) == 0) goto L685;
                        ((sead::ListNode*)((u8*)polygon2 + offset2))->erase();
                        polygons4->mCount--;
                        goto L685;
                    }
                }
                field<s32>(stack, 0x270) = field<s32>(nextPolygon, 0x30);
                field<s32>(stack, 0x274) = field<s32>(nextPolygon, 0x34);
                s32 v26 = field<s32>(nextPolygon, 0x38);
                field<s32>(stack, 0x254) = nextPolygon;
                field<s32>(stack, 0x278) = v26;
                ((sead::Vector3f*)((s32)stack + 0x330))->setSub(*(sead::Vector3f*)((s32)stack + 0x2D4), *(sead::Vector3f*)(nextPolygon + 0x24));
                f32 x202 = field<f32>(stack, 0x330);
                f32 x203 = field<f32>(stack, 0x334);
                f32 x204 = field<f32>(stack, 0x338);
                field<f32>(stack, 0x314) = x202;
                field<f32>(stack, 0x318) = x203;
                field<f32>(stack, 0x31C) = x204;
                ((sead::Vector3f*)((s32)stack + 0x348))->setMul(*(sead::Vector3f*)((s32)stack + 0x270), field<f32>(stack, 0x270) * x202 + field<f32>(stack, 0x274) * x203 + field<f32>(stack, 0x278) * x204);
                f32 x208 = field<f32>(stack, 0x34C);
                f32 x209 = field<f32>(stack, 0x350);
                field<f32>(stack, 0x320) = field<f32>(stack, 0x348);
                field<f32>(stack, 0x324) = x208;
                field<f32>(stack, 0x328) = x209;
                ((sead::Vector3f*)((s32)stack + 0x354))->setSub(*(sead::Vector3f*)((s32)stack + 0x2D4), *(sead::Vector3f*)((s32)stack + 0x320));
                f32 x214 = field<f32>(stack, 0x358);
                f32 x215 = field<f32>(stack, 0x35C);
                field<f32>(stack, 0x258) = field<f32>(stack, 0x354);
                field<f32>(stack, 0x25C) = x214;
                field<f32>(stack, 0x260) = x215;
                crossProduct((sead::Vector3f*)((s32)stack + 0x264), (sead::Vector3f*)((s32)stack + 0x270), step->mUp);
                ((sead::Vector3f*)((s32)stack + 0x264))->normalize();
                ((sead::Vector3f*)((s32)stack + 0x33C))->setAdd(*(sead::Vector3f*)((s32)stack + 0x258), *(sead::Vector3f*)((s32)stack + 0x264));
                f32 x228 = field<f32>(stack, 0x340);
                f32 x229 = field<f32>(stack, 0x344);
                field<f32>(stack, 0x314) = field<f32>(stack, 0x33C);
                field<f32>(stack, 0x318) = x228;
                field<f32>(stack, 0x31C) = x229;
                ((sead::Vector3f*)((s32)stack + 0x308))->setSub(*(sead::Vector3f*)((s32)stack + 0x314), step->mPosition);
                if (!(0.0f <= field<f32>(stack, 0x278) * field<f32>(stack, 0x308) - field<f32>(stack, 0x270) * field<f32>(stack, 0x310))) {
                    if (result) {
                        FrescoSegmentArray* segments2 = result->mSegments;
                        if (segments2) {
                            s32 segmentNum = segments2->mNum;
                            FrescoSegment* segments3 = segments2->mSegments;
                            s32 v27 = segmentNum * 7 + (segmentNum << 5);
                            s32 v28 = segments2->mMax;
                            s8 isRight = field<s8>(segments3, v27 * 4 - 0xC);
                            if (v28 > segmentNum) segments2->mNum = segmentNum + 1;
                            sead::Vector3f* newSegment = v28 <= segmentNum ? NULL : (sead::Vector3f*)((u8*)segments3 + v27 * 4);
                            field<s32>(newSegment, 0x24) = field<s32>(stack, 0x258);
                            field<s32>(newSegment, 0x28) = field<s32>(stack, 0x25C);
                            field<s32>(newSegment, 0x2C) = field<s32>(stack, 0x260);
                            field<f32>(newSegment, 0x70) = rest;
                            field<u8>(newSegment, 0x90) = isRight;
                            newSegment->x = field<f32>(stack, 0x264);
                            newSegment->y = field<f32>(stack, 0x268);
                            newSegment->z = field<f32>(stack, 0x26C);
                            field<s32>(newSegment, 0x18) = field<s32>(stack, 0x270);
                            field<s32>(newSegment, 0x1C) = field<s32>(stack, 0x274);
                            field<s32>(newSegment, 0x20) = field<s32>(stack, 0x278);
                            orthonormalizeFromX(newSegment);
                            field<s32>(stack, 0x288) = result->mSegments->mNum - 1;
                        }
                    }
                    WallStepState nextState = stepLeft(result, (WallStep*)((s32)stack + 0x254));
                    if (nextState == cWallStepState_Done || nextState == cWallStepState_Stopped) goto L674;
                    if (result) {
                        FrescoSegmentArray* segments4 = result->mSegments;
                        if (segments4) {
                            s32 v34 = segments4->mNum - 1;
                            if ((u32)v34 <= (u32)segments4->mMax) segments4->mNum = v34;
                        }
                    }
                    if (nextState == cWallStepState_NoWallAbove) {
                        sead::ListNode* listNode = (sead::ListNode*)(field<s32>(field<s32>(stack, 0x284), 0xC) + nextPolygon);
                        if (listNode->mNext || listNode->mPrev) {
                            s32 v35 = field<s32>(stack, 0x284);
                            listNode->erase();
                            field<s32>(v35, 0x8)--;
                        }
                    }
                    field<s32>(stack, 0x32C) = 0;
                }
            }
        L685:;
        }
    }
L689:;
    new ((void*)((s32)stack + 0x254)) WallStepResult();
    field<f32>(stack, 0x254) = rest;
    field<s32>(stack, 0x274) = (s32)step->mPolygon;
    field<s32>(stack, 0x258) = field<s32>(stack, 0x2D4);
    field<s32>(stack, 0x25C) = field<s32>(stack, 0x2D8);
    field<s32>(stack, 0x260) = field<s32>(stack, 0x2DC);
    field<s32>(stack, 0x264) = bits(step->mDirection.x);
    field<s32>(stack, 0x268) = bits(step->mDirection.y);
    field<s32>(stack, 0x26C) = bits(step->mDirection.z);
    field<s32>(stack, 0x278) = (s32)result->mSegments;
    field<s32>(stack, 0x270) = (s32)result->mTopPosition;
    new ((void*)((s32)stack + 0x304)) WallStepResult();
    field<s32>(stack, 0x328) = field<s32>(stack, 0x278);
    field<s32>(stack, 0x320) = field<s32>(stack, 0x270);
    crossProduct((sead::Vector3f*)((s32)stack + 16), (sead::Vector3f*)((s32)stack + 0x264), (sead::Vector3f*)(field<s32>(stack, 0x274) + 0x30));
    ((sead::Vector3f*)((s32)stack + 16))->normalize();
    reachedPolygon = field<s32>(stack, 0x274);
    ((sead::ListImpl*)&mUpPolygons)->clear();
    polygonIndex = 0;
    for (;;) {
        WallTracerWork* work = mWork;
        WallPolygon** ptrNum2 = (WallPolygon**)work->mPolygons.mPtrNum;
        WallPolygon** p = ptrNum2;
        s32 v41 = polygonIndex;
        if ((s32)p <= v41) break;
        if ((u32)(s32)p > (u32)v41) ptrNum2 = work->mPolygons.ptrs();
        mUpPolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)((u32)(s32)p > (u32)v41 ? ptrNum2[polygonIndex] : NULL) + mUpPolygons.mOffset));
        polygonIndex++;
        mUpPolygons.mCount++;
    }
    field<s32>(stack, 0x334) = reachedPolygon;
    field<s32>(stack, 0x338) = field<s32>(stack, 0x258);
    field<s32>(stack, 0x33C) = field<s32>(stack, 0x25C);
    field<s32>(stack, 0x340) = field<s32>(stack, 0x260);
    field<s32>(stack, 0x344) = field<s32>(stack, 0x10);
    field<s32>(stack, 0x348) = field<s32>(stack, 0x14);
    field<s32>(stack, 0x34C) = field<s32>(stack, 0x18);
    field<s32>(stack, 0x350) = field<s32>(reachedPolygon, 0x30);
    field<s32>(stack, 0x354) = field<s32>(reachedPolygon, 0x34);
    field<s32>(stack, 0x358) = field<s32>(reachedPolygon, 0x38);
    field<s32>(stack, 0x35C) = (s32)&mTraceAxes;
    field<s32>(stack, 0x360) = bits(mHeight);
    field<s32>(stack, 0x364) = (s32)&mUpPolygons;
    v42 = field<s32>(stack, 0x328);
    field<s32>(stack, 0x368) = v42 != 0 ? field<s32>(v42, 0x0) - 1 : -1;
    upState = stepUp((WallStepResult*)((s32)stack + 0x304), (WallStep*)((s32)stack + 0x334));
    if (upState != cWallStepState_Done && upState != cWallStepState_Stopped) {
        s32 lastPolygon = field<s32>(stack, 0x324);
        if (lastPolygon != 0) {
            f32 missingHeight = field<f32>(stack, 0x304);
            field<s32>(stack, 0x3CC) = lastPolygon + 0x3C;
            field<s32>(stack, 0x3D0) = lastPolygon + 0x48;
            field<s32>(stack, 0x3D4) = lastPolygon + 0x54;
            ((sead::Vector3f*)((s32)stack + 0x334))->setSub(*(sead::Vector3f*)((s32)stack + 0x308), *(sead::Vector3f*)(lastPolygon + 0x24));
            f32 x259 = field<f32>(stack, 0x334);
            f32 x260 = field<f32>(stack, 0x338);
            f32 x261 = field<f32>(stack, 0x33C);
            field<f32>(stack, 0x374) = x259;
            field<f32>(stack, 0x378) = x260;
            field<f32>(stack, 0x37C) = x261;
            f32 smallest = 3.40282347e38f;
            f32 x263 = field<f32>(stack, 0x264);
            f32 x264 = field<f32>(stack, 0x268);
            f32 x265 = field<f32>(stack, 0x26C);
            s32 nearestEdge = -1;
            for (s32 edge = 0; edge < 3; edge++) {
                s32 v50 = field<s32>(stack, edge * 4 + 0x3CC);
                f32 x266 = field<f32>(v50, 0x0);
                f32 x267 = field<f32>(v50, 0x4);
                f32 x268 = field<f32>(v50, 0x8);
                if ((u32)(bits(x266 * x263 + x267 * x264 + x268 * x265) + (s32)(s32)0xC2333333) < 0x199999A) {
                    f32 x269 = x259 * x266 + x260 * x267 + x261 * x268;
                    if (edge == 2) x269 -= field<f32>(lastPolygon, 0x68);
                    if (x269 < 0.0f) x269 = -x269;
                    f32 x270 = x269;
                    if (x270 < 0.001f && x270 < smallest) {
                        smallest = x270;
                        nearestEdge = edge;
                    }
                }
            }
            if (nearestEdge >= 0) {
                crossProduct((sead::Vector3f*)((s32)stack + 0x374), (sead::Vector3f*)((s32)stack + 0x264), (sead::Vector3f*)field<s32>(stack, nearestEdge * 4 + 0x3CC));
                crossProduct((sead::Vector3f*)((s32)stack + 0x334), (sead::Vector3f*)((s32)stack + 0x374), (sead::Vector3f*)field<s32>(stack, nearestEdge * 4 + 0x3CC));
                ((sead::Vector3f*)((s32)stack + 0x334))->normalize();
                f32 slantCosine = field<f32>(stack, 0x334) * mTraceAxes.m[1][0] + field<f32>(stack, 0x338) * mTraceAxes.m[1][1] + field<f32>(stack, 0x33C) * mTraceAxes.m[1][2];
                if (!(slantCosine <= 0.0f)) {
                    f32 slantLength = missingHeight / slantCosine;
                    f32 backLength = __builtin_sqrtf(slantLength * slantLength - missingHeight * missingHeight);
                    if (!(backLength > mWidth * 0.5f)) {
                        new ((void*)((s32)stack + 0x344)) WallStepResult();
                        field<s32>(stack, 0x368) = field<s32>(stack, 0x278);
                        field<s32>(stack, 0x36C) = field<s32>(stack, 0x27C);
                        field<s32>(stack, 0x360) = field<s32>(stack, 0x270);
                        field<s32>(stack, 0x394) = field<s32>(stack, 0x274);
                        field<s32>(stack, 0x398) = field<s32>(stack, 0x258);
                        field<s32>(stack, 0x39C) = field<s32>(stack, 0x25C);
                        field<s32>(stack, 0x3A0) = field<s32>(stack, 0x260);
                        f32 x286 = -field<f32>(stack, 0x268);
                        f32 x287 = -field<f32>(stack, 0x26C);
                        field<f32>(stack, 0x3A4) = -field<f32>(stack, 0x264);
                        field<f32>(stack, 0x3A8) = x286;
                        field<f32>(stack, 0x3AC) = x287;
                        s32 v51 = field<s32>(stack, 0x394);
                        field<s32>(stack, 0x3B0) = field<s32>(v51, 0x30);
                        field<s32>(stack, 0x3B4) = field<s32>(v51, 0x34);
                        field<s32>(stack, 0x3B8) = field<s32>(v51, 0x38);
                        field<s32>(stack, 0x3BC) = (s32)&sead::Vector3f::ey;
                        field<f32>(stack, 0x3C0) = backLength;
                        s32 v52 = field<s32>(stack, 0x278);
                        field<s32>(stack, 0x3C4) = (s32)&mSidePolygons;
                        field<s32>(stack, 0x3C8) = v52 != 0 ? field<s32>(v52, 0x0) - 1 : -1;
                        ((sead::ListImpl*)&mSidePolygons)->clear();
                        ((sead::ListImpl*)&mUpPolygons)->clear();
                        s32 polygonIndex2 = 0;
                        for (;;) {
                            WallTracerWork* work2 = mWork;
                            WallPolygon** ptrNum3 = (WallPolygon**)work2->mPolygons.mPtrNum;
                            WallPolygon** p2 = ptrNum3;
                            s32 v56 = polygonIndex2;
                            if ((s32)p2 <= v56) break;
                            if ((u32)(s32)p2 > (u32)v56) ptrNum3 = work2->mPolygons.ptrs();
                            mSidePolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)((u32)(s32)p2 > (u32)v56 ? ptrNum3[polygonIndex2] : NULL) + mSidePolygons.mOffset));
                            mSidePolygons.mCount++;
                            WallTracerWork* work3 = mWork;
                            mUpPolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)(work3->mPolygons.at(polygonIndex2)) + mUpPolygons.mOffset));
                            polygonIndex2++;
                            mUpPolygons.mCount++;
                        }
                        stepRight((WallStepResult*)((s32)stack + 0x344), (WallStep*)((s32)stack + 0x394));
                        s32 v59 = field<s32>(stack, 0x348);
                        field<s32>(stack, 0x274) = field<s32>(stack, 0x364);
                        field<s32>(stack, 0x258) = v59;
                        field<s32>(stack, 0x25C) = field<s32>(stack, 0x34C);
                        field<s32>(stack, 0x260) = field<s32>(stack, 0x350);
                        f32 x292 = -field<f32>(stack, 0x358);
                        f32 x293 = -field<f32>(stack, 0x35C);
                        field<f32>(stack, 0x264) = -field<f32>(stack, 0x354);
                        field<f32>(stack, 0x268) = x292;
                        field<f32>(stack, 0x26C) = x293;
                        field<f32>(stack, 0x254) = backLength - field<f32>(stack, 0x344);
                        goto L7A4;
                    }
                }
            }
        }
        listOfPolygon = step->mPolygons;
        polygonNode = (sead::ListNode*)((u8*)step->mPolygon + listOfPolygon->mOffset);
        if (!polygonNode->mNext && !polygonNode->mPrev) goto L3F1;
        goto L3EC;
    }
    topPosition = field<s32>(stack, 0x320);
    if (topPosition != 0) {
        field<s32>(topPosition, 0x0) = field<s32>(stack, 0x308);
        field<s32>(topPosition, 0x4) = field<s32>(stack, 0x30C);
        field<s32>(topPosition, 0x8) = field<s32>(stack, 0x310);
        mTopPolygon = (WallPolygon*)field<s32>(stack, 0x324);
    }
    topPosition2 = field<s32>(stack, 0x270);
    if (topPosition2 != 0) {
        field<s32>(topPosition2, 0x0) = field<s32>(stack, 0x308);
        field<s32>(topPosition2, 0x4) = field<s32>(stack, 0x30C);
        field<s32>(topPosition2, 0x8) = field<s32>(stack, 0x310);
        mTopPolygon = (WallPolygon*)field<s32>(stack, 0x324);
    }
L7A4:;
    result->mDirection.x = field<f32>(stack, 0x264);
    result->mDirection.y = field<f32>(stack, 0x268);
    result->mDirection.z = field<f32>(stack, 0x26C);
    result->mPosition.x = field<f32>(stack, 0x258);
    result->mPosition.y = field<f32>(stack, 0x25C);
    result->mPosition.z = field<f32>(stack, 0x260);
    result->mRest = field<f32>(stack, 0x254);
    result->mPolygon = (WallPolygon*)field<s32>(stack, 0x274);
    segments5 = result->mSegments;
    if (segments5) {
        s32 segment2 = step->mSegment;
        FrescoSegment* frescoSegment2 = (u32)segments5->mNum <= (u32)segment2 ? segments5->mSegments : &segments5->mSegments[segment2];
        frescoSegment2->mEnd = result->mPosition;
        frescoSegment2->mEndU = result->mRest;
    }
    outcome = 1;
    return (WallStepState)outcome;
L3EC:;
    polygonNode->erase();
    listOfPolygon->mCount--;
L3F1:;
    outcome = 2;
    return (WallStepState)outcome;
L674:;
    outcome = 0;
    return (WallStepState)outcome;
}
