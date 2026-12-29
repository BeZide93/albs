#include "Message/MessageWriter.hpp"
#include "Types.hpp"

bool MessageWriter::isWaitingForNext()
{
    return mAutoPageFrames == 0 && mIsPageDone && mLetterNum != 0 ? 1 : 0;
}

// The letters shown so far, without line breaks at the end.
s32 MessageWriter::getShownLetterNum()
{
    s32 letterNum = mLetterNum;
    if (mShowsAtOnce == 0) {
        s32 lastIndex = (s16)(letterNum - 1);
        if (lastIndex >= 0) {
            const char16* text = mText;
            if (text[lastIndex] == 0xA) {
                s32 prevIndex = lastIndex - 1;
                if (prevIndex > -1) {
                    while (text[prevIndex] == 0xA) {
                        lastIndex = (s16)prevIndex;
                        prevIndex--;
                        if (prevIndex <= -1) break;
                    }
                }
                letterNum = (u16)lastIndex;
            }
        }
    }
    return letterNum;
}
