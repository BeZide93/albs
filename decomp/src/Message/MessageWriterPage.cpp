#include "Message/MessageWriterPage.hpp"

#include "Gfx/Drawable.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 compareModelDrawables(Drawable* a, Drawable* b)
{
    s32 materialKeyA = a->mMaterialSortKey;
    u32 keyA = a->mSortKey;
    s32 materialKeyB = b->mMaterialSortKey;
    u32 keyB = b->mSortKey;
    s32 isNotLess = (s32)((join(keyA, 0) + join(~keyB, 0) + join(((u32)materialKeyA >= (u32)materialKeyB), 0)) >> 32);
    s32 unused = keyA - keyB - (((u32)materialKeyA >= (u32)materialKeyB) ^ 1);
    return isNotLess != 0 ? ((s32)(materialKeyB ^ materialKeyA | keyB ^ keyA) != 0 ? 1 : 0) : -1;
}

// By the 64 bits of mSortKey and mMaterialSortKey.
s32 compareDrawables(Drawable* a, Drawable* b)
{
    s32 materialKeyA = a->mMaterialSortKey;
    u32 keyA = a->mSortKey;
    s32 materialKeyB = b->mMaterialSortKey;
    u32 keyB = b->mSortKey;
    s32 isNotLess = (s32)((join(keyA, 0) + join(~keyB, 0) + join(((u32)materialKeyA >= (u32)materialKeyB), 0)) >> 32);
    s32 unused = keyA - keyB - (((u32)materialKeyA >= (u32)materialKeyB) ^ 1);
    return isNotLess != 0 ? ((s32)(materialKeyB ^ materialKeyA | keyB ^ keyA) != 0 ? 1 : 0) : -1;
}

s32 compareListedDrawables(Drawable** a, Drawable** b)
{
    Drawable* drawableA = *a;
    Drawable* drawableB = *b;
    s32 materialKeyA = drawableA->mMaterialSortKey;
    u32 keyA = drawableA->mSortKey;
    s32 materialKeyB = drawableB->mMaterialSortKey;
    u32 keyB = drawableB->mSortKey;
    s32 isNotLess = (s32)((join(keyA, 0) + join(~keyB, 0) + join(((u32)materialKeyA >= (u32)materialKeyB), 0)) >> 32);
    s32 unused = keyA - keyB - (((u32)materialKeyA >= (u32)materialKeyB) ^ 1);
    return isNotLess != 0 ? ((s32)(materialKeyB ^ materialKeyA | keyB ^ keyA) != 0 ? 1 : 0) : -1;
}

void func_00429F50()
{

}

void func_00429F54()
{

}

void func_00429F58()
{

}

void func_00429F5C()
{

}

void func_00429F60()
{

}

void func_00429F64()
{

}

void func_00429F68()
{

}

u16 swapBytes16(u16 value)
{
    return (u16)(value << 8 | value >> 8);
}

u32 swapBytes32(u32 value)
{
    return rev(value);
}

u32 swapWordBytes(void* object, u32 value)
{
    return rev(value);
}

s32 toFrames(f32 seconds)
{
    f32 frames = seconds * 60.0f;
    return toInt(frames >= 0.0f ? frames + 0.5f : frames - 0.5f);
}

// Goes on to the next page; true if it has letters above the normal size.
bool MessageWriter::startPage()
{
    bool isStarted = mIsStarted;
    if (isStarted) {
        u16 letterNum = mLetterNum;
        if (letterNum != 0) startNextPage();
        u16 autoPageFrames = mAutoPageFrames;
        u8 showsAtOnce = mShowsAtOnce;
        mIsPageDone = false;
        mHasVisibleLetter = false;
        mDrawnLineNum = 0;
        mAutoPageTimer = autoPageFrames;
        mPauseTimer = 0;
        mPauseNum = 0;
        bool isDone = mIsDone;
        if (showsAtOnce == 0) {
            if (!isDone) return hasBigText(mText, mLetterNum << 1, mLineNum);
        } else {
            if (!isDone) {
                mLetterNum = mPageSize >> 1;
                return hasBigText(mText, mLetterNum << 1, mLineNum);
            }
            mLetterNum = letterNum;
        }
        isStarted = false;
        return isStarted;
    }
    return isStarted;
}

// True if one of the lines has a size command above 100 percent.
bool hasBigText(const char16* text, s32 size, s32 lineNum)
{
    const char16* tag;
    const char16* start = text;
    s32 line = 0;
    for (;;) {
        char16 letter = *text;
        if (letter == 0) break;
        if (letter == 0xA) {
            line = (u16)(line + 1);
            if ((u32)line >= (u32)lineNum) break;
        }
        s32 isBeforeStart = -((text >= start) ^ 1);
        if (-isBeforeStart - (((u32)size >= (u32)(s32)((u8*)text + -(s32)start)) ^ 1) < 0) break;
        if (letter == 0xE) {
            tag = text;
            text = (const char16*)((u8*)text + text[3] + 0x8);
        } else {
            if (letter != 0xF) goto L2B;
            tag = text;
            text = &text[3];
        }
        if (tag) {
            if (tag[1] != 0 || tag[2] != 2 || tag[4] <= 0x64) continue;
            return true;
        }
    L2B:;
        text = &text[1];
    }
    return false;
}
