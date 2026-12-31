#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/MassLawn.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Collision/CollisionShape.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/Vector.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void func_00235DC8();

void MassLawn::createUnits()
{
    s32 prevHeap;
    mUnitHeap.create(false);
    sead::Heap* heap = mUnitHeap.mHeap;
    if (!heap) {
        prevHeap = 1;
    } else {
        prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* units = operator new[](ptrNum * 0x104 + 8, NULL, 4);
        if (units) {
            field<s32>(units, 0x0) = 0x104;
            field<s32>(units, 0x4) = ptrNum;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)units + 0x8, (void*)&func_00235DC8, 0x104, ptrNum);
            units = (u8*)units + 0x8;
        }
        if (units) {
            mUnits.mBuffer = (MassGrassUnit*)units;
            mUnits.mSize = ptrNum;
        }
    }
    sead::Heap* heap2 = (sead::Heap*)prevHeap;
    if (prevHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    MassBlock** p3 = mBlocks.ptrs();
    s32 i = -1;
    MassBlock** blocksEnd = &p3[mBlocks.mPtrNum];
    while (p3 != blocksEnd) {
        i++;
        sead::Vector3f* position = &(*p3)->mPosition;
        initUnitModel(i);
        CollisionShape* shape = createShape(0);
        shape->mAttribute = 0x87;
        initUnitShape(i, position, shape);
        p3 = &p3[1];
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mShape = shape;
    }
}
