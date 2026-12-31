#include "Math/RandomSelector.hpp"

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Heap/Heap.hpp"
#include "Library/CameraActivate.hpp"
#include "Math/RandomSelectorEntry.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 RandomSelector::select(sead::Random* random)
{
    s32 num = mNum;
    s32 i = 0;
    f32 weightSum = 0.0f;
    if (num > 0) {
        do {
            RandomSelectorEntry* entry = mEntries.at(i);
            i++;
            weightSum = entry->mWeight + weightSum;
        } while (num > i);
    }
    f32 rate = random->getF32();
    s32 num2 = mNum;
    s32 value = 0;
    s32 index = value;
    f32 rest = rate * weightSum;
    if (num2 > 0) {
        s32 ptrNum2 = mEntries.mPtrNum;
        do {
            rest = rest - (mEntries.at(index))->mWeight;
            value = ((u32)ptrNum2 > (u32)index ? mEntries.unsafeAt(index) : NULL)->mValue;
            if (rest < 0.0f) break;
            index++;
        } while (num2 > index);
    }
    return value;
}

void RandomSelector::clear()
{
    mNum = 0;
}

void RandomSelector::add(s32 value, f32 weight)
{
    s32 num = mNum;
    (mEntries.at(num))->mValue = value;
    s32 num2 = mNum;
    (mEntries.at(num2))->mWeight = weight;
    mNum++;
}

RandomSelector::RandomSelector(s32 numMax)
{
    mNum = 0;
    mEntries.mPtrNum = 0;
    mEntries.mPtrNumMax = 0;
    mEntries.ptrs() = NULL;
    mFreeEntry = NULL;
    mEntryBuffer = NULL;
    sead::Heap* heap = sead::Heap::getCurrent();
    if (numMax > 0) {
        void* buffer = operator new[](numMax * 0xC, heap, 4);
        if (buffer) {
            mFreeEntry = (RandomSelectorEntry*)buffer;
            if (numMax - 1 > 0) {
                s32 word = 0;
                s32 left = numMax - 1;
                do {
                    left--;
                    field<s32>(buffer, word * 4) = (s32)((u8*)buffer + word * 4 + 0x8);
                    word += 2;
                } while (left != 0);
            }
            field<s32>(buffer, numMax * 8 - 0x8) = 0;
            mEntryBuffer = (RandomSelectorEntry*)buffer;
            ((sead::PtrArrayImpl*)&mEntries)->setBuffer(numMax, (u8*)buffer + numMax * 8);
        }
    }
    if (sead::isRoomInPtrArray((sead::PtrArrayImpl*)&mEntries, 0, numMax)) {
        s32 ptrNum = mEntries.mPtrNum;
        if (ptrNum > 0) {
            RandomSelectorEntry** p2 = mEntries.ptrs();
            memmove(&p2[numMax], p2, ptrNum << 2);
        }
        s32 i = 0;
        if (numMax > 0) {
            do {
                RandomSelectorEntry* freeEntry = mFreeEntry;
                if (freeEntry) {
                    mFreeEntry = (RandomSelectorEntry*)freeEntry->mValue;
                    freeEntry->mValue = 0;
                    freeEntry->mWeight = 0.0f;
                }
                s32 slot = i;
                i++;
                mEntries.ptrs()[slot] = freeEntry;
            } while (i < numMax);
        }
        mEntries.mPtrNum += numMax;
    }
}

void ActorHeap::create(bool isLate)
{
    sActorMgr->createActorHeap(this, isLate);
}

void ActorHeap::destroy()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (!sActorMgr2) return;
    sActorMgr2->destroyActorHeap(this);
}
