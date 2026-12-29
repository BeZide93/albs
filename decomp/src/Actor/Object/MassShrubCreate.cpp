#include "Actor/Object/MassShrubCreate.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MassShrubBase.hpp"
#include "Actor/Object/MassShrubUnit.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Gfx/ConstantColor.hpp"
#include "Gfx/ConstantColorHook.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Library/CameraActivate.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void func_00239470();
void func_0038793C();
extern s32 data_0069E84C;
extern s32 data_0069E850;

void MassShrubBase::createUnits()
{
    s32 b50;
    s32 b4c[2];
    CollisionBody* touchBody;
    MassShrubUnit* unit;
    f32 x;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        s32 v = ptrNum * 9;
        void* p = operator new[](v * 0x18 + 8, NULL, 4);
        if (p) {
            field<s32>(p, 0x0) = 0xD8;
            field<s32>(p, 0x4) = ptrNum;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x8, (void*)&func_00239470, 0xD8, ptrNum);
            p = (u8*)p + 0x8;
        }
        if (p) {
            mUnits.mBuffer = (MassShrubUnit*)p;
            mUnits.mSize = ptrNum;
        }
    }
    MassBlock** p3 = mBlocks.ptrs();
    s32 i = 0;
    MassBlock** blocksEnd = &p3[mBlocks.mPtrNum];
    while (p3 != blocksEnd) {
        if ((u32)mUnits.mSize <= (u32)i) {
            unit = mUnits.mBuffer;
        } else {
            s32 v4 = i * 9;
            unit = (MassShrubUnit*)((u8*)mUnits.mBuffer + v4 * 24);
        }
        CollisionShape* collisionShape = createShape(0);
        field<f32>(collisionShape, 0x58) = 0.4f;
        field<f32>(collisionShape, 0x5C) = 1.0f;
        field<f32>(collisionShape, 0x60) = 0.4f;
        collisionShape->mFlags = collisionShape->mFlags & ~0x700 | 0x500;
        MassBlock* block = *p3;
        f32 blockX = block->mPosition.x;
        f32 blockY = block->mPosition.y;
        f32 shapeZ = block->mPosition.z - 0.2f;
        CollisionBody* body = new CollisionBody();
        unit->mBody = body;
        mShapeOffsetY = 0.5f;
        collisionShape->mFlags |= 0x85;
        collisionShape->mAttribute = 0x66;
        collisionShape->mPosition.x = blockX;
        collisionShape->mPosition.y = blockY + 0.5f;
        collisionShape->mPosition.z = shapeZ;
        collisionShape->update();
        field<s32>(body, 0x18) = (s32)collisionShape;
        b50 = mId;
        (body)->setOwner(&b50);
        field<u16>(body, 0x2C) = (u16)mRoom;
        sCollisionMgr->addStaticBody(body, 2);
        CollisionShape* touchShape = createShape(0);
        field<f32>(touchShape, 0x58) = 1.0f;
        field<f32>(touchShape, 0x5C) = 1.0f;
        field<f32>(touchShape, 0x60) = 1.0f;
        touchBody = new CollisionBody();
        unit->mTouchBody = touchBody;
        MassBlock* block2 = *p3;
        f32 touchX = block2->mPosition.x;
        f32 touchZ = block2->mPosition.z;
        f32 touchY = block2->mPosition.y + 0.5f;
        mShapeOffsetY = 0.5f;
        touchShape->mFlags |= 0x85;
        touchShape->mAttribute = 0x245;
        touchShape->mPosition.x = touchX;
        touchShape->mPosition.y = touchY;
        touchShape->mPosition.z = touchZ;
        touchShape->update();
        field<s32>(touchBody, 0x18) = (s32)touchShape;
        field<s32>(b4c, 0x0) = mId;
        (touchBody)->setOwner((s32*)b4c);
        field<u16>(touchBody, 0x2C) = (u16)mRoom;
        sCollisionMgr->addStaticBody(touchBody, 2);
        unit->mBaseModel = mModels.at(i);
        unit->mTopModel = mTopModels.at(i);
        unit->mAngleY = (*p3)->mAngleY;
        MassBlock* block3 = *p3;
        f32 x45 = block3->mPosition.x;
        f32 y2 = block3->mPosition.y;
        unit->mPosition.z = block3->mPosition.z;
        unit->mPosition.x = x45;
        unit->mPosition.y = y2;
        unit->mStartPosition = (*p3)->mPosition;
        unit->mHitInfo = new HitInfo();
        unit->mTouchInfo = new HitInfo();
        void* p10 = operator new(0x58);
        void* p11 = p10;
        if (p11) {
            __aeabi_memclr(p10, 0x58);
            new (p11) sead::IDisposer();
            field<s32>(p11, 0x10) = 0;
            field<s32>(p11, 0x14) = 0;
            field<s32>(p11, 0x18) = (s32)p11;
            field<s32>(p11, 0x1C) = 0;
            field<s32>(p11, 0x20) = 0;
            field<u8>(p11, 0x38) = 0;
            field<s32>(p11, 0x0) = (s32)data_006E83AC;
            s32 v27 = data_0069E84C;
            s32 v28 = data_0069E850;
            if ((s32)((u8*)p11 + 0x24) != 0) {
                field<s32>(p11, 0x28) = (s32)p11;
                field<s32>(p11, 0x2C) = v27;
                field<s32>(p11, 0x30) = v28;
                field<s32>(p11, 0x24) = (s32)data_006F7B6C;
            }
            field<s32>(p11, 0x20) = (s32)((u8*)p11 + 0x24);
            field<s32>(p11, 0x0) = (s32)data_006E62C8;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p11 + 0x39, (void*)&func_0038793C, 5, 6);
            p10 = p11;
        }
        unit->mTopColorHook = (ConstantColorHook*)p10;
        void* p14 = operator new(0x58);
        void* p15 = p14;
        if (p15) {
            __aeabi_memclr(p14, 0x58);
            new (p15) sead::IDisposer();
            field<s32>(p15, 0x10) = 0;
            field<s32>(p15, 0x14) = 0;
            field<s32>(p15, 0x18) = (s32)p15;
            field<s32>(p15, 0x1C) = 0;
            field<s32>(p15, 0x20) = 0;
            field<u8>(p15, 0x38) = 0;
            field<s32>(p15, 0x0) = (s32)data_006E83AC;
            s32 v34 = data_0069E84C;
            s32 v35 = data_0069E850;
            if ((s32)((u8*)p15 + 0x24) != 0) {
                field<s32>(p15, 0x28) = (s32)p15;
                field<s32>(p15, 0x2C) = v34;
                field<s32>(p15, 0x30) = v35;
                field<s32>(p15, 0x24) = (s32)data_006F7B6C;
            }
            field<s32>(p15, 0x20) = (s32)((u8*)p15 + 0x24);
            field<s32>(p15, 0x0) = (s32)data_006E62C8;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p15 + 0x39, (void*)&func_0038793C, 5, 6);
            p14 = p15;
        }
        unit->mBaseColorHook = (ConstantColorHook*)p14;
        u32* constantColor = unit->mTopModel->getConstantColor(0, 0);
        unit->mOriginalColor = *constantColor;
        u32* constantColor3 = unit->mTopModel->getConstantColor(0, 1);
        unit->mOriginalColor2 = *constantColor3;
        ConstantColorHook* topColorHook = unit->mTopColorHook;
        p3 = &p3[1];
        i++;
        topColorHook->mColors[0].mIsUsed = true;
        field<s32>(topColorHook, 0x39) = unit->mOriginalColor;
        ConstantColor* constantColor5 = &unit->mTopColorHook->mColors[1];
        constantColor5->mIsUsed = true;
        field<s32>(constantColor5, 0x0) = unit->mOriginalColor2;
        ConstantColorHook* baseColorHook = unit->mBaseColorHook;
        baseColorHook->mColors[0].mIsUsed = true;
        field<s32>(baseColorHook, 0x39) = unit->mOriginalColor;
        ConstantColor* constantColor6 = &unit->mBaseColorHook->mColors[1];
        constantColor6->mIsUsed = true;
        field<s32>(constantColor6, 0x0) = unit->mOriginalColor2;
    }
}

void MassShrubBase::createTopModels()
{
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mTopModels, ptrNum, NULL, 4);
        sead::Heap* heap = sead::Heap::getCurrent();
        MassBlock** p2 = mBlocks.ptrs();
        MassBlock** blocksEnd = &p2[mBlocks.mPtrNum];
        if (p2 != blocksEnd) {
            while (heap->getMaxAllocatableSize(4) >= 0x400) {
                ActorModel* actorModel = createActorModel(mProfile, 0, 0, 1, 0, 0);
                if (actorModel) {
                    MassBlock* block = *p2;
                    actorModel->mFlags |= 0x40000000;
                    makeMatrix(&actorModel->mMatrix, block->mAngleX, block->mAngleY, &block->mPosition);
                    MassBlock* block2 = *p2;
                    actorModel->mFlags |= 0x40000000;
                    actorModel->mScale = block2->mScale;
                    actorModel->updateMatrix();
                    s32 ptrNum2 = mTopModels.mPtrNum;
                    if (mTopModels.mPtrNumMax > ptrNum2) {
                        mTopModels.ptrs()[ptrNum2] = actorModel;
                        mTopModels.mPtrNum++;
                    }
                }
                p2 = &p2[1];
                if (p2 == blocksEnd) break;
            }
        }
    }
}
