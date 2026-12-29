#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Message/MessageWriter.hpp"
#include "Message/MessageWriterPage.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Shows the rest of the page at once; true if the page has letters above the normal size.
bool MessageWriter::finishPage()
{
    const char16* p3;
    char16 p4;
    bool isStarted = mIsStarted;
    if (isStarted) {
        if (mAutoPageFrames == 0) {
            const char16* text = mText;
            s32 lineNum = mLineNum;
            const char16* p = text;
            do {
                char16 p2 = *p;
                if (p2 == 0) break;
                if (p2 == 0xE) {
                    p3 = p;
                    p = (const char16*)((u8*)p + p[3] + 0x8);
                } else {
                    if (p2 != 0xF) goto L1C;
                    p3 = p;
                    p = &p[3];
                }
                if (p3) goto L21;
            L1C:;
                p4 = *p;
                p = &p[1];
                if (p4 == 0xA) lineNum = (u16)(lineNum - 1);
            L21:;
            } while (lineNum != 0);
            s32 v = (u16)(s32)((u8*)p + -(s32)text);
            mLetterNum = (u32)v >> 1;
            SoundMgr* sSoundMgr2 = sSoundMgr;
            if (mTextSize <= (u32)v && mMessageSize <= mReadSize) {
                bool playsSound2 = mPlaysSound;
                mIsDone = true;
                if (playsSound2) sSoundMgr2->playTalkSE("SE_S_TALK_CHAR_END");
                isStarted = false;
                return isStarted;
            }
            bool playsSound = mPlaysSound;
            mIsPageDone = true;
            if (playsSound) sSoundMgr2->playTalkSE("SE_S_TALK_CHAR_END");
            if (mPauseTimer != 0) {
                u8 pauseNum = mPauseNum;
                mPauseTimer = 0;
                mPauseNum = pauseNum + 1;
            }
        }
        return hasBigText(mText, mLetterNum << 1, mLineNum);
    }
    return isStarted;
}

const char16* MessageWriter::insertSystemText(const char16* at, const sead::SafeString& label)
{
    MessageInfo messageInfo;
    const char16* p;
    messageInfo.mSize = 0;
    messageInfo.mIndex = -1;
    messageInfo.mText = NULL;
    messageInfo.mFile = NULL;
    if (!sMessageMgr->getMessage(&messageInfo, "System", label)) {
        p = at;
    } else {
        p = insertText(at, messageInfo.mText, messageInfo.mSize);
    }
    return p;
}
