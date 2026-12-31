#include "Layout/MatrixContext.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/PartsPane.hpp"
#include "Library/Layout/ResPane.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutParts.hpp"
#include "Library/ResPicture.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PartsPane::calculateMatrix(nw::lyt::MatrixContext* context, bool isParentDirty)
{
    s32 b110[54];
    f32 scaleX;
    f32 y;
    PaneVisibilityCollector* collector;
    sead::Matrix34f* matrix34f2;
    sead::Matrix34f* matrix34f3;
    sead::Matrix34f* matrix34f4;
    f32 m;
    f32 x;
    s32 isOwnDirty;
    nw::lyt::Pane* parent;
    bool isBatchLeader = mIsBatchLeader;
    if (mIsBatchMember) {
        if (isBatchLeader) goto LD;
        u8 flags = mFlags;
        if ((flags & 1) != 0 || context->mUpdatesHiddenPanes) {
            nw::lyt::Pane* pane = (nw::lyt::Pane*)context->mIsAlphaInherited;
            s32 v3 = 0;
            if ((u32)(s32)pane != (u32)v3) {
                pane = mParent;
                v3 = 0;
            }
            s32 globalAlpha = mAlpha;
            if ((u32)(s32)pane != (u32)v3) globalAlpha = toUInt((f32)(u32)globalAlpha * context->mGlobalAlpha);
            mGlobalAlpha = globalAlpha;
            u8 alpha = mAlpha;
            if (alpha != 0) {
                isOwnDirty = flags & 16;
                parent = mParent;
                if (isOwnDirty == 0) goto L45;
            } else if ((flags & 2) == 0) {
                isOwnDirty = flags & 16;
                parent = mParent;
                if (isOwnDirty == 0) goto L45;
            } else {
                bool updatesTransparentPanes = context->mUpdatesTransparentPanes;
                if (!updatesTransparentPanes) {
                    if (!isParentDirty) return;
                    goto L4B;
                }
                isOwnDirty = flags & 16;
                parent = mParent;
                if (isOwnDirty == 0) goto L45;
            }
            isOwnDirty = 1;
        L45:;
            s32 isDirty = isParentDirty | isOwnDirty;
            if ((flags & 64) == 0) {
                sead::Matrix34f* parentMatrix = !parent ? context->mViewMatrix : &parent->mGlobalMtx;
                if ((flags & 32) == 0) {
                    if (isDirty != 0) {
                        mFlags = flags & 0xEF;
                        bool isLocationAdjusted = context->mIsLocationAdjusted;
                        if (isLocationAdjusted) {
                            scaleX = mScale.x;
                            y = mScale.y;
                            if ((flags & 4) == 0) goto L73;
                        } else {
                            scaleX = mScale.x;
                            y = mScale.y;
                            if (!isLocationAdjusted) goto L73;
                        }
                        scaleX *= context->mLocationAdjustScale.x;
                        y *= context->mLocationAdjustScale.y;
                    L73:;
                        u8 origins = mBasePosition;
                        f32 translateX = mTranslate.x;
                        f32 y2 = mTranslate.y;
                        f32 z = mTranslate.z;
                        s32 parentOriginX = (u32)(origins << 0x1A) >> 0x1E;
                        if (parentOriginX == 1) {
                            translateX = translateX - parent->mSize.x * 0.5f;
                        } else if (parentOriginX == 2) {
                            translateX = translateX + parent->mSize.x * 0.5f;
                        }
                        if ((s32)(origins >> 6) == 1) {
                            y2 = y2 + parent->mSize.y * 0.5f;
                        } else if ((s32)(origins >> 6) == 2) {
                            y2 = y2 - parent->mSize.y * 0.5f;
                        }
                        f32 x7 = mRotate.x;
                        if (x7 == 0.0f && mRotate.y == 0.0f) {
                            f32 rotateZ = mRotate.z;
                            if (rotateZ == 0.0f) {
                                m = parentMatrix->m[1][2];
                                f32 m2 = parentMatrix->m[2][2];
                                f32 m3 = parentMatrix->m[1][1];
                                f32 m4 = parentMatrix->m[0][1];
                                f32 m5 = parentMatrix->m[0][2];
                                f32 m6 = parentMatrix->m[2][1];
                                f32 m7 = parentMatrix->m[0][0];
                                f32 m8 = parentMatrix->m[1][0];
                                f32 m9 = parentMatrix->m[2][0];
                                f32 m10 = parentMatrix->m[0][3];
                                f32 m11 = parentMatrix->m[1][3];
                                f32 m12 = parentMatrix->m[2][3];
                                field<f32>(b110, 0x10) = m5;
                                field<f32>(b110, 0x14) = m5 * z + m4 * y2 + m7 * translateX + m10;
                                field<f32>(b110, 0x18) = m8 * scaleX;
                                field<f32>(b110, 0x1C) = m3 * y;
                                field<f32>(b110, 0x20) = m;
                                field<f32>(b110, 0x24) = m * z + m3 * y2 + m8 * translateX + m11;
                                field<f32>(b110, 0x30) = m2;
                                field<f32>(b110, 0x34) = m2 * z + m6 * y2 + m9 * translateX + m12;
                                field<f32>(b110, 0x28) = m9 * scaleX;
                                field<f32>(b110, 0x2C) = m6 * y;
                                field<f32>(b110, 0x8) = m7 * scaleX;
                                field<f32>(b110, 0xC) = m4 * y;
                                goto L112;
                            }
                            nn::math::SinCosFIdx((f32*)b110, (f32*)((s32)b110 + 4), rotateZ * 0.7111111f);
                            f32 flatCosine = field<f32>(b110, 0x4);
                            f32 flatSine = field<f32>(b110, 0x0);
                            matrix34f2 = (sead::Matrix34f*)((s32)b110 + 8);
                            matrix34f3 = parentMatrix;
                            matrix34f4 = matrix34f2;
                            field<f32>(b110, 0x8) = scaleX * flatCosine;
                            field<f32>(b110, 0xC) = -(y * flatSine);
                            field<f32>(b110, 0x10) = 0.0f;
                            field<f32>(b110, 0x14) = translateX;
                            field<f32>(b110, 0x18) = scaleX * flatSine;
                            field<f32>(b110, 0x1C) = y * flatCosine;
                            field<f32>(b110, 0x20) = 0.0f;
                            field<f32>(b110, 0x24) = y2;
                            field<f32>(b110, 0x28) = 0.0f;
                            field<f32>(b110, 0x2C) = 0.0f;
                            field<f32>(b110, 0x30) = 1.0f;
                            field<f32>(b110, 0x34) = z;
                        } else {
                            nn::math::SinCosFIdx((f32*)((s32)b110 + 0x60), (f32*)b110, x7 * 0.7111111f);
                            nn::math::SinCosFIdx((f32*)((s32)b110 + 0x64), (f32*)((s32)b110 + 0x68), mRotate.y * 0.7111111f);
                            nn::math::SinCosFIdx((f32*)((s32)b110 + 0x6C), (f32*)((s32)b110 + 4), mRotate.z * 0.7111111f);
                            f32 cosineX = field<f32>(b110, 0x0);
                            f32 cosineZ = field<f32>(b110, 0x4);
                            f32 sineZ = field<f32>(b110, 0x6C);
                            f32 cosineY = field<f32>(b110, 0x68);
                            f32 sineX = field<f32>(b110, 0x60);
                            f32 sineY = field<f32>(b110, 0x64);
                            matrix34f2 = (sead::Matrix34f*)((s32)b110 + 8);
                            matrix34f3 = parentMatrix;
                            matrix34f4 = matrix34f2;
                            field<f32>(b110, 0x8) = scaleX * (cosineY * cosineZ);
                            field<f32>(b110, 0x14) = translateX;
                            field<f32>(b110, 0x18) = scaleX * (cosineY * sineZ);
                            field<f32>(b110, 0x1C) = y * (cosineX * cosineZ + sineX * sineY * sineZ);
                            field<f32>(b110, 0x20) = cosineX * sineZ * sineY - sineX * cosineZ;
                            field<f32>(b110, 0x24) = y2;
                            field<f32>(b110, 0x28) = -(scaleX * sineY);
                            field<f32>(b110, 0x2C) = y * (sineX * cosineY);
                            field<f32>(b110, 0x30) = cosineX * cosineY;
                            field<f32>(b110, 0x34) = z;
                            field<f32>(b110, 0xC) = y * (sineX * sineY * cosineZ - cosineX * sineZ);
                            field<f32>(b110, 0x10) = cosineX * cosineZ * sineY + sineX * sineZ;
                        }
                        nn::math::MTX34Mult(matrix34f4, matrix34f3, matrix34f2);
                    L112:;
                        f32 x36 = field<f32>(b110, 0xC);
                        f32 x37 = field<f32>(b110, 0x10);
                        f32 x38 = field<f32>(b110, 0x14);
                        f32 x39 = field<f32>(b110, 0x18);
                        f32 x40 = field<f32>(b110, 0x1C);
                        f32 x41 = field<f32>(b110, 0x20);
                        f32 x42 = field<f32>(b110, 0x24);
                        mGlobalMtx.m[0][0] = field<f32>(b110, 0x8);
                        mGlobalMtx.m[0][1] = x36;
                        mGlobalMtx.m[0][2] = x37;
                        mGlobalMtx.m[0][3] = x38;
                        mGlobalMtx.m[1][0] = x39;
                        mGlobalMtx.m[1][1] = x40;
                        mGlobalMtx.m[1][2] = x41;
                        mGlobalMtx.m[1][3] = x42;
                        copy<4>((void*)mGlobalMtx.m[2], (void*)((s32)b110 + 0x28));
                        mFlags &= 0xBF;
                    }
                } else {
                    nn::math::MTX34Mult((sead::Matrix34f*)b110, parentMatrix, mUserMtx);
                    f32 x47 = field<f32>(b110, 0x4);
                    f32 x48 = field<f32>(b110, 0x8);
                    f32 x49 = field<f32>(b110, 0xC);
                    f32 x50 = field<f32>(b110, 0x10);
                    f32 x51 = field<f32>(b110, 0x14);
                    f32 x52 = field<f32>(b110, 0x18);
                    f32 x53 = field<f32>(b110, 0x1C);
                    mGlobalMtx.m[0][0] = field<f32>(b110, 0x0);
                    mGlobalMtx.m[0][1] = x47;
                    mGlobalMtx.m[0][2] = x48;
                    mGlobalMtx.m[0][3] = x49;
                    mGlobalMtx.m[1][0] = x50;
                    mGlobalMtx.m[1][1] = x51;
                    mGlobalMtx.m[1][2] = x52;
                    mGlobalMtx.m[1][3] = x53;
                    copy<4>((void*)mGlobalMtx.m[2], (void*)((s32)b110 + 32));
                    mFlags &= 0xBF;
                }
            }
            nw::ut::internal::LinkListNode* link = mChildren.mNode.mNext;
            while (link != &mChildren.mNode) {
                s32 child = (s32)((u8*)link + -0x4);
                if ((field<u8>(link, 0x40) & 1) != 0 || context->mUpdatesHiddenPanes) {
                    s32 v13 = context->mIsAlphaInherited;
                    s32 v14 = 0;
                    if (v13 != v14) {
                        v13 = field<s32>(child, 0xC);
                        v14 = 0;
                    }
                    s32 childAlpha = field<u8>(child, 0x45);
                    if (v13 != v14) childAlpha = toUInt((f32)(u32)childAlpha * context->mGlobalAlpha);
                    field<u8>(child, 0x46) = childAlpha;
                }
                link = link->mNext;
            }
            field<s32>(b110, 0x70) = (s32)b110 + 128;
            field<s32>(b110, 0x74) = 64;
            field<s32>(b110, 0xC0) = (s32)&mVisibleNum;
            field<s32>(b110, 0xC4) = -1;
            mVisibleNum = 0;
            collector = (PaneVisibilityCollector*)((s32)b110 + 0x70);
            field<s32>(b110, 0x7C) = 0;
            field<s32>(b110, 0x78) = 0;
            goto L143;
        }
        if (!isParentDirty) return;
    L4B:;
        mFlags = flags & 0xEF | 16;
        return;
    }
    if (isBatchLeader) goto LD;
    nw::lyt::Pane::calculateMatrix(context, isParentDirty);
    return;
LD:;
    nw::lyt::Pane::calculateMatrix(context, isParentDirty);
    field<s32>(b110, 0x0) = (s32)b110 + 16;
    field<s32>(b110, 0x4) = 64;
    field<s32>(b110, 0x50) = (s32)&mVisibleNum;
    field<s32>(b110, 0x54) = -1;
    mVisibleNum = 0;
    collector = (PaneVisibilityCollector*)b110;
    field<s32>(b110, 0xC) = 0;
    field<s32>(b110, 0x8) = 0;
L143:;
    collector->collect(this);
}

PartsPane::PartsPane(nw::lyt::ResPicture* resource, s32 a2, nw::lyt::BuildArgSet* args)
    : nw::lyt::Parts((nw::lyt::ResPane*)resource, (nw::lyt::ResPane*)a2, args)
{
    mBatch = NULL;
    mVisibleNum = 0;
    mVisibleNumMax = 0;
    mVisibles = NULL;
    mIsBatchMember = false;
    mIsBatchLeader = false;
}

void PaneVisibilityCollector::collect(PartsPane* root)
{
    s32 stackNum4;
    s32 siblingsEnd;
    s32 isRootVisible;
    s32 sibling;
    s32 nextPane;
    bool isPaneVisible;
    s32 stackNum;
    s32 stackSize = mStackSize;
    s32 isShown = root->mFlags & 1;
    if (isShown != 0) {
        stackNum = mStackNum;
        if (root->mGlobalAlpha != 0) goto L8_1;
    } else {
        stackNum = mStackNum;
        if (isShown != 0) goto L8_1;
    }
    isRootVisible = 0;
    goto L9;
L8_1:;
    isRootVisible = 1;
L9:;
    s32 v2 = isRootVisible;
    s32 v3 = 0;
    if (v2 != v3) {
        v2 = stackNum;
        v3 = 0;
    }
    if (v2 < v3) isRootVisible = (s32)mStack;
    if (v2 != v3) {
        if (v2 >= v3) {
            s32 v4 = stackNum + mStackFirst - 1;
            bool* stack2 = mStack;
            if (stackSize <= v4) v4 -= stackSize;
            isRootVisible = (s32)&stack2[v4];
        }
        isRootVisible = field<s8>(isRootVisible, 0x0);
    }
    if (stackNum < stackSize) {
        mStackNum = stackNum + 1;
        s32 stackSize2 = mStackSize;
        s32 v5 = stackNum + mStackFirst;
        if (v5 >= stackSize2) v5 -= stackSize2;
        mStack[v5] = isRootVisible;
    }
    BoolArray* visibles = mVisibles;
    s32 num = visibles->mNum;
    if (num < visibles->mNumMax) {
        bool* items = visibles->mItems;
        visibles->mNum = num + 1;
        items[num] = isRootVisible;
    }
    if ((s32)root->mChildren.mCount != 0) {
        s32 pane = (s32)((u8*)root->mChildren.mNode.mNext + -0x4);
        if (pane != 0) {
            for (;;) {
                if ((field<u8>(pane, 0x44) & 1) == 0 || field<u8>(pane, 0x46) == 0) {
                    isPaneVisible = false;
                } else {
                    isPaneVisible = true;
                    bool* stackNum2 = (bool*)mStackNum;
                    bool* p = stackNum2;
                    if ((s32)p < 0) stackNum2 = mStack;
                    if (p) {
                        if ((s32)p >= 0) {
                            s32 stackSize3 = mStackSize;
                            bool* stack3 = mStack;
                            bool* p2 = &stackNum2[mStackFirst - 1];
                            if (stackSize3 <= (s32)p2) p2 = &p2[stackSize3 * -1];
                            stackNum2 = &stack3[(s32)p2];
                        }
                        isPaneVisible = *stackNum2;
                    }
                }
                s32 stackSize4 = mStackSize;
                s32 stackNum3 = mStackNum;
                if (stackNum3 < stackSize4) {
                    mStackNum = stackNum3 + 1;
                    bool* stack4 = mStack;
                    s32 v7 = stackNum3 + mStackFirst;
                    if (v7 >= stackSize4) v7 -= stackSize4;
                    stack4[v7] = isPaneVisible;
                }
                BoolArray* visibles2 = mVisibles;
                s32 num2 = visibles2->mNum;
                if (num2 < visibles2->mNumMax) {
                    bool* items2 = visibles2->mItems;
                    visibles2->mNum = num2 + 1;
                    items2[num2] = isPaneVisible;
                }
                if (field<s32>(pane, 0x10) != 0) {
                    nextPane = field<s32>(pane, 0x14) - 4;
                    if (nextPane != 0) goto L66;
                }
                stackNum4 = mStackNum;
                if (stackNum4 > 0) mStackNum = stackNum4 - 1;
                siblingsEnd = field<s32>(pane, 0xC) + 0x14;
                sibling = field<s32>(pane != 0 ? pane + 4 : siblingsEnd, 0x0);
                if (sibling != siblingsEnd) {
                    nextPane = sibling - 4;
                    if (sibling != 4) goto L66;
                }
                for (;;) {
                    s32 stackNum5 = mStackNum;
                    pane = field<s32>(pane, 0xC);
                    if (stackNum5 > 0) mStackNum = stackNum5 - 1;
                    if ((u32)pane == (u32)(s32)root) return;
                    s32 parentSiblingsEnd = field<s32>(pane, 0xC) + 0x14;
                    s32 parentSibling = field<s32>(pane == 0 ? parentSiblingsEnd : pane + 4, 0x0);
                    if (parentSibling != parentSiblingsEnd) {
                        nextPane = parentSibling - 4;
                        if (nextPane != 0) break;
                    }
                }
            L66:;
                pane = nextPane;
            }
        }
    }
    s32 stackNum6 = mStackNum;
    if (stackNum6 > 0) mStackNum = stackNum6 - 1;
}
