#include "Actor/Object/ObjSandRodSight.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void ObjSandRod::executeWait()
{
    updateSight();
}

// Finds the ground in front of the rod where pillars fit, a row of up to eight (or sixteen) with a half one at the end, and shows the effects there.
void ObjSandRod::updateSight()
{
    sead::Vector3f vector68;
    sead::Vector3f vector67;
    sead::Vector3f vector66;
    sead::Vector3f vector65;
    sead::Vector3f vector64;
    sead::Vector3f vector63;
    sead::Vector3f vector62;
    sead::Vector3f vector61;
    sead::Vector3f vector60;
    sead::Vector3f vector59;
    sead::Vector3f vector58;
    sead::Vector3f vector57;
    sead::Vector3f vector56;
    sead::Vector3f vector55;
    sead::Vector3f vector54;
    sead::Vector3f vector53;
    sead::Vector3f vector52;
    sead::Vector3f vector51;
    sead::Vector3f vector50;
    sead::Vector3f vector49;
    sead::Vector3f vector48;
    sead::Vector3f vector47;
    sead::Vector3f vector46;
    sead::Vector3f vector45;
    sead::Vector3f vector44;
    sead::Vector3f vector43;
    sead::Vector3f vector42;
    sead::Vector3f vector41;
    sead::Vector3f vector40;
    sead::Vector3f vector39;
    sead::Vector3f vector38;
    sead::Vector3f vector37;
    sead::Vector3f vector36;
    sead::Vector3f vector35;
    sead::Vector3f vector34;
    sead::Vector3f vector33;
    sead::Vector3f vector32;
    f32 b1254;
    s32 b1248[3];
    sead::Vector3f vector31;
    sead::Vector3f cornerMin2;
    sead::Vector3f vector30;
    sead::Vector3f vector29;
    sead::Vector3f cornerMax2;
    sead::Vector3f vector28;
    sead::Vector3f vector27;
    sead::Vector3f vector26;
    sead::Vector3f vector25;
    sead::Vector3f vector24;
    sead::Vector3f vector23;
    s32 b254[5];
    f32 sinAngle;
    f32 cosAngle;
    sead::Vector3f vector22;
    s32 query[11];
    sead::Vector3f cornerMin;
    sead::Vector3f vector21;
    sead::Vector3f vector20;
    sead::Vector3f vector19;
    sead::Vector3f vector18;
    sead::Vector3f vector17;
    sead::Vector3f cornerMax;
    sead::Matrix34f matrix;
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f halfTile;
    sead::Vector3f vector13;
    s32 lineEnd[3];
    s32 lineStart[3];
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    s32 isCornerSand[1];
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 r7;
    f32 x30;
    s32 isClear;
    s32 x218;
    sead::Vector3f* vector3f2;
    xlink::EventELink* eventELink;
    f32 x305;
    s32 v85;
    f32 x306;
    s32 v91;
    s32 v92;
    f32 x315;
    s32 v93;
    f32 z15;
    s32 x324;
    s32 v27;
    f32 x42;
    s32 pillarNum;
    f32 ownerX;
    f32 ownerY;
    f32 ownerZ;
    f32 x44;
    s32 j;
    f32 lineX;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    f32 x58;
    f32 x59;
    f32 x57;
    f32 direction;
    s32 x117;
    s32 m;
    f32 y6;
    f32 z7;
    s32 n;
    f32 x152;
    s32 x180;
    bool isNextPathOk;
    s32 ownerId = mOwnerId;
    if (ownerId == 0) {
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        ownerX = playerPosition->x;
        ownerY = playerPosition->y;
        ownerZ = playerPosition->z;
    } else {
        Actor* actor = sActorMgr->mTable.findById(ownerId);
        pillarNum = data_007266C0;
        EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
        if (!enemyShadowLink) return;
        ownerX = enemyShadowLink->mPosition.x;
        ownerY = enemyShadowLink->mPosition.y;
        ownerZ = enemyShadowLink->mPosition.z;
    }
    f32 x2 = ownerZ;
    sinCos(&sinAngle, &cosAngle, mAngle);
    f32 x7 = ownerX + sinAngle * 2.55f;
    f32 x8 = x2 + cosAngle * 2.55f;
    f32 x12 = expTable(logTable(2.0f) * 0.0f);
    field<f32>(b254, 0x10) = x12;
    s32 isFirstTry = 1;
    f32 x16 = 1.0f / x12;
    s32 v6 = (u32)r7 >> 16 << 16 | isFirstTry * 0xFFFF;
    f32 x17 = x7 * x16 + 0.5f;
    f32 x18 = x8 * x16 + 0.5f;
    s32 v7 = toInt(x17);
    if ((f32)v7 != x17 && !(0.0f <= x17)) v7--;
    f32 x19 = (f32)v7;
    s32 v8 = toInt(x18);
    f32 x20 = (f32)v8;
    f32 x21 = x18;
    if (x20 != x21) {
        x20 = 0.0f;
        x21 = x18;
    }
    f32 x22 = field<f32>(b254, 0x10);
    if (!(x20 <= x21)) v8--;
    mTargetPosition.x = x19 * x22;
    mTargetPosition.y = ownerY;
    mTargetPosition.z = (f32)v8 * x22;
    f32 x23 = mTargetPosition.x;
    f32 x24 = mTargetPosition.y;
    f32 oldTargetZ = mTargetPosition.z;
    halfTile.x = 1.0f;
    halfTile.y = 0.0f;
    halfTile.z = 1.0f;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0xC) = 0;
    field<s32>(query, 0x10) = v6;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    field<s32>(b254, 0xC) = 0;
    field<s32>(query, 0x4) = (s32)&mGroundDelegate;
    field<s32>(query, 0xC) = mId;
    field<s32>(query, 0x20) = (s32)lineStart;
    field<s32>(query, 0x14) = 0x87;
    field<s32>(query, 0x1C) = (s32)lineEnd;
    mMinHeight = 3.40282347e38f;
    mMaxHeight = -3.40282347e38f;
    f32 x26 = 0.0f;
    s32 v9 = (u32)(mAngle + 0x20000000) >> 0x1E;
LB3:;
    for (;;) {
        vector9.setMul(halfTile, 0.995f);
        vector17 = vector9;
        cornerMin.setSub(mTargetPosition, vector17);
        vector8.setMul(halfTile, 0.995f);
        s32 v10 = (s32)&vector17;
        vector17 = vector8;
        s32 v11 = (s32)&vector17;
        cornerMax.setAdd(mTargetPosition, *(sead::Vector3f*)v11);
        x42 = 3.40282347e38f;
        f32 x43 = -3.40282347e38f;
        isClear = 1;
        s32 i = 0;
        field<f32>(lineStart, 0x4) = ownerY + 0.1f;
        field<f32>(lineEnd, 0x4) = ownerY + -7.0f;
    LDB:;
        for (;;) {
            x44 = cornerMin.x;
            j = 0;
            lineX = x44 + (cornerMax.x - x44) * (f32)i;
            field<f32>(lineStart, 0x0) = lineX;
            field<f32>(lineEnd, 0x0) = lineX;
            for (;;) {
                if (j == 0 || j == 1 || i == 0 || i == 1) {
                    f32 z2 = cornerMin.z;
                    f32 lineZ = z2 + (cornerMax.z - z2) * (f32)j;
                    field<f32>(lineStart, 0x8) = lineZ;
                    field<f32>(lineEnd, 0x8) = lineZ;
                    clearContacts();
                    f32 groundHeight = mGroundHeight;
                    mGroundHeight = -3.40282347e38f;
                    f32 minHeight = mMinHeight;
                    mHasContact = false;
                    mIsSand = false;
                    sCollisionMgr->checkLine((SweepQuery*)query, 7);
                    if (isFirstTry == 0) mMinHeight = minHeight;
                    s32 v16 = 1;
                    if (!mHasContact || !mIsSand) {
                        v16 = 0;
                        isClear = v16;
                        mGroundHeight = groundHeight;
                    } else {
                        field<s32>(query, 0x4) = (s32)&mGroundFilter;
                        field<f32>(lineStart, 0x4) = mGroundHeight + -0.2f;
                        field<f32>(lineEnd, 0x4) = mGroundHeight + 0.8f;
                        field<s32>(query, 0x14) = 0x7F;
                        s32 v18 = sCollisionMgr->checkLine((SweepQuery*)query, 7);
                        field<f32>(query, 0x14) = 1.89e-43f;
                        if (v18 != 0 && !mIsSand) {
                            v16 = 0;
                            isClear = v16;
                        }
                        field<s32>(query, 0x4) = (s32)&mGroundDelegate;
                        field<f32>(lineStart, 0x4) = ownerY + 0.1f;
                        field<f32>(lineEnd, 0x4) = ownerY + -7.0f;
                        if (v16 != 0) {
                            f32 groundHeight2 = mGroundHeight;
                            f32 x56 = x43;
                            if (groundHeight2 < x42) x42 = groundHeight2;
                            if (groundHeight2 > x56) x43 = groundHeight2;
                            if (x43 - x42 >= 0.1f) isClear = 0;
                        }
                    }
                    if (i == 0) {
                        if (j != 0) {
                            v19 = j;
                            v20 = 1;
                            if (v19 != v20) goto L15E;
                        }
                        v19 = j;
                        v20 = 0;
                        v21 = 0;
                        if (v19 == v20) goto L16B;
                    } else {
                        v19 = i;
                        v20 = 1;
                        if (v19 != v20) goto L15E;
                        v19 = j;
                        v20 = 1;
                        if (v19 != v20) {
                            v19 = j;
                            v20 = 0;
                            if (v19 != v20) goto L15E;
                            v21 = 1;
                            goto L16B;
                        }
                        v21 = 1;
                    }
                    v22 = 2;
                    goto L15B;
                L16B:;
                    v22 = 0;
                L15B:;
                    field<u8>(isCornerSand, v22 + v21) = v16;
                L15E:;
                    v23 = isFirstTry | isClear;
                    if (v23 == 0) break;
                }
                j++;
                s32 v24 = j;
                if (v24 >= 2) {
                    v23 = isFirstTry | isClear;
                    if (v23 == 0) break;
                    i++;
                    if (i < 2) goto LDB;
                    break;
                }
            }
            if (isFirstTry == 0 && x26 == 0.0f) goto L251;
        L172:;
            s32 v25 = isClear;
            s32 isBelowOwner = ownerY - 0.05f > mGroundHeight ? 1 : 0;
            if (isClear == 0) {
                if (field<s32>(b254, 0xC) != 0) {
                    isClear = 1;
                    mTargetPosition.x = x30;
                    mTargetPosition.y = x58;
                    mTargetPosition.z = x59;
                    x42 = x57;
                    goto L251;
                }
            } else {
                if (isBelowOwner == 0) goto L251;
                x57 = x42;
                field<s32>(b254, 0xC) = 1;
                isClear = 0;
                x58 = mTargetPosition.y;
                x30 = mTargetPosition.x;
                x59 = mTargetPosition.z;
            }
            if (v9 == 0) {
                v27 = 0;
                v10 = 1;
                v23 = 2;
                v11 = 3;
            } else if (v9 == 1) {
                v10 = 0;
                v27 = 2;
                v11 = 1;
                v23 = 3;
            } else if (v9 == 2) {
                v10 = 2;
                v27 = 3;
                v11 = 0;
                v23 = 1;
            } else if (v9 == 3) {
                v27 = 1;
                v10 = 3;
                v23 = 0;
                v11 = 2;
            }
            s8 v28 = field<s8>(isCornerSand, v11);
            s32 isSideways = 0;
            if (v28 != 0 && field<u8>(isCornerSand, v23) != 0 && isFirstTry != 0 && v25 == 0 && isBelowOwner == 0) {
                direction = 1.0f;
            } else if (field<u8>(isCornerSand, v10) == 0) {
                if (field<u8>(isCornerSand, v27) == 0 || field<u8>(isCornerSand, v23) == 0 || isFirstTry == 0) goto L251;
                direction = -1.0f;
                isSideways = 1;
            } else if (field<u8>(isCornerSand, v27) != 0) {
                direction = -1.0f;
            } else {
                if (v28 == 0 || isFirstTry == 0) goto L251;
                direction = 1.0f;
                isSideways = 1;
            }
            if (x26 != 0.0f) {
                f32 x61 = field<f32>(b254, 0x10);
                x26 += x61;
                if (x26 > x61 * 2.0f * 1.0001f) {
                    if (field<s32>(b254, 0xC) == 0) goto L251;
                    s32 k = 0;
                    if (mOldPillarNum > 0) {
                        for (;;) {
                            s32* p = &mOldPillarFrames[safeIndex(k, 16)];
                            if (*p < 3) {
                                sead::Vector3f* vector3f = &mOldPillarPositions[safeIndex(k, 16)];
                                f32 x62 = vector3f->x;
                                f32 y2 = vector3f->y;
                                vector13.z = vector3f->z;
                                vector13.x = x62;
                                vector13.y = y2;
                                vector19.x = 1.0f;
                                vector19.y = 0.0f;
                                vector19.z = 1.0f;
                                vector10.setMul(vector19, 1.01f);
                                vector18 = vector10;
                                sead::Vector3f squareMin;
                                squareMin.setSub(vector13, vector18);
                                field<f32>(b254, 0xC) = squareMin.x;
                                vector30.x = 1.0f;
                                vector30.y = 0.0f;
                                vector30.z = 1.0f;
                                vector27.setMul(vector30, 1.01f);
                                vector29 = vector27;
                                ((sead::Vector3f*)b254)->setAdd(vector13, vector29);
                                if (field<f32>(b254, 0xC) <= x30 && x30 <= field<f32>(b254, 0x0) && x59 >= squareMin.z && x59 <= field<f32>(b254, 0x8)) break;
                            }
                            k++;
                            if (k >= mOldPillarNum) goto L248;
                        }
                        isClear = 0;
                        goto L251;
                    }
                L248:;
                    isClear = 1;
                    mTargetPosition.x = x30;
                    mTargetPosition.y = x58;
                    mTargetPosition.z = x59;
                    x42 = x57;
                    goto L251;
                }
            } else if (isBelowOwner != 0) {
                x26 += field<f32>(b254, 0x10);
            }
            if (isSideways == 0) {
                f32 x77 = cosAngle * field<f32>(b254, 0x10);
                vector37.x = sinAngle * field<f32>(b254, 0x10);
                vector37.y = 0.0f;
                vector37.z = x77;
                vector7.setMul(vector37, direction);
                f32 y3 = vector7.y;
                f32 z3 = vector7.z;
                vector38.x = vector7.x;
                vector38.y = y3;
                vector38.z = z3;
                mTargetPosition.setAdd(mTargetPosition, vector38);
            } else {
                sinCos((f32*)((s32)b254 + 4), &b1254, mAngle + 0x40000000);
                f32 x89 = field<f32>(b254, 0x10);
                f32 x90 = b1254 * x89;
                vector10.x = field<f32>(b254, 0x4) * x89;
                vector10.y = 0.0f;
                vector10.z = x90;
                vector45.setMul(vector10, direction);
                f32 y4 = vector45.y;
                f32 z4 = vector45.z;
                vector28.x = vector45.x;
                vector28.y = y4;
                vector28.z = z4;
                mTargetPosition.setAdd(mTargetPosition, vector28);
            }
            isFirstTry = 0;
            goto LB3;
        }
        if (isFirstTry == 0 && x26 == 0.0f) break;
        goto L172;
    }
L251:;
    if (mPillarNum < 0) mPillarNum = 0;
    bool isLastHalf = mIsLastHalf;
    s16 pillarNum2 = mPillarNum;
    s32 wasLastHalf = isLastHalf;
    if (isLastHalf) isLastHalf = true;
    s32 v31 = (s16)(pillarNum2 - isLastHalf);
    s32 v32 = 0;
    s16 v33 = mNeedleNum;
    if (isClear != 0) {
        f32 y5 = mTargetPosition.y;
        f32 z5 = mTargetPosition.z;
        vector50.x = mTargetPosition.x;
        vector50.y = y5;
        vector50.z = z5;
        vector50.y = x42;
        vector22.x = ownerX;
        vector22.y = ownerY;
        vector22.z = x2;
        if (!(ownerY > x42)) {
            vector22.y = x42;
        } else {
            vector50.y = ownerY;
        }
        v32 = 1;
        bool isPathOk = isPathClear(&vector22, &vector50, v9);
        if (!isPathOk) isClear = 0;
    }
    mPillarNum = isClear;
    mIsLastHalf = false;
    if (isClear != 0) {
        vector31 = mTargetPosition;
        vector31.y = x42;
        f32 sinAngle2 = sinAngle;
        vector54.x = -cosAngle;
        vector54.y = 0.0f;
        vector54.z = sinAngle2;
        vector36.setMul(vector54, 0.995f);
        vector17 = vector36;
        ((sead::Vector3f*)((s32)b254 + 4))->setAdd(vector31, vector17);
        f32 x109 = -sinAngle;
        vector58.x = cosAngle;
        vector58.y = 0.0f;
        vector58.z = x109;
        vector43.setMul(vector58, 0.995f);
        vector17 = vector43;
        vector44.setAdd(vector31, vector17);
        if (v9 != 0) {
            if (v9 != 1) {
                if (v9 == 2) goto L2F0;
                if (v9 != 3) goto L2F7;
            }
            s32 z6 = bits(vector31.z);
            field<s32>(b254, 0xC) = z6;
            vector44.z = flt(z6);
            goto L2F7;
        }
    L2F0:;
        x117 = bits(vector31.x);
        field<s32>(b254, 0x4) = x117;
        vector44.x = flt(x117);
    L2F7:;
        bool isRowPathOk = isPathClear((sead::Vector3f*)((s32)b254 + 4), &vector44, 4);
        if (isRowPathOk) {
            mTargetPosition.y = x42;
            s32 pillar = 1;
            s32 v39 = pillar;
        L302:;
            for (;;) {
                f32 x122 = cosAngle * 2.0f;
                vector5.x = sinAngle * 2.0f;
                vector5.y = 0.0f;
                vector5.z = x122;
                vector4.setMul(vector5, (f32)pillar);
                vector49 = vector4;
                vector25.setAdd(mTargetPosition, vector49);
                f32 cosAngle2 = cosAngle;
                vector23.x = sinAngle;
                vector23.y = 0.0f;
                vector23.z = cosAngle2;
                vector3.setMul(vector23, 0.995f);
                vector53 = vector3;
                vector25.setAdd(vector25, vector53);
                f32 sinAngle3 = sinAngle;
                vector32.x = -cosAngle;
                vector32.y = 0.0f;
                vector32.z = sinAngle3;
                vector2.setMul(vector32, 0.995f);
                vector57 = vector2;
                vector39.setAdd(vector25, vector57);
                f32 x144 = -sinAngle;
                vector41.x = cosAngle;
                vector41.y = 0.0f;
                vector41.z = x144;
                vector.setMul(vector41, 0.995f);
                vector61 = vector;
                vector17.setAdd(vector25, vector61);
                m = 0;
                field<f32>(lineStart, 0x4) = ownerY + 0.1f;
                field<f32>(lineEnd, 0x4) = ownerY + -7.0f;
                while (isClear != 0) {
                    x152 = cosAngle * 2.0f;
                    vector35.x = sinAngle * 2.0f;
                    vector35.y = 0.0f;
                    vector35.z = x152;
                    vector12.setMul(vector35, (f32)m);
                    y6 = vector12.y;
                    z7 = vector12.z;
                    vector48.x = vector12.x;
                    vector48.y = y6;
                    vector48.z = z7;
                    vector48.setMul(vector48, 0.995f);
                    vector10.setSub(vector39, vector48);
                    vector62.setSub(vector17, vector48);
                    n = 0;
                    while (isClear != 0) {
                        if (m == 0 || n == 0 || n == 1) {
                            f32 x167 = vector10.x;
                            f32 z8 = vector10.z;
                            f32 x168 = x167 + (vector62.x - x167) * (f32)n;
                            f32 x169 = z8 + (vector62.z - z8) * (f32)n;
                            field<f32>(lineStart, 0x0) = x168;
                            field<f32>(lineStart, 0x8) = x169;
                            field<f32>(lineEnd, 0x0) = x168;
                            field<f32>(lineEnd, 0x8) = x169;
                            clearContacts();
                            mGroundHeight = -3.40282347e38f;
                            mHasContact = false;
                            mIsSand = false;
                            sCollisionMgr->checkLine((SweepQuery*)query, 3);
                            if (mHasContact && mIsSand) {
                                f32 x175 = mTargetPosition.y - mGroundHeight;
                                if (!(x175 > 0.0f)) x175 = -x175;
                                if (x175 < 0.05f) {
                                    field<s32>(query, 0x4) = (s32)&mGroundFilter;
                                    field<f32>(lineStart, 0x4) = mGroundHeight + -0.2f;
                                    field<f32>(lineEnd, 0x4) = mGroundHeight + 0.8f;
                                    field<f32>(query, 0x14) = 1.78e-43f;
                                    s32 isFilterHit = sCollisionMgr->checkLine((SweepQuery*)query, 4);
                                    field<f32>(query, 0x14) = 1.89e-43f;
                                    if (isFilterHit != 0 && !mIsSand) isClear = 0;
                                    field<s32>(query, 0x4) = (s32)&mGroundDelegate;
                                    field<f32>(lineStart, 0x4) = ownerY + 0.1f;
                                    field<f32>(lineEnd, 0x4) = ownerY + -7.0f;
                                    goto L3C2;
                                }
                            }
                            isClear = 0;
                        }
                    L3C2:;
                        n++;
                        if (n >= 2) break;
                    }
                    m++;
                    if (m < 2) continue;
                    if (isClear == 0) break;
                    copy<3>((void*)((s32)b254 + 4), &vector39);
                    vector26 = vector17;
                    if (v9 != 0) {
                        if (v9 != 1) {
                            if (v9 == 2) goto L3DC;
                            if (v9 != 3) goto L3E3;
                        }
                        s32 z9 = bits(vector25.z);
                        field<s32>(b254, 0xC) = z9;
                        vector26.z = flt(z9);
                        goto L3E3;
                    }
                L3DC:;
                    x180 = bits(vector25.x);
                    field<s32>(b254, 0x4) = x180;
                    vector26.x = flt(x180);
                L3E3:;
                    isNextPathOk = isPathClear((sead::Vector3f*)((s32)b254 + 4), &vector26, 4);
                    if (!isNextPathOk) break;
                L3EB:;
                    mPillarNum = (u16)mPillarNum + 1;
                L3EE:;
                    if (mIsLastHalf) goto L4A3;
                    pillar = v39 + 1;
                    s32 v56 = pillar;
                    s32 v57 = 16;
                    if (v56 < v57) {
                        v56 = pillar;
                        v57 = 8;
                    }
                    v39 = pillar;
                    if (v56 < v57 && isClear != 0) goto L302;
                    goto L4A3;
                }
                f32 cosAngle3 = cosAngle;
                vector6.x = sinAngle;
                vector6.y = 0.0f;
                vector6.z = cosAngle3;
                vector39.setSub(vector39, vector6);
                f32 cosAngle4 = cosAngle;
                vector24.x = sinAngle;
                vector24.y = 0.0f;
                vector24.z = cosAngle4;
                vector17.setSub(vector17, vector24);
                isClear = 1;
                s32 v47 = 0;
                for (;;) {
                    f32 x193 = cosAngle * 2.0f;
                    vector42.x = sinAngle * 2.0f;
                    vector42.y = 0.0f;
                    vector42.z = x193;
                    vector11.setMul(vector42, (f32)v47);
                    f32 y7 = vector11.y;
                    f32 z10 = vector11.z;
                    vector10.x = vector11.x;
                    vector10.y = y7;
                    vector10.z = z10;
                    vector52.setSub(vector39, vector10);
                    vector63.setSub(vector17, vector10);
                    s32 v48 = 0;
                    while (isClear != 0) {
                        if (v47 == 0 || v48 == 0 || v48 == 1) {
                            f32 x205 = vector52.x;
                            f32 z11 = vector52.z;
                            f32 x206 = x205 + (vector63.x - x205) * (f32)v48;
                            f32 x207 = z11 + (vector63.z - z11) * (f32)v48;
                            field<f32>(lineStart, 0x0) = x206;
                            field<f32>(lineStart, 0x8) = x207;
                            field<f32>(lineEnd, 0x0) = x206;
                            field<f32>(lineEnd, 0x8) = x207;
                            clearContacts();
                            mGroundHeight = -3.40282347e38f;
                            mHasContact = false;
                            mIsSand = false;
                            sCollisionMgr->checkLine((SweepQuery*)query, 3);
                            if (mHasContact && mIsSand) {
                                f32 x213 = mTargetPosition.y - mGroundHeight;
                                if (!(x213 > 0.0f)) x213 = -x213;
                                if (x213 < 0.05f) {
                                    field<s32>(query, 0x4) = (s32)&mGroundFilter;
                                    field<f32>(lineStart, 0x4) = mGroundHeight + -0.2f;
                                    field<f32>(lineEnd, 0x4) = mGroundHeight + 0.8f;
                                    field<f32>(query, 0x14) = 1.78e-43f;
                                    s32 isHalfFilterHit = sCollisionMgr->checkLine((SweepQuery*)query, 4);
                                    field<f32>(query, 0x14) = 1.89e-43f;
                                    if (isHalfFilterHit != 0 && !mIsSand) isClear = 0;
                                    field<s32>(query, 0x4) = (s32)&mGroundDelegate;
                                    field<f32>(lineStart, 0x4) = ownerY + 0.1f;
                                    field<f32>(lineEnd, 0x4) = ownerY + -7.0f;
                                    goto L46C;
                                }
                            }
                            isClear = 0;
                        }
                    L46C:;
                        v48++;
                        if (v48 >= 2) break;
                    }
                    v47++;
                    if (v47 >= 1) break;
                    if (isClear == 0) goto L3EE;
                }
                if (isClear == 0) goto L3EE;
                copy<3>((void*)((s32)b254 + 4), &vector39);
                f32 y8 = vector17.y;
                f32 z12 = vector17.z;
                vector64.x = vector17.x;
                vector64.y = y8;
                vector64.z = z12;
                if (v9 != 0) {
                    if (v9 != 1) {
                        if (v9 == 2) goto L489;
                        if (v9 != 3) goto L490;
                    }
                    s32 z13 = bits(vector25.z);
                    field<s32>(b254, 0xC) = z13;
                    vector64.z = flt(z13);
                    goto L490;
                }
            L489:;
                x218 = bits(vector25.x);
                field<s32>(b254, 0x4) = x218;
                vector64.x = flt(x218);
            L490:;
                bool isHalfPathOk = isPathClear((sead::Vector3f*)((s32)b254 + 4), &vector64, 4);
                if (isHalfPathOk) {
                    mIsLastHalf = true;
                    goto L3EB;
                }
                isClear = 0;
                goto L3EE;
            }
        }
    }
L4A3:;
    bool isLastHalf2 = mIsLastHalf;
    s16 pillarNum3 = mPillarNum;
    if (isLastHalf2) isLastHalf2 = true;
    s32 fullNum = (s16)(pillarNum3 - isLastHalf2);
    field<s32>(b254, 0x8) = fullNum;
    while (fullNum < v31) {
        xlink::HandleELink* handleELink = &mSightEffects[safeIndex(fullNum, 16)];
        xlink::EventELink* event = handleELink->mEvent;
        if (event && event->mId == handleELink->mId) {
            s32 v59 = event->mFlags & ~4;
            event->mFlags = v59;
            event->mFlags = v59 & ~64;
            event->mFlags = v59 & ~64 | 8;
            event->killEmitterSet();
        }
        fullNum++;
    }
    if (wasLastHalf != 0 && (!mIsLastHalf || field<s32>(b254, 0x8) != v31)) {
        xlink::HandleELink* handleELink2 = &mSightEffects[safeIndex(v31, 16)];
        xlink::EventELink* event2 = handleELink2->mEvent;
        if (event2 && event2->mId == handleELink2->mId) {
            event2->mFlags = event2->mFlags & ~0x44 | 8;
            event2->killEmitterSet();
        }
    }
    s32 newIndex = v31;
    while (newIndex < field<s32>(b254, 0x8)) {
        xlink::UserInstanceELink* sightUser = mEventPlayer.mEffects;
        xlink::HandleELink* handleELink3 = &mSightEffects[safeIndex(newIndex, 16)];
        if (!sightUser) {
            handleELink3->mEvent = NULL;
            handleELink3->mId = 0;
        } else {
            xlink::EventELink* event3 = handleELink3->mEvent;
            if (event3 && event3->mId == handleELink3->mId) event3->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b254 + 0xC), mEventPlayer.mEffects, "Sight");
            copy<2>(handleELink3, (void*)((s32)b254 + 0xC));
        }
        newIndex++;
    }
    if (mIsLastHalf && (wasLastHalf == 0 || field<s32>(b254, 0x8) != v31)) {
        s32 v68 = field<s32>(b254, 0x8);
        xlink::HandleELink* handleELink4 = &mSightEffects[safeIndex(v68, 16)];
        if (!mEventPlayer.mEffects) {
            handleELink4->mEvent = NULL;
            handleELink4->mId = 0;
        } else {
            xlink::EventELink* event4 = handleELink4->mEvent;
            if (event4 && event4->mId == handleELink4->mId) event4->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b254 + 4), mEventPlayer.mEffects, "SightHalf");
            copy<2>(handleELink4, (void*)((s32)b254 + 4));
        }
    }
    s32 j_ = 0;
    s16 v73 = mPillarNum;
    s32 v74 = 0;
    if (v73 > v74) {
        f32 x239 = sead::Vector3f::ex.x * 0.0f + flt((s32)data_007A9234) * 1.0f + flt((s32)data_007A9238) * 0.0f;
        do {
            f32 x240 = cosAngle * 2.0f;
            vector66.x = sinAngle * 2.0f;
            vector66.y = 0.0f;
            vector66.z = x240;
            vector34.setMul(vector66, (f32)j_);
            s32 y9 = bits(vector34.y);
            field<s32>(b1248, 0x0) = bits(vector34.x);
            field<s32>(b1248, 0x4) = y9;
            field<s32>(b1248, 0x8) = bits(vector34.z);
            vector10.setAdd(mTargetPosition, *(sead::Vector3f*)b1248);
            if (mPillarNum - 1 != j_ || !mIsLastHalf) {
                xlink::HandleELink* handleELink5 = &mSightEffects[safeIndex(j_, 16)];
                xlink::EventELink* event5 = handleELink5->mEvent;
                if (!event5 || event5->mId != handleELink5->mId) goto L5D7;
                vector3f2 = &vector10;
                eventELink = event5;
            } else {
                f32 x248 = cosAngle * 2.0f;
                vector65.x = sinAngle * 2.0f;
                vector65.y = 0.0f;
                vector65.z = x248;
                vector33.setDiv(vector65, 4.0f);
                vector47 = vector33;
                vector10.setSub(vector10, vector47);
                f32 sinAngle4 = sinAngle;
                if (!(sinAngle4 > 0.0f)) sinAngle4 = -sinAngle4;
                if (sinAngle4 > 0.5f) {
                    xlink::HandleELink* handleELink7 = &mSightEffects[safeIndex(j_, 16)];
                    xlink::EventELink* eventELink2 = handleELink7->mEvent;
                    if (!eventELink2 || eventELink2->mId != handleELink7->mId) goto L5D7;
                    vector15.x = 0.0f;
                    vector15.y = 1.0f;
                    vector15.z = 0.0f;
                    f32 x260 = x239 > 0.0f ? x239 : -x239;
                    if (x260 > 0.999f) {
                        vector15.x = 1.0f;
                        vector15.y = 0.0f;
                    }
                    crossProduct(&vector56, &vector15, &sead::Vector3f::ex);
                    vector16 = vector56;
                    vector16.normalize();
                    crossProduct(&vector17, &sead::Vector3f::ex, &vector16);
                    vector14 = vector17;
                    vector14.normalize();
                    matrix.m[0][0] = vector16.x;
                    matrix.m[1][0] = vector16.y;
                    matrix.m[2][0] = vector16.z;
                    matrix.m[0][1] = vector14.x;
                    matrix.m[1][1] = vector14.y;
                    matrix.m[2][1] = vector14.z;
                    matrix.m[0][2] = sead::Vector3f::ex.x;
                    matrix.m[1][2] = flt((s32)data_007A9234);
                    matrix.m[2][2] = flt((s32)data_007A9238);
                    matrix.m[0][3] = vector10.x;
                    matrix.m[1][3] = vector10.y;
                    matrix.m[2][3] = vector10.z;
                    handleELink7->mEvent->setMatrix(&matrix, 1.0f);
                    goto L5D7;
                }
                xlink::HandleELink* handleELink6 = &mSightEffects[safeIndex(j_, 16)];
                xlink::EventELink* event6 = handleELink6->mEvent;
                if (!event6 || event6->mId != handleELink6->mId) goto L5D7;
                vector3f2 = &vector10;
                eventELink = event6;
            }
            eventELink->setPosition(vector3f2);
        L5D7:;
            j_++;
            v73 = mPillarNum;
            v74 = j_;
        } while (v73 > v74);
    }
    s16 pillarNum4 = mPillarNum;
    mNeedleNum = 0;
    f32 maxHeight = 0.0f;
    if ((v32 | pillarNum4) == 0) {
        mTargetPosition.x = x23;
        mTargetPosition.y = x24;
        mTargetPosition.z = oldTargetZ;
        s32 v79 = 0;
    L601:;
        for (;;) {
            s32 needle = v79;
            s32 maxNeedleNum = !mIsLong ? 1 : 8;
            if (maxNeedleNum <= needle) break;
            s32 isNeedleClear = 1;
            f32 x281 = cosAngle * 2.0f;
            vector67.x = sinAngle * 2.0f;
            vector67.y = 0.0f;
            vector67.z = x281;
            ((sead::Vector3f*)b254)->setMul(vector67, (f32)needle);
            copy<3>(&vector46, b254);
            vector68.setAdd(mTargetPosition, vector46);
            vector17.setMul(halfTile, 0.995f);
            vector51 = vector17;
            cornerMin2.setSub(vector68, vector51);
            vector60.setMul(halfTile, 0.995f);
            vector55 = vector60;
            cornerMax2.setAdd(vector68, vector55);
            f32 x303 = 3.40282347e38f;
            f32 x304 = -3.40282347e38f;
            s32 v83 = 0;
            s32 v84 = v83;
            field<f32>(lineStart, 0x4) = ownerY + 0.1f;
            field<f32>(lineEnd, 0x4) = ownerY + -5.2f;
        L643:;
            for (;;) {
                x305 = cornerMin2.x;
                v85 = 0;
                x306 = x305 + (cornerMax2.x - x305) * (f32)v83;
                field<f32>(lineStart, 0x0) = x306;
                field<f32>(lineEnd, 0x0) = x306;
                for (;;) {
                    if (v85 == 0 || v85 == 1 || v83 == 0 || v83 == 1) {
                        f32 z14 = cornerMin2.z;
                        f32 x307 = z14 + (cornerMax2.z - z14) * (f32)v85;
                        field<f32>(lineStart, 0x8) = x307;
                        field<f32>(lineEnd, 0x8) = x307;
                        clearContacts();
                        mGroundHeight = -3.40282347e38f;
                        mHasContact = v84;
                        mIsSand = v84;
                        mMinHeight = 3.40282347e38f;
                        mMaxHeight = -3.40282347e38f;
                        sCollisionMgr->checkLine((SweepQuery*)query, 7);
                        if (mHasContact && !mIsSand) {
                            f32 maxHeight2 = mMaxHeight;
                            f32 x313 = x304;
                            if (maxHeight2 < x303) x303 = maxHeight2;
                            if (maxHeight2 > x313) x304 = maxHeight2;
                            if (x304 - x303 < 0.1f) {
                                if (isNeedleClear == 0) break;
                                goto L67A;
                            }
                        }
                        isNeedleClear = 0;
                        break;
                    }
                L67A:;
                    v85++;
                    if (v85 >= 2) {
                        if (isNeedleClear == 0) break;
                        v83++;
                        if (v83 < 2) goto L643;
                        break;
                    }
                }
                if (v79 == 0) {
                L684_1:;
                    maxHeight = mMaxHeight;
                } else {
                L686:;
                    f32 x314 = maxHeight - mMaxHeight;
                    if (!(x314 > 0.0f)) x314 = -x314;
                    if (x314 >= 0.1f) goto L714;
                }
                if (isNeedleClear == 0) goto L714;
            L690:;
                s32 isOffScreen = 1;
                s32 v90 = 0;
                do {
                    if (v9 == 3) {
                        if (v90 == 0) {
                            v90 = 1;
                            goto L6C6;
                        }
                    } else {
                        if (v9 == 1) {
                            v91 = v90;
                            v92 = 1;
                            if (v91 == v92) break;
                        }
                        if (v90 == 0) {
                            x315 = cornerMin2.x;
                            goto L6A5;
                        }
                    }
                    x315 = cornerMax2.x;
                L6A5:;
                    v93 = 0;
                    while (isOffScreen != 0) {
                        if (v9 == 2) {
                            if (v93 == 0) {
                                v93 = 1;
                                continue;
                            }
                        } else {
                            if (v9 == 0 && v93 == 1) break;
                            if (v93 == 0) {
                                z15 = cornerMin2.z;
                                goto L6B8;
                            }
                        }
                        z15 = cornerMax2.z;
                    L6B8:;
                        vector17.x = x315;
                        vector17.y = maxHeight;
                        vector17.z = z15;
                        v93++;
                        isOffScreen = sCameraMgr->isInScreen(&vector17, 1.05f) ^ 1;
                        if (v93 >= 2) break;
                    }
                    v90++;
                    v91 = v90;
                    v92 = 2;
                    if (v91 >= v92) break;
                L6C6:;
                    v91 = isOffScreen;
                    v92 = 0;
                } while (v91 != v92);
                s32 v95 = isOffScreen ^ 1;
                s32 isLastRow = ((u32)v91 >= (u32)v92);
                if (v95 == 0) goto L714;
                if ((v32 | v79) == 0) {
                    vector17.x = x23;
                    vector17.y = x24;
                    vector17.z = oldTargetZ;
                    vector17.y = maxHeight;
                    field<f32>(b254, 0x0) = ownerX;
                    field<f32>(b254, 0x4) = ownerY;
                    field<f32>(b254, 0x8) = x2;
                    if (!(ownerY > maxHeight)) {
                        field<f32>(b254, 0x4) = maxHeight;
                    } else {
                        vector17.y = ownerY;
                    }
                    bool v97 = isPathClear((sead::Vector3f*)b254, &vector17, v9);
                    if (!v97) goto L714;
                }
                s32 y10 = bits(cornerMin2.y);
                s32 z16 = bits(cornerMin2.z);
                field<s32>(b254, 0x0) = bits(cornerMin2.x);
                field<s32>(b254, 0x4) = y10;
                field<s32>(b254, 0x8) = z16;
                vector17 = cornerMax2;
                if (v9 != 0) {
                    if (v9 != 1) {
                        if (v9 == 2) goto L6FD;
                        if (v9 != 3) goto L704;
                    }
                    s32 z17 = bits(vector68.z);
                    field<s32>(b254, 0x8) = z17;
                    vector17.z = flt(z17);
                    goto L704;
                }
            L6FD:;
                x324 = bits(vector68.x);
                field<s32>(b254, 0x0) = x324;
                vector17.x = flt(x324);
            L704:;
                bool v99 = isPathClear((sead::Vector3f*)b254, &vector17, 4);
                if (!v99) goto L714;
                mNeedleNum = (u16)mNeedleNum + 1;
                s32 v101 = v79 + 1;
                v79++;
                if (v101 < 16) goto L601;
                goto L714;
            }
            if (v79 == 0) goto L684_1;
            goto L686;
            if (isNeedleClear == 0) break;
            goto L690;
        }
    }
L714:;
    s32 needleNum = mNeedleNum;
    if (v33 > needleNum) {
        do {
            xlink::HandleELink* handleELink8 = &mEdgeEffects[safeIndex(needleNum, 16)];
            xlink::EventELink* event7 = handleELink8->mEvent;
            if (event7 && event7->mId == handleELink8->mId) {
                s32 v102 = event7->mFlags & ~4;
                event7->mFlags = v102;
                event7->mFlags = v102 & ~64;
                event7->mFlags |= 8;
                event7->killEmitterSet();
            }
            needleNum++;
        } while (needleNum < v33);
    }
    s32 v105 = v33;
    if (v105 < mNeedleNum) {
        do {
            xlink::UserInstanceELink* edgeUser = mEventPlayer.mEffects;
            xlink::HandleELink* handleELink9 = &mEdgeEffects[safeIndex(v105, 16)];
            if (!edgeUser) {
                handleELink9->mEvent = NULL;
                handleELink9->mId = 0;
            } else {
                xlink::EventELink* event8 = handleELink9->mEvent;
                if (event8 && event8->mId == handleELink9->mId) event8->fade();
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b254 + 4), mEventPlayer.mEffects, "SightEdge");
                copy<2>(handleELink9, (void*)((s32)b254 + 4));
            }
            v105++;
        } while (mNeedleNum > v105);
    }
    if (maxHeight >= 119.0f) {
        StageMgr* sStageMgr2 = sStageMgr;
        Course course = sStageMgr2->mLocation.mCourse;
        s32 stage = sStageMgr2->mLocation.mStage;
        if (course == cCourse_CaveLight) {
            if (stage != 0x18) goto L768;
        } else if (course != cCourse_CaveDark || stage != 8) {
            goto L768;
        }
        maxHeight += 0.25f;
    }
L768:;
    pillarNum = (u16)mPillarNum;
    if (pillarNum == 0) {
        s32 k_ = 0;
        f32 x337 = x24;
        x337 = maxHeight;
        mTargetPosition.x = x23;
        mTargetPosition.y = x337;
        mTargetPosition.z = oldTargetZ;
        pillarNum = mNeedleNum;
        if (pillarNum > 0) {
            do {
                f32 x338 = cosAngle * 2.0f;
                vector59.x = sinAngle * 2.0f;
                vector59.y = 0.0f;
                vector59.z = x338;
                vector20.setMul(vector59, (f32)k_);
                vector21 = vector20;
                vector40.setAdd(mTargetPosition, vector21);
                xlink::HandleELink* handleELink10 = &mEdgeEffects[safeIndex(k_, 16)];
                xlink::EventELink* event9 = handleELink10->mEvent;
                if (event9 && event9->mId == handleELink10->mId) event9->setPosition(&vector40);
                pillarNum = mNeedleNum;
                k_++;
            } while (pillarNum > k_);
        }
    }
}
