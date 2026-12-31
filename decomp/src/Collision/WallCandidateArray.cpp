#include "Collision/WallCandidateArray.hpp"

#include "Actor/Map/MapSlitMeshArray.hpp"
#include "Actor/Object/MassRockCandidates.hpp"
#include "Collision/DirtyLayoutArray.hpp"
#include "Cutscene/DemoMgrRead.hpp"
#include "Gfx/DefaultShaderDrawList.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

WallCandidateArray::WallCandidateArray()
{
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    mFreeCandidates = NULL;
    mWork = NULL;
    if (mCandidates) {
        s32 offset = 0;
        s32 i = 0x1F;
        mFreeCandidates = &mCandidates[0];
        do {
            i--;
            field<s32>(this, offset * 4 + 0x14) = (s32)((u8*)this + offset * 4 + 0x20);
            offset += 3;
        } while (i != 0);
        mCandidates[31].mPolygon = NULL;
        mWork = &mCandidates[0];
        ((sead::PtrArrayImpl*)this)->setBuffer(32, (void*)mPtrWork);
    }
}

MassRockCandidates::MassRockCandidates()
{
    mArray.mPtrNum = 0;
    mArray.mPtrNumMax = 0;
    mArray.mPtrs = NULL;
    mFree = NULL;
    mEntries = NULL;
    if (mEntryBuffer) {
        s32 offset = 0;
        s32 i = 0xF;
        mFree = (void*)mEntryBuffer;
        do {
            i--;
            field<s32>(this, offset * 4 + 0x14) = (s32)&mEntryBuffer[offset * 4 + 8];
            offset += 2;
        } while (i != 0);
        field<s32>(this, 0x8C) = 0;
        mEntries = (void*)mEntryBuffer;
        ((sead::PtrArrayImpl*)this)->setBuffer(16, (void*)mPtrBuffer);
    }
}

DirtyLayoutArray::DirtyLayoutArray()
{
    mPtrNum = 0;
    mPtrNumMax = 0;
    mPtrs = NULL;
    setBuffer(0xA0, (void*)mBuffer);
}

DefaultShaderDrawList::DefaultShaderDrawList()
{
    mPtrNum = 0;
    mPtrNumMax = 0;
    mPtrs = NULL;
    setBuffer(4, (void*)mBuffer);
}

MapSlitMeshArray::MapSlitMeshArray()
{
    mPtrNum = 0;
    mPtrNumMax = 0;
    mPtrs = NULL;
    setBuffer(2, (void*)mBuffer);
}

bool chase(f32* value, f32 target, f32 step)
{
    s32 isReached;
    f32 next;
    f32 current = *value;
    if (!(current < target)) {
        if (!(current > target)) {
            isReached = 1;
            return isReached;
        }
        next = current - step;
        if (!(next <= target) && !(next > current)) goto L18;
    } else {
        next = current + step;
        if (!(target <= next) && !(current > next)) goto L18;
    }
    *value = target;
    isReached = 1;
    return isReached;
L18:;
    *value = next;
    return false;
}

s32 sead::TokenIterator::getAndForward(sead::BufferedSafeString* out)
{
    s32 num;
    s32 index = mIndex;
    s32 length = mString->calcLength();
    if (index < 0 || length < index) {
        num = 0;
    } else {
        s32 i = 0;
        const char* buffer = out->cstr();
        for (;;) {
            const char* source = &mString->mStringTop[index];
            if (*source == 0) break;
            const char* p3 = mDelimiter.cstr();
            s32 letter = (s8)*source;
            const char* delimiters = p3;
            for (s32 j = 0; j <= 0x40000; j++) {
                s32 delimiter = (s8)delimiters[j];
                if (delimiter == 0) break;
                if (delimiter == letter) goto L3A;
            }
            ((char*)buffer)[i] = letter;
            index++;
            i++;
        }
    L3A:;
        ((char*)buffer)[i] = 0;
        mIndex = index + 1;
        num = i;
    }
    return num;
}
