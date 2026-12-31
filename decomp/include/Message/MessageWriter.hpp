#pragma once

#include "Event/MessageFlowPlayer.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameTagProcessor;
class MessageFile;
class MessageTag;
namespace sead { class Heap; }

// Turns a message into text letter by letter and follows the commands in it.
// 0x78 bytes, as far as is known
class MessageWriter
{
public:
    MessageWriter(u16 bufferSize, sead::Heap* heap, bool isChoice); // 0017A520
    void update(); // 0017A190
    bool finishPage(); // 00178B5C
    bool startPage(); // 00429FCC
    bool start(); // 001788EC
    bool isWaitingForNext(); // 005246D8
    s32 getShownLetterNum(); // 00524708
    bool start(MessageInfo* message); // 001788DC
    void readNext(s32 keptSize); // 001787B4
    const char16* insertText(const char16* at, const char16* text, s32 size); // 00178AE8
    const char16* insertSystemText(const char16* at, const sead::SafeString& label); // 00178CD8
    void countDrawnLine(); // 00178D58
    void expandCommands(); // 00178DB0
    void readCommands(); // 00178F40
    const char16* eraseText(const char16* begin, const char16* end); // 00179104
    const char16* insertUnit(const char16* at, s32 unit, s32 numberIndex); // 00179190
    const char16* insertNumber(const char16* at, s32 digits, s32 number, s32 numberIndex); // 001794DC
    void startNextPage(); // 00179664
    const char16* insertName(const char16* begin, const char16* end, MessageTag* command); // 0017988C
    const char16* insertVariable(const char16* begin, const char16* end, s32 kind, MessageTag* command); // 00179BC4
    void startPause(u16 frames); // 0017A4F8

    GameTagProcessor* mTagProcessor; // 0
    u16 mBufferSize; // 4
    u16 mReadSize; // 6
    const char16* mText; // 8
    const char16* mBuffer; // C
    const char16* mMessage; // 10
    MessageFile* mMessageFile; // 14
    s32 mMessageSize; // 18
    s32 mMessageIndex; // 1C
    u16 mTextSize; // 20
    u16 mLetterNum; // 22
    u16 mLetterInterval; // 24
    u16 mLetterTimer; // 26
    bool mIsDone; // 28
    bool mIsLastPageShown; // 29
    bool mIsStarted; // 2A
    bool mIsPageDone; // 2B
    u8 unk2C; // 2C
    bool mHasVisibleLetter; // 2D
    u8 mIsChoice; // 2E
    s8 mChoiceNum; // 2F
    u16 mPageSize; // 30
    u16 mDrawnLineNum; // 32
    u16 mLineNum; // 34
    u16 mAutoPageTimer; // 36
    u16 mAutoPageFrames; // 38
    u16 mPauseTimer; // 3A
    u8 mPauseNum; // 3C
    u8 mDrawnPauseNum; // 3D
    bool mShakesWindow; // 3E
    u8 mShowsAtOnce; // 3F
    u8 unk40; // 40
    bool mPlaysSound; // 41
    u8 unk42[0x2];
    sead::PtrArrayImpl mChoices; // 44
    MessageWriter* mChoiceBuffer[4]; // 50
    s16 mNumbers[4]; // 60
    MessageInfo mString; // 68
};
