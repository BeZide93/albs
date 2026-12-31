#include "Library/PaneVisitor.hpp"

#include "Gfx/Color4u8.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/Material.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/MatrixContext.hpp"
#include "Layout/ResControl.hpp"
#include "Layout/TextBox.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/Font/DispCharacter.hpp"
#include "Library/FontCharStrmReader.hpp"
#include "Library/FontResFontBase.hpp"
#include "Library/FontStringDrawer.hpp"
#include "Library/FontStringDrawerEmpty.hpp"
#include "Library/Layout/ResPane.hpp"
#include "Library/Layout/ResPartsPaneBasicInfo.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/TagOperation.hpp"
#include "Library/Util/IAllocator.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Math/Vector.hpp"
#include "Message/MessageTag.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_003E6760();
extern s32 data_006BB328;
extern s32 data_006BB32C;

void nw::lyt::Pane::calculateMatrix(nw::lyt::MatrixContext* context, bool isParentDirty)
{
    sead::Matrix34f localMtx;
    f32 sinXValue;
    f32 cosXValue;
    sead::Matrix34f localMtx2;
    f32 sinZValue;
    f32 cosZValue;
    f32 sinYValue;
    f32 cosYValue;
    f32 sinZValue2;
    f32 cosZValue2;
    f32 m;
    u8 alpha2;
    s32 isMatrixDirty;
    f32 scaleX;
    f32 scaleY;
    u8 flags = mFlags;
    if ((flags & 1) != 0 || context->mUpdatesHiddenPanes) {
        nw::lyt::Pane* pane = (nw::lyt::Pane*)context->mIsAlphaInherited;
        s32 v = 0;
        if ((u32)(s32)pane != (u32)v) {
            pane = mParent;
            v = 0;
        }
        s32 alpha = mAlpha;
        if ((u32)(s32)pane != (u32)v) alpha = toUInt((f32)(u32)alpha * context->mGlobalAlpha);
        mGlobalAlpha = alpha;
        u8 ownAlpha = mAlpha;
        if (ownAlpha != 0) {
            isMatrixDirty = flags & 16;
            if (isMatrixDirty == 0) goto L28;
        } else if ((flags & 2) == 0) {
            isMatrixDirty = flags & 16;
            if (isMatrixDirty == 0) goto L28;
        } else {
            bool updatesTransparentPanes = context->mUpdatesTransparentPanes;
            if (!updatesTransparentPanes) {
                if (!isParentDirty) return;
                goto L2F;
            }
            isMatrixDirty = flags & 16;
            if (isMatrixDirty == 0) goto L28;
        }
        isMatrixDirty = 1;
    L28:;
        s32 isDirty = isMatrixDirty | isParentDirty;
        if ((flags & 64) != 0) {
            isDirty = 1;
            if ((mFlags & 2) == 0) goto L124;
        } else {
            nw::lyt::Pane* parent = mParent;
            sead::Matrix34f* parentMtx = !parent ? context->mViewMatrix : &parent->mGlobalMtx;
            if ((flags & 32) == 0) {
                if (isDirty == 0) {
                    if ((mFlags & 2) == 0) goto L124;
                } else {
                    mFlags = flags & 0xEF;
                    bool isLocationAdjusted = context->mIsLocationAdjusted;
                    if (isLocationAdjusted) {
                        scaleX = mScale.x;
                        scaleY = mScale.y;
                        if ((flags & 4) == 0) goto L51;
                    } else {
                        scaleX = mScale.x;
                        scaleY = mScale.y;
                        if (!isLocationAdjusted) goto L51;
                    }
                    scaleX *= context->mLocationAdjustScale.x;
                    scaleY *= context->mLocationAdjustScale.y;
                L51:;
                    u8 basePosition = mBasePosition;
                    f32 translateX = mTranslate.x;
                    f32 translateY = mTranslate.y;
                    f32 translateZ = mTranslate.z;
                    s32 parentHorizontal = (u32)(basePosition << 0x1A) >> 0x1E;
                    if (parentHorizontal == 1) {
                        translateX = translateX - mParent->mSize.x * 0.5f;
                    } else if (parentHorizontal == 2) {
                        translateX = translateX + mParent->mSize.x * 0.5f;
                    }
                    if ((s32)(basePosition >> 6) == 1) {
                        translateY = translateY + mParent->mSize.y * 0.5f;
                    } else if ((s32)(basePosition >> 6) == 2) {
                        translateY = translateY - mParent->mSize.y * 0.5f;
                    }
                    f32 rotateX = mRotate.x;
                    if (rotateX == 0.0f && mRotate.y == 0.0f) {
                        f32 rotateZ = mRotate.z;
                        if (rotateZ == 0.0f) {
                            m = parentMtx->m[1][2];
                            f32 m2 = parentMtx->m[2][2];
                            f32 m3 = parentMtx->m[1][1];
                            f32 m4 = parentMtx->m[0][1];
                            f32 m5 = parentMtx->m[0][2];
                            f32 m6 = parentMtx->m[2][1];
                            f32 m7 = parentMtx->m[0][0];
                            f32 m8 = parentMtx->m[1][0];
                            f32 m9 = parentMtx->m[2][0];
                            f32 m10 = parentMtx->m[0][3];
                            f32 m11 = parentMtx->m[1][3];
                            f32 m12 = parentMtx->m[2][3];
                            mGlobalMtx.m[0][2] = m5;
                            mGlobalMtx.m[0][3] = m5 * translateZ + m4 * translateY + m7 * translateX + m10;
                            mGlobalMtx.m[1][0] = m8 * scaleX;
                            mGlobalMtx.m[1][1] = m3 * scaleY;
                            mGlobalMtx.m[1][2] = m;
                            mGlobalMtx.m[1][3] = m * translateZ + m3 * translateY + m8 * translateX + m11;
                            mGlobalMtx.m[2][2] = m2;
                            mGlobalMtx.m[2][3] = m2 * translateZ + m6 * translateY + m9 * translateX + m12;
                            mGlobalMtx.m[2][0] = m9 * scaleX;
                            mGlobalMtx.m[2][1] = m6 * scaleY;
                            mGlobalMtx.m[0][0] = m7 * scaleX;
                            mGlobalMtx.m[0][1] = m4 * scaleY;
                            if ((mFlags & 2) == 0) goto L124;
                        } else {
                            nn::math::SinCosFIdx(&sinZValue, &cosZValue, rotateZ * 0.7111111f);
                            f32 cosZ = cosZValue;
                            f32 sinZ = sinZValue;
                            localMtx2.m[0][0] = scaleX * cosZ;
                            localMtx2.m[0][1] = -(scaleY * sinZ);
                            localMtx2.m[0][2] = 0.0f;
                            localMtx2.m[0][3] = translateX;
                            localMtx2.m[1][0] = scaleX * sinZ;
                            localMtx2.m[1][1] = scaleY * cosZ;
                            localMtx2.m[1][2] = 0.0f;
                            localMtx2.m[1][3] = translateY;
                            localMtx2.m[2][0] = 0.0f;
                            localMtx2.m[2][1] = 0.0f;
                            localMtx2.m[2][2] = 1.0f;
                            localMtx2.m[2][3] = translateZ;
                            nn::math::MTX34Mult(&mGlobalMtx, parentMtx, &localMtx2);
                            if ((mFlags & 2) == 0) goto L124;
                        }
                    } else {
                        nn::math::SinCosFIdx(&sinXValue, &cosXValue, rotateX * 0.7111111f);
                        nn::math::SinCosFIdx(&sinYValue, &cosYValue, mRotate.y * 0.7111111f);
                        nn::math::SinCosFIdx(&sinZValue2, &cosZValue2, mRotate.z * 0.7111111f);
                        f32 cosX = cosXValue;
                        f32 cosZ2 = cosZValue2;
                        f32 sinX = sinXValue;
                        f32 sinY = sinYValue;
                        f32 cosY = cosYValue;
                        f32 sinZ2 = sinZValue2;
                        localMtx.m[0][0] = scaleX * (cosY * cosZ2);
                        localMtx.m[0][1] = scaleY * (sinX * sinY * cosZ2 - cosX * sinZ2);
                        localMtx.m[0][2] = cosX * cosZ2 * sinY + sinX * sinZ2;
                        localMtx.m[0][3] = translateX;
                        localMtx.m[1][0] = scaleX * (cosY * sinZ2);
                        localMtx.m[1][1] = scaleY * (cosX * cosZ2 + sinX * sinY * sinZ2);
                        localMtx.m[1][2] = cosX * sinZ2 * sinY - sinX * cosZ2;
                        localMtx.m[1][3] = translateY;
                        localMtx.m[2][0] = -(scaleX * sinY);
                        localMtx.m[2][1] = scaleY * (sinX * cosY);
                        localMtx.m[2][2] = cosX * cosY;
                        localMtx.m[2][3] = translateZ;
                        nn::math::MTX34Mult(&mGlobalMtx, parentMtx, &localMtx);
                        if ((mFlags & 2) == 0) goto L124;
                    }
                }
            } else {
                isDirty = 1;
                nn::math::MTX34Mult(&mGlobalMtx, parentMtx, mUserMtx);
                if ((mFlags & 2) == 0) goto L124;
            }
        }
        alpha2 = mAlpha;
        if (alpha2 != 0xFF) {
            f32 globalAlpha = context->mGlobalAlpha;
            bool isAlphaInherited = context->mIsAlphaInherited;
            context->mGlobalAlpha = (f32)(u32)alpha2 * globalAlpha * 0.003921569f;
            context->mIsAlphaInherited = true;
            nw::ut::internal::LinkListNode* next = mChildren.mNode.mNext;
            while (next != &mChildren.mNode) {
                vcall<void>(((u8*)next + -0x4), 0x40, (s32)context, isDirty);
                next = next->mNext;
            }
            context->mGlobalAlpha = globalAlpha;
            context->mIsAlphaInherited = isAlphaInherited;
            return;
        }
    L124:;
        nw::ut::internal::LinkListNode* next2 = mChildren.mNode.mNext;
        if (next2 == &mChildren.mNode) return;
        do {
            vcall<void>(((u8*)next2 + -0x4), 0x40, (s32)context, isDirty);
            next2 = next2->mNext;
        } while (next2 != &mChildren.mNode);
        return;
    }
    if (!isParentDirty) return;
L2F:;
    mFlags = flags & 0xEF | 16;
    return;
}

void nw::lyt::Pane::prependChild(nw::lyt::Pane* child)
{
    mChildren.insert(mChildren.mNode.mNext, &child->mLink);
    child->mParent = this;
    child->mFlags = child->mFlags & 0xEF | 16;
}

void nw::lyt::Pane::setTranslate(sead::Vector3f* translate)
{
    f32 x = translate->x;
    f32 y = translate->y;
    mTranslate.z = translate->z;
    mTranslate.x = x;
    mTranslate.y = y;
    mFlags = mFlags & 0xEF | 16;
}

bool nw::lyt::Pane::accept(nw::lyt::PaneVisitor* visitor)
{
    return visitor->visitPane(this);
}

nw::lyt::Pane* nw::lyt::Pane::findPaneByName(const char* name, bool isRecursive)
{
    nw::lyt::Pane* self = this;
    const char* paneName = &self->mName[0];
    s32 i = 0;
    for (;;) {
        s32 character = (s8)paneName[i];
        if (character != (s8)name[i]) break;
        if (character != 0) {
            i++;
            if (i < 0x18) continue;
            return self;
        }
        return self;
    }
    if (isRecursive) {
        nw::ut::internal::LinkListNode* next = self->mChildren.mNode.mNext;
        nw::ut::internal::LinkListNode* end = &self->mChildren.mNode;
        while (next != end) {
            self = (nw::lyt::Pane*)vcall<s32>(((u8*)next + -0x4), 0x4C, (s32)name);
            if (self) return self;
            next = next->mNext;
        }
    }
    self = NULL;
    return self;
}

void nw::lyt::Pane::setColorElement(s32 index, u8 value)
{
    if (index == 16) {
        mAlpha = value;
        return;
    }
    setVtxColorElement(index, value);
}

nw::lyt::Material* nw::lyt::Pane::findMaterialByName(const char* name, bool isRecursive)
{
    nw::lyt::Material* material6;
    nw::lyt::Material* material7;
    s32 materialNum = getMaterialNum();
    s32 i = 0;
    if (materialNum != 0) {
        for (;;) {
            material6 = getMaterial(i);
            if (material6) {
                for (s32 j = 0; j < 0x1C; j++) {
                    s32 name2 = (s8)material6->mName[j];
                    if (name2 != (s8)name[j]) goto L1F;
                    if (name2 == 0) break;
                }
                material7 = material6;
                return material7;
            }
        L1F:;
            i++;
            if ((u32)i >= (u32)materialNum) goto L22;
        }
        material7 = material6;
        return material7;
    }
L22:;
    if (isRecursive) {
        nw::ut::internal::LinkListNode* next = mChildren.mNode.mNext;
        while (next != &mChildren.mNode) {
            material7 = (nw::lyt::Material*)vcall<s32>(((u8*)next + -0x4), 0x50, (s32)name);
            if (material7) return material7;
            next = next->mNext;
        }
    }
    return NULL;
}

void nw::lyt::Pane::setVtxColorElement(s32 index, u8 value)
{

}

nw::lyt::Pane* nw::lyt::Pane::findPaneByNameRecursive(const char* name)
{
    nw::lyt::Pane* self = this;
    const char* paneName = &self->mName[0];
    s32 i = 0;
    for (;;) {
        s32 character = (s8)paneName[i];
        if (character != (s8)name[i]) break;
        if (character != 0) {
            i++;
            if (i < 0x18) continue;
        }
        return self;
    }
    nw::ut::internal::LinkListNode* next = self->mChildren.mNode.mNext;
    nw::ut::internal::LinkListNode* end = &self->mChildren.mNode;
    while (next != end) {
        self = (nw::lyt::Pane*)vcall<s32>(((u8*)next + -0x4), 0x4C, (s32)name);
        if (self) return self;
        next = next->mNext;
    }
    return NULL;
}

nw::lyt::Material* nw::lyt::Pane::findMaterialByNameRecursive(const char* name)
{
    nw::lyt::Material* material6;
    nw::lyt::Material* material7;
    s32 materialNum = getMaterialNum();
    s32 i = 0;
    if (materialNum != 0) {
        for (;;) {
            material6 = getMaterial(i);
            if (material6) {
                for (s32 j = 0; j < 0x1C; j++) {
                    s32 name2 = (s8)material6->mName[j];
                    if (name2 != (s8)name[j]) goto L1E;
                    if (name2 == 0) break;
                }
                material7 = material6;
                return material7;
            }
        L1E:;
            i++;
            if ((u32)i >= (u32)materialNum) goto L21;
        }
        material7 = material6;
        return material7;
    }
L21:;
    nw::ut::internal::LinkListNode* next = mChildren.mNode.mNext;
    while (next != &mChildren.mNode) {
        material7 = (nw::lyt::Material*)vcall<s32>(((u8*)next + -0x4), 0x50, (s32)name);
        if (material7) return material7;
        next = next->mNext;
    }
    return NULL;
}

void nw::lyt::Pane::initialize()
{
    mParent = NULL;
    mFlags = 0;
    mExtUserData = NULL;
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mGlobalMtx, &sIdentityMtx34);
    mUserMtx = NULL;
}

nw::lyt::Pane::Pane(nw::lyt::ResPane* block, nw::lyt::BuildArgSet* args)
{
    f32 x;
    f32 height;
    char nameChar;
    char userDataChar;
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mChildren.mNode.mNext = &mChildren.mNode;
    mChildren.mCount = 0;
    mChildren.mNode.mPrev = &mChildren.mNode;
    mSize.x = 0.0f;
    mSize.y = 0.0f;
    initialize();
    nw::lyt::ResPartsPaneBasicInfo* basicInfo = args->mPaneBasicInfo;
    sead::Vector3f* translate = &block->mTranslate;
    sead::Vector3f* rotate = &block->mRotate;
    sead::Vector2f* scale = &block->mScale;
    sead::Vector2f* size = &block->mPaneSize;
    u8* alpha = &block->mAlpha;
    const char* userData = &block->mUserData[0];
    if (basicInfo) {
        u16 basicInfoFlags = field<u16>(args, 0x26);
        if ((basicInfoFlags & 8) != 0) translate = &basicInfo->mTranslate;
        if ((basicInfoFlags & 64) != 0) rotate = &basicInfo->mRotate;
        if ((basicInfoFlags & 32) != 0) scale = &basicInfo->mScale;
        if ((basicInfoFlags & 16) != 0) size = &basicInfo->mSize;
        if ((basicInfoFlags & 128) != 0) alpha = &basicInfo->mAlpha;
        if ((basicInfoFlags & 4) != 0) userData = &basicInfo->mUserData[0];
    }
    const char* nameDest = &mName[0];
    mBasePosition = block->mBasePosition;
    const char* nameSource = &block->mName[0];
    s32 i = 0;
    do {
        i++;
        *((char*)nameDest) = *nameSource;
        nameDest = &nameDest[1];
        nameChar = nameSource[1];
        nameSource = &nameSource[1];
    } while (nameChar != 0 && 0x18 > (u32)i);
    *((char*)nameDest) = 0;
    const char* userDataDest = &mUserData[0];
    s32 userDataIndex = 0;
    do {
        userDataIndex++;
        *((char*)userDataDest) = *userData;
        userDataDest = &userDataDest[1];
        userDataChar = userData[1];
        userData = &userData[1];
    } while (userDataChar != 0 && 8 > (u32)userDataIndex);
    *((char*)userDataDest) = 0;
    mExtUserData = args->mUserData;
    mTranslate = *translate;
    mRotate = *rotate;
    mScale = *scale;
    if (args->mOverrideResSet) {
        s32 partsScaleX = bits(args->mPartsScale.x);
        if (partsScaleX != 0x3F800000 || bits(args->mPartsScale.y) != 0x3F800000) {
            u8 partsFlags = block->mPartsFlags;
            if ((partsFlags & 1) == 0) {
                if ((partsFlags & 2) == 0) {
                    mSize.x = size->x * flt(partsScaleX);
                    height = size->y * args->mPartsScale.y;
                } else {
                    u8 basePosition = mBasePosition;
                    f32 parentScaleX = 1.0f;
                    f32 growRateY = 0.5f;
                    f32 growRateX = (basePosition & 3) == 0 ? parentScaleX : growRateY;
                    if ((s32)((u32)(basePosition << 0x1C) >> 0x1E) == 0) growRateY = parentScaleX;
                    f32 parentScaleY = parentScaleX;
                    nw::lyt::Pane* parentPane = args->mParentPane;
                    while (parentPane && (u32)parentPane->getRuntimeTypeInfo() != (u32)(s32)&sPartsTypeInfo) {
                        sead::Vector2f* parentScale = &parentPane->mScale;
                        parentPane = parentPane->mParent;
                        parentScaleX *= parentScale->x;
                        parentScaleY *= parentScale->y;
                    }
                    f32 partsWidth = args->mPartsSize.x;
                    f32 partsHeight = args->mPartsSize.y;
                    f32 addedHeight = (partsHeight * args->mPartsScale.y - partsHeight) * growRateY;
                    mSize.x = (partsWidth * args->mPartsScale.x - partsWidth) * growRateX / (parentScaleX * scale->x) + size->x;
                    height = addedHeight / (parentScaleY * scale->y) + size->y;
                }
                mSize.y = height;
                goto L9A;
            }
        }
    }
    mSize.x = size->x;
    mSize.y = size->y;
L9A:;
    u8 alphaValue = *alpha;
    mAlpha = alphaValue;
    mGlobalAlpha = alphaValue;
    u8 flags = block->mFlags;
    mFlags = flags;
    nw::lyt::BuildResSet* buildResSet = args->mOverrideResSet;
    if (buildResSet) {
        u16 basicInfoFlags2 = field<u16>(args, 0x26);
        if ((basicInfoFlags2 & 1) != 0) {
            s32 isVisible = basicInfoFlags2 & 2;
            if (isVisible != 0) isVisible = 1;
            mFlags = isVisible | flags & 0xFE;
        }
    }
    mFlags = mFlags & 0xEF | 16;
}

void nw::lyt::TextBox::allocateStringBuffer(u16 length)
{
    s32 commandBufferSize_;
    void* commandBuffer;
    if (length == 0) return;
    if ((u32)(length + 1) > mTextBufferLength) {
        freeStringBuffer();
        s32 memorySize_ = nw::font::DispStringBuffer::getMemorySize(length);
        if ((mTextFlags & 128) != 0) {
            commandBufferSize_ = 0;
        } else {
            commandBufferSize_ = nw::font::DispStringBuffer::getCommandBufferSize(length);
        }
        void* allocated = nw::lyt::allocateMemory((length + 1) * 2, 4);
        void* textBuffer = NULL;
        if (allocated) {
            s32 i = 0;
            if (length + 1 != 0) {
                do {
                    s32 character = (s32)((u8*)allocated + i * 2);
                    s32 offset = i << 1;
                    i++;
                    if ((s32)((u8*)allocated + offset) != 0) field<u16>(character, 0x0) = (s32)textBuffer;
                } while ((u32)i < (u32)(length + 1));
            }
            textBuffer = allocated;
        }
        void* memory = nw::lyt::allocateMemory(memorySize_, 4);
        if ((mTextFlags & 128) != 0) {
            commandBuffer = NULL;
        } else {
            commandBuffer = nw::lyt::allocateMemory(commandBufferSize_, 16);
        }
        field<s32>(this, 0x100) = (s32)commandBuffer;
        if (textBuffer) {
            if (memory && ((mTextFlags & 128) != 0 || commandBuffer)) {
                mTextBuffer = (const char16*)textBuffer;
                mTextBufferLength = length + 1;
                nw::font::DispStringBuffer::create(memory, commandBuffer, commandBufferSize_, length);
                mDispStringBuffer = (nw::font::DispStringBuffer*)memory;
                return;
            }
            nw::lyt::freeMemory(textBuffer);
        }
        if (memory) nw::lyt::freeMemory(memory);
        void* commandBuffer2 = (void*)field<s32>(this, 0x100);
        if (commandBuffer2) nw::lyt::freeMemory(commandBuffer2);
    }
}

void nw::lyt::freeMemory(void* p)
{
    nw::os::IAllocator* sLayoutAllocator2 = sLayoutAllocator;
    sLayoutAllocator2->free(p);
}

void* nw::lyt::allocateMemory(s32 size, s32 alignment)
{
    nw::os::IAllocator* sLayoutAllocator2 = sLayoutAllocator;
    return sLayoutAllocator2->alloc(size, (u8)alignment);
}

bool nw::lyt::TextBox::accept(nw::lyt::PaneVisitor* visitor)
{
    return visitor->visitTextBox(this);
}

void nw::lyt::TextBox::freeStringBuffer()
{
    if (mTextBuffer) {
        nw::lyt::freeMemory(mDispStringBuffer);
        void* commandBuffer = (void*)field<s32>(this, 0x100);
        if (commandBuffer) nw::lyt::freeMemory(commandBuffer);
        const char16* textBuffer = mTextBuffer;
        if (textBuffer) nw::lyt::freeMemory((void*)textBuffer);
        mDispStringBuffer = NULL;
        mTextBuffer = NULL;
        mTextBufferLength = 0;
        mTextLength = 0;
    }
}

void nw::lyt::TextBox::setVtxColorElement(s32 index, u8 value)
{
    s32 color = (s32)((u8*)this + (index & 3) + ((u32)index >> 3) * 4);
    mTextFlags = mTextFlags | (field<u8>(color, 0xAC) != value ? 1 : 0) << 2;
    field<u8>(color, 0xAC) = value;
}

void nw::lyt::TextBox::makeTextCommands(nw::font::StringDrawer* drawer)
{
    s32 writer[18];
    nw::font::ShadowParameter shadow;
    f32 x;
    ((nw::font::TextWriterBase*)writer)->construct();
    setUpTextWriter(((nw::font::TextWriterBase*)writer));
    ((nw::font::TextWriterBase*)writer)->mString = mDispStringBuffer;
    ((nw::font::TextWriterBase*)writer)->startPrint();
    ((nw::font::TextWriterBase*)writer)->print(mTextBuffer, mTextLength);
    ((nw::font::TextWriterBase*)writer)->endPrint();
    u8 textFlags = mTextFlags;
    s32 borderFlags = (textFlags & 16) != 0 ? 1 : 0;
    if ((textFlags & 32) == 0) borderFlags |= 2;
    if ((textFlags & 8) == 0) {
        drawer->buildTextCommands(((nw::font::TextWriterBase*)writer), NULL, borderFlags);
    } else {
        new (&shadow) sead::Color4u8();
        new (&shadow.mBottomColor) sead::Color4u8();
        field<s32>(&shadow, 0x0) = field<s32>(this, 0xE8);
        field<s32>(&shadow, 0x4) = field<s32>(this, 0xEC);
        shadow.mOffset = mShadowOffset;
        shadow.mScale = mShadowScale;
        shadow.mItalicOffset = mShadowItalicRatio * mFontSize.x;
        drawer->buildTextCommands(((nw::font::TextWriterBase*)writer), &shadow, borderFlags);
    }
    ((nw::font::TextWriterBase*)writer)->~TextWriterBase();
}

f32 nw::font::TextWriterBase::printGlyph(nw::font::Glyph* glyph)
{
    f32 width;
    f32 offset;
    s8 left = glyph->mLeft;
    f32 scaleX = mScaleX;
    u8 charWidth = glyph->mCharWidth;
    if (!mIsWidthFixed) {
        width = (f32)(u32)charWidth * scaleX;
        offset = (f32)left * scaleX;
    } else {
        width = mFixedWidth;
        offset = (width - (f32)(u32)charWidth * scaleX) * 0.5f + (f32)left * scaleX;
    }
    printGlyphAt(glyph, mCursorX + offset);
    mCursorX += width;
    return width;
}

void nw::font::TextWriterBase::printGlyphAt(nw::font::Glyph* glyph, f32 x)
{
    f32 texLeft;
    f32 scaledWidth;
    f32 scaledHeight;
    f32 texTop;
    f32 texBottom;
    f32 texRight;
    u8 glyphWidth = glyph->mGlyphWidth;
    u16 cellX = glyph->mCellX;
    u8 height = glyph->mHeight;
    u16 cellY = glyph->mCellY;
    u16 textureHeight = glyph->mTextureHeight;
    u16 textureWidth = glyph->mTextureWidth;
    f32 cursorY = mCursorY;
    f32 scaleY = mScaleY;
    f32 scaleX = mScaleX;
    if (mFont->unk5 == 0) {
        scaledWidth = (f32)(u32)glyphWidth * scaleX;
        scaledHeight = (f32)(u32)height * scaleY;
        texTop = 1.0f - (f32)(u32)cellY / (f32)(u32)textureHeight;
        texBottom = 1.0f - (f32)(u32)(cellY + height) / (f32)(u32)textureHeight;
        texLeft = (f32)(u32)cellX / (f32)(u32)textureWidth;
        texRight = (f32)(u32)(cellX + glyphWidth) / (f32)(u32)textureWidth;
    } else {
        x = x - scaleX * 0.5f;
        cursorY = cursorY - scaleY * 0.5f;
        texLeft = ((f32)(u32)cellX - 0.5f) / (f32)(u32)textureWidth;
        scaledWidth = ((f32)(u32)glyphWidth + 1.0f) * scaleX;
        scaledHeight = ((f32)(u32)height + 1.0f) * scaleY;
        texTop = 1.0f - ((f32)(u32)cellY - 0.5f) / (f32)(u32)textureHeight;
        texBottom = 1.0f - ((f32)(u32)(cellY + height) + 0.5f) / (f32)(u32)textureHeight;
        texRight = ((f32)(u32)(cellX + glyphWidth) + 0.5f) / (f32)(u32)textureWidth;
    }
    nw::font::DispStringBuffer* string = mString;
    u16 charNum = string->mCharNum;
    if ((u32)string->mCharNumMax > charNum) {
        string->mCharNum = charNum + 1;
        nw::font::DispCharacter* character = &mString->mCharacters[charNum];
        character->mWidth = toInt(scaledWidth * 16.0f);
        character->mHeight = toInt(scaledHeight * 16.0f);
        character->mX = toInt(x * 4.0f);
        character->mY = toInt(cursorY * 4.0f);
        character->mColors[0] = field<s32>(this, 0x0);
        character->mColors[1] = field<s32>(this, 0x4);
        character->mTexLeft = toInt(texLeft * 16384.0f);
        character->mTexTop = toInt(texTop * 16384.0f);
        character->mTexRight = toInt(texRight * 16384.0f);
        character->mTexBottom = toInt(texBottom * 16384.0f);
        nw::font::ResFontBase* font = mFont;
        s32 fontWidth = font->getWidth();
        s32 border = 0;
        character->mItalicOffset = toInt((f32)fontWidth * (mItalicRatio * mScaleX));
        character->mSheet = character->mSheet & 0x8000 | glyph->mSheet & ~0x8000;
        character->mTextureObject = glyph->mTextureObject;
        nw::font::ResFontBase* font2 = mFont;
        bool hasBorder = font2->hasBorder();
        u16 sheet = character->mSheet;
        if (hasBorder) border = 1;
        character->mSheet = sheet & ~0x8000 | 0x8000 & border << 0xF;
    }
}

void nw::font::TextWriterBase::startPrint()
{
    mIsPrinting = true;
    mString->mCharNum = 0;
    mString->mAreCommandsMade = false;
    nw::font::DispStringBuffer* string = mString;
    string->mShadowFlags = 0;
    nw::font::ResFontBase* font = mFont;
    s32 width = font->getWidth();
    string->mItalicOffset = toInt((f32)width * (mItalicRatio * mScaleX));
    field<s32>(string, 0x1C) = field<s32>(this, 0x0);
    field<s32>(string, 0x20) = field<s32>(this, 0x4);
}

void nw::font::TextWriterBase::setFontSize(f32 width, f32 height)
{
    nw::font::ResFontBase* font = mFont;
    s32 fontWidth = font->getWidth();
    nw::font::ResFontBase* font2 = mFont;
    f32 scaleX = width / (f32)fontWidth;
    s32 fontHeight = font2->getHeight();
    mScaleX = scaleX;
    mScaleY = height / (f32)fontHeight;
}

nw::font::DispStringBuffer* nw::font::DispStringBuffer::create(void* memory, void* commandBuffer, s32 commandBufferSize, s32 charNum)
{
    if (!memory) return (nw::font::DispStringBuffer*)memory;
    new (memory) nw::font::DispStringBuffer(charNum, commandBuffer, commandBufferSize);
    return (nw::font::DispStringBuffer*)memory;
}

s32 nw::font::DispStringBuffer::getCommandBufferSize(s32 charNum)
{
    return (charNum * 0x4E + 0xF & ~3) << 2;
}

s32 nw::font::DispStringBuffer::getMemorySize(s32 charNum)
{
    return (s32)(((s32)((u32)(charNum + 7) >> 3) + 3 & ~3) + (charNum << 5)) + 0x44;
}

void nw::font::TextWriterBase::endPrint()
{
    mIsPrinting = false;
}

// The base part of the constructor (the character writer).
nw::font::TextWriterBase* nw::font::TextWriterBase::initialize()
{
    __aeabi_vec_ctor_nocookie_nodtor(this, (void*)&func_003E6760, 4, 2);
    mFixedWidth = 0.0f;
    mItalicRatio = 0.0f;
    mFont = NULL;
    mString = NULL;
    mIsPrinting = false;
    mIsWidthFixed = false;
    field<u8>(this, 0x2E) = 0;
    field<s32>(this, 0x0) = -1;
    field<s32>(this, 0x4) = -1;
    mScaleX = 1.0f;
    mScaleY = 1.0f;
    mCursorX = 0.0f;
    mCursorY = 0.0f;
    field<f32>(this, 0x18) = 0.0f;
    return this;
}

nw::font::TextWriterBase::~TextWriterBase()
{
    func_0041E7C0();
}

nw::font::DispStringBuffer::DispStringBuffer(s32 charNum, void* commandBuffer, s32 commandBufferSize)
    : mCharNumMax(charNum), mCharNum(0), mAreCommandsMade(false), mCallFlags(0), mCommandWords(0), mSecondCommandBuffer(NULL)
{
    // The characters lie behind the object, and the bits behind them.
    mDrawnBits = (u8*)&mCharacters[mCharNumMax];
    mCommandWordsMax = (u32)commandBufferSize / sizeof(u32);
    mCommandBuffer = commandBuffer;
}

nw::font::Glyph::Glyph()
{
    unk11 = 0;
}

nw::lyt::Material* nw::lyt::Pane::getMaterial(s32 index)
{
    return NULL;
}

nw::lyt::Material* nw::lyt::Pane::getMaterial()
{
    s32 materialNum = getMaterialNum();
    if (materialNum == 0) return (nw::lyt::Material*)materialNum;
    return getMaterial(0);
}

nw::ut::Rect nw::lyt::Pane::getPaneRect()
{
    nw::ut::Rect result;
    f32 left = 0.0f;
    result.mLeft = left;
    result.mTop = left;
    result.mRight = left;
    result.mBottom = left;
    f32 top = left;
    u8 basePosition = mBasePosition;
    if ((basePosition & 3) == 0) {
        left = mSize.x * -0.5f;
    } else if ((basePosition & 3) == 2) {
        left = -mSize.x;
    }
    s32 verticalPosition = (u32)(basePosition << 0x1C) >> 0x1E;
    if (verticalPosition == 0) {
        top = mSize.y * 0.5f;
    } else if (verticalPosition == 2) {
        top = mSize.y;
    }
    result.mLeft = left;
    result.mTop = top;
    result.mRight = left + mSize.x;
    result.mBottom = top - mSize.y;
    return result;
}

u8 nw::lyt::Pane::getMaterialNum()
{
    return 0;
}

s32 GameTextBox::getUserDataNum()
{
    nw::lyt::ResBlock* extUserData = mExtUserData;
    if (extUserData) extUserData = (nw::lyt::ResBlock*)field<u16>(extUserData, 0x8);
    return (s32)extUserData;
}

nw::lyt::Material* nw::lyt::TextBox::getMaterial(s32 index)
{
    return index == 0 ? mMaterial : NULL;
}

F2 nw::lyt::TextBox::getTextOffset(sead::Vector2f* size, bool isRounded)
{
    f32 offsetX;
    f32 offsetY;
    u8 textPosition = mTextPosition;
    if ((textPosition & 3) == 0) {
        f32 halfWidth = size->x * 0.5f;
        if (!isRounded) {
            offsetX = halfWidth;
        } else {
            offsetX = ceilf(halfWidth);
        }
    } else {
        offsetX = (textPosition & 3) != 2 ? 0.0f : size->x;
    }
    s32 verticalPosition = (u32)(textPosition << 0x1C) >> 0x1E;
    if (verticalPosition == 0) {
        f32 halfHeight = size->y * 0.5f;
        if (!isRounded) {
            offsetY = halfHeight;
        } else {
            offsetY = ceilf(halfHeight);
        }
    } else {
        offsetY = verticalPosition != 2 ? 0.0f : size->y;
    }
    return pack(offsetX, offsetY);
}

u8 nw::lyt::TextBox::getMaterialNum()
{
    s32 material = (s32)mMaterial;
    if (material != 0) material = 1;
    return material;
}

f32 nw::font::TextWriterBase::getFontAscent()
{
    nw::font::ResFontBase* font = mFont;
    s32 ascent = font->getAscent();
    return (f32)ascent * mScaleY;
}

nw::font::CharStrmReader nw::font::ResFontBase::getCharStrmReader()
{
    nw::font::CharStrmReader result;
    s32 readFunction = 0;
    s32 readAdjustment = 0;
    if (getEncoding() == 1) {
        readFunction = data_006BB328;
        readAdjustment = data_006BB32C;
    }
    result.mText = NULL;
    result.mReadFunction = readFunction;
    result.mReadAdjustment = readAdjustment;
    return result;
}

f32 ceilf(f32 x)
{
    s32 value = bits(x);
    s32 exponent = (s32)((u32)(value << 1) >> 0x18) - 0x7F;
    if (exponent >= 0x17) return x;
    if (exponent >= 0) {
        if ((value & lsr(0x7FFFFF, exponent)) == 0) return x;
        if (x + 1e30f > 0.0f) {
            if (value > 0) value += lsr(0x800000, exponent);
            value &= ~lsr(0x7FFFFF, exponent);
        }
    } else if (0.0f < x + 1e30f) {
        s32 oldValue = value;
        if (oldValue > 0) {
            value = 0x3F800000;
        } else if (oldValue < 0) {
            value = (s32)(s32)0x80000000;
        }
    }
    return flt(value);
}

f32 nw::font::TextWriterBase::adjustCursor(f32* x, f32* y, const char16* text, s32 length)
{
    nw::font::TextWriterBase writer;
    nw::ut::Rect rect;
    f32 newX;
    f32 newY;
    f32 width = 0.0f;
    f32 height = width;
    s32 alignFlags = 0x333 & mDrawFlags;
    if (alignFlags != 0x300 && alignFlags != 0) {
        rect.mLeft = width;
        rect.mTop = width;
        rect.mRight = width;
        rect.mBottom = width;
        memcpy(&writer, this, 0x48);
        writer.calculateStringRect(&rect, text, length);
        width = rect.mLeft + rect.mRight;
        height = rect.mTop + rect.mBottom;
    }
    s32 horizontalAlign = mDrawFlags & 0x30;
    if (horizontalAlign == 16) {
        f32 halfWidth = ceilf(width * 0.5f);
        newX = *x - halfWidth;
    } else {
        if (horizontalAlign != 32) goto L33;
        newX = *x - width;
    }
    *x = newX;
L33:;
    s32 verticalAlign = mDrawFlags & 0x300;
    if (verticalAlign == 0x100) {
        f32 halfHeight = ceilf(height * 0.5f);
        newY = *y - halfHeight;
    } else {
        if (verticalAlign != 0x200) goto L41;
        newY = *y - height;
    }
    *y = newY;
L41:;
    s32 lineAlign = mDrawFlags & 3;
    if (lineAlign == 1) {
        f32 halfLineWidth = calculateLineWidth(text, length) * 0.5f;
        f32 roundedHalf = ceilf(width * 0.5f);
        f32 roundedHalfLine = ceilf(halfLineWidth);
        mCursorX = *x + (roundedHalf - roundedHalfLine);
    } else if (lineAlign != 2) {
        mCursorX = *x;
    } else {
        f32 lineWidth = calculateLineWidth(text, length);
        mCursorX = *x + (width - lineWidth);
    }
    if ((0x300 & ~mDrawFlags) == 0) {
        mCursorY = *y;
    } else {
        f32 fontAscent_ = getFontAscent();
        mCursorY = fontAscent_ + *y;
    }
    return width;
}

f32 nw::font::TextWriterBase::calculateLineWidth(const char16* text, s32 length)
{
    nw::ut::Rect rect;
    s32 writer[22];
    const char16* textPtr;
    f32 x16;
    f32 x17;
    field<s32>(writer, 0x54) = (s32)this;
    textPtr = text;
    field<f32>(writer, 0x4C) = x16;
    field<f32>(writer, 0x50) = x17;
    rect.mLeft = 0.0f;
    rect.mTop = 0.0f;
    rect.mRight = 0.0f;
    rect.mBottom = 0.0f;
    memcpy(writer, this, 0x48);
    field<f32>(writer, 0x10) = 0.0f;
    field<f32>(writer, 0x14) = 0.0f;
    ((nw::font::TextWriterBase*)writer)->calculateLineRect(&rect, &textPtr, length);
    return rect.mRight - rect.mLeft;
}

// True if the line had to be broken because of mWidthLimit.
static u16 readNextChar(nw::font::CharStrmReader* reader)
{
    return (reader->*(u16 (nw::font::CharStrmReader::*&)())reader->mReadFunction)();
}

static nw::ut::Rect makeRect(f32 left, f32 top, f32 right, f32 bottom)
{
    nw::ut::Rect rect;
    rect.mLeft = left;
    rect.mTop = top;
    rect.mRight = right;
    rect.mBottom = bottom;
    return rect;
}

bool nw::font::TextWriterBase::calculateLineRect(nw::ut::Rect* rect, const char16** text, s32 length)
{
    const char16* const end = *text + length;
    const bool hasWidthLimit = mWidthLimit < 3.40282347e38f;
    const char16* previousText = NULL;
    const f32 startX = 0.0f;
    f32 x = startX;
    bool hasCharSpace = false;
    bool isLimitReached = false;
    bool endsLine = false;

    nw::font::PrintContext context;
    context.mWriter = this;
    context.mText = *text;
    context.mTextEnd = end;
    context.mOriginX = 0.0f;
    context.mOriginY = 0.0f;
    context.mScaleX = mScaleX;
    context.mScaleY = mScaleY;
    context.mFlags = 0;
    context.mPreviousCode = 0;

    nw::font::CharStrmReader reader = mFont->getCharStrmReader();

    const f32 height = mLineSpace + (f32)(mFont != NULL ? mFont->getLineFeed() : 0) * mScaleY - mLineSpace;
    rect->mLeft = 0.0f;
    rect->mRight = 0.0f;
    rect->mTop = height < 0.0f ? height : 0.0f;
    rect->mBottom = height > 0.0f ? height : 0.0f;

    reader.mText = *text;
    for (;;) {
        // A line that gets too long ends before the character that is too much.
        const u16 code = endsLine ? '\n' : readNextChar(&reader);
        endsLine = false;
        if (reader.mText > end) break;

        if (code < ' ') {
            nw::ut::Rect tagRect = makeRect(x, 0.0f, 0.0f, 0.0f);
            context.mText = reader.mText;
            context.mFlags = hasCharSpace ? 0 : 1;
            mCursorX = x;

            if (hasWidthLimit && code != '\n' && previousText != NULL) {
                nw::font::PrintContext triedContext = context;
                nw::font::TextWriterBase writer = *this;
                nw::ut::Rect triedRect = makeRect(0.0f, 0.0f, 0.0f, 0.0f);
                triedContext.mWriter = &writer;
                mTagProcessor->calcRect(&triedRect, code, &triedContext);
                if (triedRect.mRight - triedRect.mLeft > 0.0f && writer.mCursorX - context.mOriginX > mWidthLimit) {
                    isLimitReached = true;
                    endsLine = true;
                    context.mPreviousCode = 0;
                    reader.mText = previousText;
                    continue;
                }
            }

            const TagOperation operation = mTagProcessor->calcRect(&tagRect, code, &context);
            reader.mText = context.mText;
            rect->mLeft = rect->mLeft > tagRect.mLeft ? tagRect.mLeft : rect->mLeft;
            rect->mTop = rect->mTop > tagRect.mTop ? tagRect.mTop : rect->mTop;
            rect->mRight = rect->mRight < tagRect.mRight ? tagRect.mRight : rect->mRight;
            rect->mBottom = rect->mBottom < tagRect.mBottom ? tagRect.mBottom : rect->mBottom;
            x = mCursorX;

            if (operation == cTagOperation_EndDraw) {
                *text += length;
                return false;
            }
            if (operation == cTagOperation_NextLine) break;
            if (operation == cTagOperation_NoCharSpace) {
                hasCharSpace = false;
            } else if (operation == cTagOperation_CharSpace) {
                hasCharSpace = true;
            }
        } else {
            f32 nextX = x;
            if (hasCharSpace) nextX += mCharSpace;
            if (mIsWidthFixed) {
                nextX += mFixedWidth;
            } else {
                nextX += (f32)mFont->getCharWidth(code) * mScaleX;
            }
            nextX += (f32)mFont->getKerning(context.mPreviousCode, code) * mScaleX;
            if (hasWidthLimit && previousText != NULL && nextX - startX > mWidthLimit) {
                isLimitReached = true;
                endsLine = true;
                context.mPreviousCode = 0;
                reader.mText = previousText;
                continue;
            }
            x = nextX;
            rect->mLeft = rect->mLeft > x ? x : rect->mLeft;
            rect->mRight = rect->mRight < x ? x : rect->mRight;
            hasCharSpace = true;
            context.mPreviousCode = code;
        }
        if (hasWidthLimit) previousText = reader.mText;
    }
    *text = reader.mText;
    return isLimitReached;
}

void nw::font::TextWriterBase::calculateStringRect(nw::ut::Rect* rect, const char16* text, s32 length)
{
    s32 textPtr[2];
    nw::ut::Rect lineRect;
    field<s32>(textPtr, 0x0) = (s32)text;
    rect->mLeft = 0.0f;
    rect->mRight = 0.0f;
    rect->mTop = 0.0f;
    rect->mBottom = 0.0f;
    mCursorX = 0.0f;
    const char16* end = &text[length];
    mCursorY = 0.0f;
    do {
        lineRect.mLeft = 0.0f;
        lineRect.mTop = 0.0f;
        lineRect.mRight = 0.0f;
        lineRect.mBottom = 0.0f;
        calculateLineRect(&lineRect, (const char16**)textPtr, length);
        f32 left = rect->mLeft;
        f32 lineLeft = lineRect.mLeft;
        length = (s32)((u8*)end + -field<s32>(textPtr, 0x0)) >> 1;
        f32 top = rect->mTop;
        if (left > lineLeft) left = lineLeft;
        rect->mLeft = left;
        f32 lineTop = lineRect.mTop;
        f32 right = rect->mRight;
        if (!(top > lineTop)) lineTop = top;
        rect->mTop = lineTop;
        f32 lineRight = lineRect.mRight;
        f32 bottom = rect->mBottom;
        if (!(right < lineRight)) lineRight = right;
        rect->mRight = lineRight;
        f32 lineBottom = lineRect.mBottom;
        if (!(bottom < lineBottom)) lineBottom = bottom;
        rect->mBottom = lineBottom;
    } while (length > 0);
}

void nw::font::TextWriterBase::print(const char16* text, s32 length)
{
    nw::font::TextWriterBase writer;
    memcpy(&writer, this, 0x48);
    writer.printImpl(text, length);
    copy<2>(&mCursorX, &writer.mCursorX);
}

f32 nw::font::TextWriterBase::printImpl(const char16* text, s32 length)
{
    const bool hasWidthLimit = mWidthLimit < 3.40282347e38f;
    const char16* previousText = text;
    const char16* lineText = text;
    f32 lineWidth = 0.0f;
    bool hasCharSpace = false;
    bool endsLine = false;

    f32 startX = mCursorX;
    f32 startY = mCursorY;
    const f32 oldCursorY = startY;
    f32 textWidth = adjustCursor(&startX, &startY, text, length);
    const f32 offsetY = oldCursorY - mCursorY;

    nw::font::PrintContext context;
    context.mWriter = this;
    context.mText = text;
    context.mTextEnd = text + length;
    context.mOriginX = startX;
    context.mOriginY = startY;
    context.mScaleX = mScaleX;
    context.mScaleY = mScaleY;
    context.mFlags = 0;
    context.mPreviousCode = 0;

    nw::font::CharStrmReader reader = mFont->getCharStrmReader();
    reader.mText = text;
    mTagProcessor->beginPrint(&context);

    for (;;) {
        // A line that gets too long ends before the character that is too much.
        const u16 code = endsLine ? '\n' : readNextChar(&reader);
        endsLine = false;
        if (reader.mText - text > length) break;

        if (code < ' ') {
            context.mText = reader.mText;
            context.mFlags = hasCharSpace ? 0 : 1;

            if (hasWidthLimit && code != '\n' && previousText != lineText) {
                nw::font::PrintContext triedContext = context;
                nw::font::TextWriterBase writer = *this;
                nw::ut::Rect triedRect = makeRect(0.0f, 0.0f, 0.0f, 0.0f);
                triedContext.mWriter = &writer;
                mTagProcessor->calcRect(&triedRect, code, &triedContext);
                if (triedRect.mRight - triedRect.mLeft > 0.0f && writer.mCursorX - context.mOriginX > mWidthLimit) {
                    endsLine = true;
                    context.mPreviousCode = 0;
                    reader.mText = previousText;
                    continue;
                }
            }

            const TagOperation operation = mTagProcessor->process(code, &context);
            lineWidth = mCursorX - startX;
            if (operation == cTagOperation_NextLine) {
                const s32 align = mDrawFlags & 3;
                if (align == 1) {
                    const f32 width = calculateLineWidth(context.mText, length - (context.mText - text));
                    mCursorX = context.mOriginX + (ceilf(textWidth * 0.5f) - ceilf(width * 0.5f));
                } else if (align == 2) {
                    const f32 width = calculateLineWidth(context.mText, length - (context.mText - text));
                    mCursorX = context.mOriginX + (textWidth - width);
                } else {
                    const f32 width = mCursorX - context.mOriginX;
                    mCursorX = context.mOriginX;
                    textWidth = width > textWidth ? width : textWidth;
                }
                if (hasWidthLimit) lineText = reader.mText;
                hasCharSpace = false;
            } else if (operation == cTagOperation_NoCharSpace) {
                hasCharSpace = false;
            } else if (operation == cTagOperation_CharSpace) {
                hasCharSpace = true;
            } else if (operation == cTagOperation_EndDraw) {
                break;
            }
            reader.mText = context.mText;
        } else {
            const f32 cursorY = mCursorY;
            const f32 kerning = (f32)mFont->getKerning(context.mPreviousCode, code) * mScaleX;
            nw::font::Glyph glyph;
            mFont->getGlyph(&glyph, code);

            f32 nextWidth = lineWidth;
            if (hasCharSpace) nextWidth += mCharSpace;
            nextWidth += mIsWidthFixed ? mFixedWidth : (f32)(u32)glyph.mCharWidth * mScaleX;
            nextWidth += kerning;
            if (hasWidthLimit && previousText != lineText && nextWidth > mWidthLimit) {
                endsLine = true;
                context.mPreviousCode = 0;
                reader.mText = previousText;
                continue;
            }
            lineWidth = nextWidth;

            if (hasCharSpace) mCursorX += mCharSpace;
            hasCharSpace = true;
            mCursorX += kerning;
            mCursorY += (f32)-mFont->getBaselineOffset() * mScaleY;
            printGlyph(&glyph);
            mCursorY = cursorY;
            context.mPreviousCode = code;
        }
        if (hasWidthLimit) previousText = reader.mText;
    }

    const f32 width = mCursorX - context.mOriginX;
    textWidth = textWidth < width ? width : textWidth;
    const s32 verticalOrigin = mDrawFlags & 0x300;
    if (verticalOrigin == 0x100 || verticalOrigin == 0x200) {
        mCursorY = oldCursorY;
    } else {
        mCursorY += offsetY;
    }
    mTagProcessor->endPrint(&context);
    return textWidth;
}

// The constructor; named as a function because it answers with its own object.
nw::font::TextWriterBase* nw::font::TextWriterBase::construct()
{
    nw::font::TextWriterBase* textWriterBase = initialize();
    textWriterBase->mTagProcessor = &sDefaultTagProcessor;
    textWriterBase->mWidthLimit = 3.40282347e38f;
    textWriterBase->mTabWidth = 4;
    textWriterBase->mDrawFlags = 0;
    textWriterBase->mCharSpace = 0.0f;
    textWriterBase->mLineSpace = 0.0f;
    return textWriterBase;
}
