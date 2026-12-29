#include "Heap/Heap.hpp"
#include "Message/MessageWriter.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

MessageWriter::MessageWriter(u16 bufferSize, sead::Heap* heap, bool isChoice)
{
    mTagProcessor = NULL;
    mBufferSize = bufferSize;
    mReadSize = 0;
    mText = NULL;
    mBuffer = NULL;
    mMessage = NULL;
    mMessageFile = NULL;
    mMessageSize = 0;
    mMessageIndex = -1;
    mTextSize = 0;
    mLetterNum = 0;
    mLetterInterval = 4;
    mLetterTimer = 0;
    mIsDone = false;
    mIsLastPageShown = false;
    mIsStarted = false;
    mIsPageDone = false;
    unk2C = 0;
    s32 v = isChoice;
    mHasVisibleLetter = false;
    mIsChoice = v;
    mChoiceNum = 0;
    mPageSize = 0;
    mDrawnLineNum = 0;
    mLineNum = 3;
    mAutoPageTimer = 0;
    mAutoPageFrames = 0;
    mPauseTimer = 0;
    mPauseNum = 0;
    mDrawnPauseNum = 0;
    mShakesWindow = false;
    mShowsAtOnce = 0;
    unk40 = 0;
    mPlaysSound = false;
    mChoices.mPtrNum = 0;
    mChoices.mPtrNumMax = 0;
    mChoices.mPtrs = NULL;
    mChoices.setBuffer(4, (void*)mChoiceBuffer);
    mString.mText = NULL;
    mString.mFile = NULL;
    mString.mSize = 0;
    mString.mIndex = -1;
    u16 bufferSize2 = mBufferSize;
    if (bufferSize2 != 0) {
        void* p = operator new[](bufferSize2, heap, 4);
        mBuffer = (const char16*)p;
        mText = (const char16*)p;
    }
    if (v == 0) {
        do {
            MessageWriter* p2 = new MessageWriter(128, heap, true);
            s32 ptrNum = mChoices.mPtrNum;
            if (ptrNum < mChoices.mPtrNumMax) {
                mChoices.mPtrs[ptrNum] = p2;
                mChoices.mPtrNum++;
            }
            v++;
        } while (v < 4);
    }
    mNumbers[0] = 0;
    mNumbers[1] = 0;
    mNumbers[2] = 0;
    mNumbers[3] = 0;
}
