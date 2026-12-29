#include "Actor/Object/MassGrassUnitInit.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassGrassBase.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Collision/CollisionShape.hpp"
#include "Gfx/ConstantColorHook.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void func_0038793C();

void MassGrassBase::initUnitShape(s32 index, sead::Vector3f* position, CollisionShape* shape)
{
    f32 z = position->z;
    f32 shapeY = position->y + field<f32>(shape, 0x58);
    shape->mPosition.x = position->x;
    shape->mPosition.y = shapeY;
    shape->mPosition.z = z;
    shape->update();
    shape->mFlags |= 0x2000085;
    HitInfo* hitInfo_ = new HitInfo();
    MassGrassUnit* buffer = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer = &buffer[index];
    buffer->mHitInfo = hitInfo_;
}

void MassGrassBase::initUnitModel(s32 index)
{
    s32 v = index * 0x41;
    s32 size = mUnits.mSize;
    ActorModel* model = mModels.at(index);
    MassGrassUnit* buffer = mUnits.mBuffer;
    if ((u32)size > (u32)index) buffer = (MassGrassUnit*)((u8*)buffer + v * 4);
    buffer->mModel = model;
    MassGrassUnit* buffer2 = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer2 = (MassGrassUnit*)((u8*)buffer2 + v * 4);
    buffer2->mModel->setMeshVisible(false, 0);
    MassGrassUnit* buffer3 = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer3 = (MassGrassUnit*)((u8*)buffer3 + v * 4);
    buffer3->mModel->setMeshVisible(true, 1);
    void* p = operator new(0x58);
    void* newHook = p;
    if (newHook) {
        __aeabi_memclr(p, 0x58);
        new (newHook) sead::IDisposer();
        field<s32>(newHook, 0x10) = 0;
        field<s32>(newHook, 0x14) = 0;
        field<s32>(newHook, 0x18) = (s32)newHook;
        field<s32>(newHook, 0x1C) = 0;
        field<s32>(newHook, 0x20) = 0;
        field<u8>(newHook, 0x38) = 0;
        field<s32>(newHook, 0x0) = (s32)data_006E83AC;
        s32 v10 = data_0069E73C;
        s32 v11 = data_0069E740;
        if ((s32)((u8*)newHook + 0x24) != 0) {
            field<s32>(newHook, 0x28) = (s32)newHook;
            field<s32>(newHook, 0x2C) = v10;
            field<s32>(newHook, 0x30) = v11;
            field<s32>(newHook, 0x24) = (s32)data_006F7B6C;
        }
        field<s32>(newHook, 0x20) = (s32)((u8*)newHook + 0x24);
        field<s32>(newHook, 0x0) = (s32)data_006E62C8;
        __aeabi_vec_ctor_nocookie_nodtor((u8*)newHook + 0x39, (void*)&func_0038793C, 5, 6);
        p = newHook;
    }
    MassGrassUnit* buffer4 = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer4 = (MassGrassUnit*)((u8*)buffer4 + v * 4);
    buffer4->mColorHook = (ConstantColorHook*)p;
    s32 v13 = mUnits.mSize;
    MassGrassUnit* buffer5 = mUnits.mBuffer;
    if ((u32)v13 > (u32)index) buffer5 = (MassGrassUnit*)((u8*)buffer5 + v * 4);
    ConstantColorHook* colorHook = buffer5->mColorHook;
    MassGrassUnit* buffer6 = mUnits.mBuffer;
    if ((u32)v13 > (u32)index) buffer6 = (MassGrassUnit*)((u8*)buffer6 + v * 4);
    u32* constantColor = buffer6->mModel->getConstantColor(0, 0);
    colorHook->mColors[0].mIsUsed = true;
    field<s32>(colorHook, 0x39) = *constantColor;
    s32 v14 = mUnits.mSize;
    MassGrassUnit* buffer7 = mUnits.mBuffer;
    if ((u32)v14 > (u32)index) buffer7 = (MassGrassUnit*)((u8*)buffer7 + v * 4);
    ConstantColorHook* colorHook2 = buffer7->mColorHook;
    MassGrassUnit* buffer8 = mUnits.mBuffer;
    if ((u32)v14 > (u32)index) buffer8 = (MassGrassUnit*)((u8*)buffer8 + v * 4);
    u32* p5 = buffer8->mModel->getConstantColor(0, 1);
    colorHook2->mColors[1].mIsUsed = true;
    field<s32>(colorHook2, 0x3E) = *p5;
    s32 v15 = mUnits.mSize;
    MassGrassUnit* buffer9 = mUnits.mBuffer;
    if ((u32)v15 > (u32)index) buffer9 = (MassGrassUnit*)((u8*)buffer9 + v * 4);
    ConstantColorHook* colorHook3 = buffer9->mColorHook;
    MassGrassUnit* buffer10 = mUnits.mBuffer;
    if ((u32)v15 > (u32)index) buffer10 = (MassGrassUnit*)((u8*)buffer10 + v * 4);
    u32* p6 = buffer10->mModel->getConstantColor(0, 2);
    colorHook3->mColors[2].mIsUsed = true;
    field<s32>(colorHook3, 0x43) = *p6;
    s32 v16 = mUnits.mSize;
    s32 v17 = (s32)((u32)v16 > (u32)index ? (u8*)mUnits.mBuffer + v * 4 : (u8*)mUnits.mBuffer);
    MassGrassUnit* buffer11 = mUnits.mBuffer;
    if ((u32)v16 > (u32)index) buffer11 = (MassGrassUnit*)((u8*)buffer11 + v * 4);
    u32* constantColor5 = buffer11->mModel->getConstantColor(0, 0);
    field<s32>(v17, 0xF8) = *constantColor5;
    s32 v18 = mUnits.mSize;
    MassGrassUnit* buffer12 = mUnits.mBuffer;
    if ((u32)v18 > (u32)index) buffer12 = (MassGrassUnit*)((u8*)buffer12 + v * 4);
    u32* p7 = &buffer12->mOriginalColor2;
    MassGrassUnit* buffer13 = mUnits.mBuffer;
    if ((u32)v18 > (u32)index) buffer13 = (MassGrassUnit*)((u8*)buffer13 + v * 4);
    u32* constantColor7 = buffer13->mModel->getConstantColor(0, 1);
    *p7 = *constantColor7;
}
