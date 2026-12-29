#include "Message/MessageWriterInsert.hpp"

#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/MessageTag.hpp"
#include "Message/MessageWriter.hpp"
#include "Message/MessageWriterPage.hpp"
#include "Net/ShadowLinkEntry.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Net/ShadowLinkMgrOpponent.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Language.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s32 data_0070D7A0;
extern s32 data_0070D7A4;
extern s32 data_0070D7A8;

// Takes a command out of the text.
const char16* MessageWriter::eraseText(const char16* begin, const char16* end)
{
    const char16* next = end;
    if (mIsChoice != 1 && begin != next) {
        s32 size = (s32)((u8*)next + -(s32)begin);
        s32 offset = (s32)((u8*)begin + -(s32)mBuffer);
        u16 textSize = mTextSize;
        s32 v3 = textSize;
        s32 v4 = offset;
        if (v3 != v4) {
            v3 = textSize;
            v4 = size;
        }
        s32 restSize = textSize - offset - size;
        if (v3 != v4) {
            if (restSize != 0) {
                memmove((void*)begin, (void*)next, restSize);
                __aeabi_memclr((u8*)begin + restSize, size);
                mTextSize -= size;
                return begin;
            }
        } else {
            mTextSize = 0;
            next = begin;
        }
    }
    return next;
}

// The unit behind a number: 1 rupees, 2 seconds, 3 minutes, in singular or plural.
const char16* MessageWriter::insertUnit(const char16* at, s32 unit, s32 numberIndex)
{
    MessageInfo message;
    if (unit == 0) return at;
    message.mSize = 0;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    MessageMgr* sMessageMgr2 = sMessageMgr;
    SceneMgr* sSceneMgr2 = sSceneMgr;
    if (unit == 1) {
        s16 numbers = mNumbers[numberIndex];
        s32 v = (s16)((numbers ^ numbers >> 0x1F) - (numbers >> 0x1F));
        if (v != 1) {
            if (v <= 1) {
                switch (sSceneMgr2->mSettings.mLanguage) {
                case cLanguage_Japanese: case cLanguage_French:
                    goto L29;
                case cLanguage_English: case 2: default:
                    break;
                }
            }
            if ((sMessageMgr2->getMessage(&message, "System", "sys_unit_rupee_plural") ^ 1) != 0) return at;
            return insertText(at, message.mText, message.mSize);
        }
    L29:;
        if ((sMessageMgr2->getMessage(&message, "System", "sys_unit_rupee_singular") ^ 1) == 0) return insertText(at, message.mText, message.mSize);
    } else if (unit == 2) {
        s16 numbers2 = mNumbers[numberIndex];
        s32 v2 = (s16)((numbers2 ^ numbers2 >> 0x1F) - (numbers2 >> 0x1F));
        if (v2 != 1) {
            if (v2 <= 1) {
                switch (sSceneMgr2->mSettings.mLanguage) {
                case cLanguage_Japanese: case cLanguage_French:
                    goto L56;
                case cLanguage_English: case 2: default:
                    break;
                }
            }
            if ((sMessageMgr2->getMessage(&message, "System", "sys_unit_second_plural") ^ 1) != 0) return at;
            return insertText(at, message.mText, message.mSize);
        }
    L56:;
        if ((sMessageMgr2->getMessage(&message, "System", "sys_unit_second_singular") ^ 1) == 0) return insertText(at, message.mText, message.mSize);
    } else {
        if (unit != 3) return insertText(at, message.mText, message.mSize);
        s16 numbers3 = mNumbers[numberIndex];
        s32 v3 = (s16)((numbers3 ^ numbers3 >> 0x1F) - (numbers3 >> 0x1F));
        if (v3 != 1) {
            if (v3 <= 1) {
                switch (sSceneMgr2->mSettings.mLanguage) {
                case cLanguage_Japanese: case cLanguage_French:
                    goto L83;
                case cLanguage_English: case 2: default:
                    break;
                }
            }
            if ((sMessageMgr2->getMessage(&message, "System", "sys_unit_minute_plural") ^ 1) == 0) return insertText(at, message.mText, message.mSize);
            return at;
        }
    L83:;
        if ((sMessageMgr2->getMessage(&message, "System", "sys_unit_minute_singular") ^ 1) == 0) return insertText(at, message.mText, message.mSize);
    }
    return at;
}

const char16* MessageWriter::insertNumber(const char16* at, s32 digits, s32 number, s32 numberIndex)
{
    sead::WFixedSafeString<16> text;
    s32 value = number < 0 ? mNumbers[numberIndex] : number;
    switch (digits) {
    case 2:
        text.format(L"%02d", value);
        break;
    case 3:
        text.format(L"%03d", value);
        break;
    case 4:
        text.format(L"%04d", value);
        break;
    case 5:
        text.format(L"%05d", value);
        break;
    default:
        text.format(L"%d", value);
        break;
    }
    const char16* string = text.cstr();
    return insertText(at, string, text.calcLength() * sizeof(char16));
}

void MessageWriter::startNextPage()
{
    const char16* command;
    const char16* command3;
    char16 p4;
    const char16* command2;
    char16 p53;
    const char16* text = mText;
    s32 lineNum = mLineNum;
    const char16* pageEnd = text;
    do {
        char16 letter = *pageEnd;
        if (letter == 0) break;
        if (letter == 0xE) {
            command = pageEnd;
            pageEnd = (const char16*)((u8*)pageEnd + pageEnd[3] + 0x8);
        } else {
            if (letter != 0xF) goto L15;
            command = pageEnd;
            pageEnd = &pageEnd[3];
        }
        if (command) goto L1A;
    L15:;
        p4 = *pageEnd;
        pageEnd = &pageEnd[1];
        if (p4 == 0xA) lineNum = (u16)(lineNum - 1);
    L1A:;
    } while (lineNum != 0);
    s32 pageSize = (u16)(s32)((u8*)pageEnd + -(s32)text);
    s32 restSize = mTextSize - pageSize;
    memmove((void*)text, (u8*)text + pageSize, restSize);
    __aeabi_memclr((u8*)mText + restSize, pageSize);
    u16 readSize = mReadSize;
    s32 messageSize = mMessageSize;
    s32 showsAtOnce = 0;
    s32 textSize = (u16)(mTextSize - pageSize);
    mLetterNum = showsAtOnce;
    mTextSize = textSize;
    if (readSize < messageSize) {
        if ((u32)textSize > 0x160) {
            const char16* text2 = mText;
            s32 v9 = (u32)textSize >> 1;
            s32 restLineNum = 0;
            if (v9 != 0) {
                do {
                    char16 text22 = *text2;
                    text2 = &text2[1];
                    if (text22 == 0xA) restLineNum = (u16)(restLineNum + 1);
                    v9--;
                } while (v9 != 0);
            }
            if ((u32)restLineNum >= (u32)(mLineNum << 1)) goto L43;
        }
        readNext(textSize);
    }
L43:;
    s32 lineNum2 = mLineNum;
    const char16* text3 = mText;
    s32 v13 = lineNum2;
    const char16* nextPageEnd = text3;
    do {
        char16 p52 = *nextPageEnd;
        if (p52 == 0) break;
        if (p52 == 0xE) {
            command2 = nextPageEnd;
            nextPageEnd = (const char16*)((u8*)nextPageEnd + nextPageEnd[3] + 0x8);
        } else {
            if (p52 != 0xF) goto L57;
            command2 = nextPageEnd;
            nextPageEnd = &nextPageEnd[3];
        }
        if (command2) goto L5C;
    L57:;
        p53 = *nextPageEnd;
        nextPageEnd = &nextPageEnd[1];
        if (p53 == 0xA) lineNum2 = (u16)(lineNum2 - 1);
    L5C:;
    } while (lineNum2 != 0);
    s32 line = 0;
    s32 nextPageSize = (u16)(s32)((u8*)nextPageEnd + -(s32)text3);
    const char16* p7 = text3;
    mPageSize = nextPageSize;
    for (;;) {
        char16 text32 = *text3;
        if (text32 == 0) break;
        if (text32 == 0xA) {
            line = (u16)(line + 1);
            if ((u32)line >= (u32)v13) break;
        }
        s32 v16 = -((text3 >= p7) ^ 1);
        if (-v16 - (((u32)nextPageSize >= (u32)(s32)((u8*)text3 + -(s32)p7)) ^ 1) < 0) break;
        if (text32 == 0xE) {
            command3 = text3;
            text3 = (const char16*)((u8*)text3 + text3[3] + 0x8);
        } else {
            if (text32 != 0xF) goto L88;
            command3 = text3;
            text3 = &text3[3];
        }
        if (command3) {
            if (command3[1] != 1 || command3[2] != 0xE) continue;
            showsAtOnce = 1;
            break;
        }
    L88:;
        text3 = &text3[1];
    }
    mShowsAtOnce = showsAtOnce;
}

// The name of a person, a place or an item, colored if the command says so.
const char16* MessageWriter::insertName(const char16* begin, const char16* end, MessageTag* command)
{
    const char16* next;
    MessageFile* itemFile;
    s32 size;
    const char* text;
    const char* p4;
    MessageFile* npcFile;
    const char* p2;
    MessageFile* locationFile;
    const char16* p = end;
    s32 isUpper = command->mArgs[2];
    u16 kind = command->mKind;
    s32 isColored = command->mArgs[1] == 1 ? 1 : 0;
    u8 index = command->mArgs[0];
    MessageMgr* sMessageMgr2 = sMessageMgr;
    if (isUpper != 1) isUpper = 0;
    if (kind != 0) {
        if (kind == 1) {
            if (isUpper == 0) {
                locationFile = sMessageMgr2->getMessageFile("LocationName");
            } else {
                locationFile = sMessageMgr2->getMessageFile("LocationNameUpper");
            }
            p = eraseText(begin, p);
            if (!locationFile) return p;
            size = locationFile->getTextSize(index);
            text = locationFile->getText(index);
            p4 = text;
            if (!p4) return p;
            if (isColored == 0) goto L81;
        } else {
            if (kind != 2) return p;
            if (isUpper == 0) {
                itemFile = sMessageMgr2->getMessageFile("ItemName");
            } else {
                itemFile = sMessageMgr2->getMessageFile("ItemNameUpper");
            }
            p = eraseText(begin, p);
            if (!itemFile) return p;
            size = itemFile->getTextSize(index);
            text = itemFile->getText(index);
            p4 = text;
            if (!p4) return p;
            if (isColored == 0) goto L81;
        }
        next = insertSystemText(insertText(insertSystemText(p, "sys_coloring_start"), (const char16*)p4, size), "sys_coloring_end");
        goto L46;
    }
    npcFile = sMessageMgr2->getMessageFile("NPCName");
    p = eraseText(begin, p);
    if (!npcFile) return p;
    size = npcFile->getTextSize(index);
    text = npcFile->getText(index);
    p2 = text;
    if (!p2) return p;
    if (isColored != 0) {
        next = insertSystemText(insertText(insertSystemText(p, "sys_coloring_start"), (const char16*)p2, size), "sys_coloring_end");
        goto L46;
    }
L81:;
    next = insertText(p, (const char16*)text, size);
L46:;
    p = next;
    return p;
}

// The kinds: 0 the player's name, 1 the name on the 3DS, 2 and 3 the same of the Shadow Link's owner, 4 a string, 5 a number, 9 and 10 medals, 11 the reward of the battle.
const char16* MessageWriter::insertVariable(const char16* begin, const char16* end, s32 kind, MessageTag* command)
{
    s32 b50[11];
    s32 v11;
    nn::cfg::UserName* userName;
    const char* text;
    s32 size;
    const char16* p7;
    MessageWriter* messageWriter;
    s32 v13;
    const char* p4;
    ShadowLinkMgr* sShadowLinkMgr2;
    const char16* opponentPlayerName;
    const char16* p8;
    s32 v15;
    const char* p9;
    ShadowLinkMgr* sShadowLinkMgr3;
    const char16* opponentUserName;
    const char16* p10;
    const char16* numberBegin;
    const char16* numberEnd;
    u8 digits;
    u8 numberStyle;
    u8 unit;
    s32 number;
    ShadowLinkMgr* sShadowLinkMgr4;
    s32 medalNum_;
    ShadowLinkMgr* sShadowLinkMgr5;
    s32 opponentMedalNum;
    ShadowLinkMgr* sShadowLinkMgr6;
    s32 reward;
    void* p2;
    s32 v4;
    s32 v5;
    s32 v6;
    const char* p3;
    const char16* p = end;
    if ((data_0070D7A0 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070D7A0) != 0) {
        data_0070D7A8 = data_00712510;
        data_0070D7A4 = (s32)data_006F599C;
    }
    switch (kind) {
    case 0:
        field<s32>(b50, 0x4) = (s32)b50 + 0xC;
        field<s32>(b50, 0x8) = 0xB;
        field<u16>(b50, 0x20) = 0;
        field<s32>(b50, 0x0) = (s32)data_006F6C58;
        field<u16>(b50, 0xC) = 0;
        p2 = (void*)field<s32>(b50, 0x4);
        ((void (*)(s32))data_006F59A4)((s32)b50 + 0x28);
        v4 = sead::WSafeString::calcLength(L"Link");
        v5 = field<s32>(b50, 0x8);
        v6 = data_006F59A4;
        if (v5 <= v4) v4 = v5 - 1;
        ((void (*)(s32))v6)((s32)b50 + 0x28);
        memcpy(p2, (void*)0x179F40, v4 << 1);
        field<u16>(p2, v4 * 2) = 0;
        sSaveMgr->getPlayerName((sead::WBufferedSafeString*)b50);
        p3 = ((sead::SafeString*)b50)->cstr();
        v11 = ((sead::WSafeString*)b50)->calcLength();
        p = insertText(p, (const char16*)p3, v11 << 1);
        return p;
    case 1:
        userName = &sSceneMgr->mSettings.mUserName;
        if (userName->mIsNgUserName) {
            const char16* p5 = p;
            const char* p6 = ((sead::SafeString*)&data_0070D7A4)->cstr();
            s32 v14 = ((sead::WSafeString*)&data_0070D7A4)->calcLength();
            text = p6;
            size = v14 << 1;
            p7 = p5;
            messageWriter = this;
            goto L11A;
        }
        field<s32>(b50, 0x0) = (s32)data_006F599C;
        field<s32>(b50, 0x4) = (s32)userName;
        p4 = ((sead::SafeString*)b50)->cstr();
        v13 = ((sead::WSafeString*)b50)->calcLength();
        break;
    case 2:
        sShadowLinkMgr2 = sShadowLinkMgr;
        if (!sShadowLinkMgr2) return p;
        opponentPlayerName = sShadowLinkMgr2->getOpponentPlayerName();
        field<s32>(b50, 0x4) = (s32)opponentPlayerName;
        field<s32>(b50, 0x0) = (s32)data_006F599C;
        if (*opponentPlayerName == 0) field<s32>(b50, 0x4) = 0x179F5C;
        p8 = p;
        p9 = ((sead::SafeString*)b50)->cstr();
        v15 = ((sead::WSafeString*)b50)->calcLength();
        p = insertText(p8, (const char16*)p9, v15 << 1);
        return p;
    case 3:
        sShadowLinkMgr3 = sShadowLinkMgr;
        if (!sShadowLinkMgr3) return p;
        opponentUserName = sShadowLinkMgr3->getOpponentUserName();
        field<s32>(b50, 0x4) = (s32)opponentUserName;
        field<s32>(b50, 0x0) = (s32)data_006F599C;
        if (*opponentUserName == 0) field<s32>(b50, 0x4) = 0x17A17C;
        p4 = ((sead::SafeString*)b50)->cstr();
        v13 = ((sead::WSafeString*)b50)->calcLength();
        break;
    case 4:
        size = mString.mSize;
        if (size <= 0) return p;
        text = (const char*)mString.mText;
        p7 = p;
        messageWriter = this;
        goto L11A;
    case 5:
        digits = command->mArgs[0];
        numberStyle = command->mArgs[1];
        unit = command->mArgs[4];
        number = (s16)(command->mArgs[2] + (command->mArgs[3] << 8));
        numberBegin = eraseText(begin, p);
        field<s32>(b50, 0x0) = numberStyle;
        numberEnd = insertNumber(numberBegin, digits, number, field<s32>(b50, 0x0));
        p = numberEnd;
        if (number >= 0) return p;
        p10 = insertUnit(numberEnd, unit, numberStyle);
        goto L14B;
    case 9:
        sShadowLinkMgr4 = sShadowLinkMgr;
        if (!sShadowLinkMgr4) return p;
        medalNum_ = (s16)sShadowLinkMgr4->getMedalNum();
        field<s32>(b50, 0x0) = 0;
        p10 = insertNumber(p, 0, medalNum_, field<s32>(b50, 0x0));
        goto L14B;
    case 10:
        sShadowLinkMgr5 = sShadowLinkMgr;
        if (!sShadowLinkMgr5) return p;
        opponentMedalNum = (s16)sShadowLinkMgr5->getOpponentMedalNum();
        field<s32>(b50, 0x0) = 0;
        p10 = insertNumber(p, 0, opponentMedalNum, field<s32>(b50, 0x0));
        goto L14B;
    case 11:
        sShadowLinkMgr6 = sShadowLinkMgr;
        if (!sShadowLinkMgr6) return p;
        reward = (s16)sShadowLinkMgr6->getBattleReward();
        field<s32>(b50, 0x0) = 0;
        p10 = insertNumber(p, 0, reward, field<s32>(b50, 0x0));
        goto L14B;
    case 6: case 7: case 8: default:
        return p;
    }
    size = v13 << 1;
    text = p4;
    p7 = p;
    messageWriter = this;
L11A:;
    p10 = messageWriter->insertText(p7, (const char16*)text, size);
L14B:;
    p = p10;
    return p;
}

// Shows the next letter when its time has come, with its sound, and counts pauses and pages that go on by themselves.
void MessageWriter::update()
{
    const char16* p3;
    s32 i;
    bool hasVisibleLetter;
    const char16* text = mText;
    if (!text) return;
    if (!mIsDone) {
        s32 letterNum = mLetterNum;
        if (letterNum == 0) mIsPageDone = false;
        u16 pauseTimer = mPauseTimer;
        if (pauseTimer == 0) {
            s32 v = letterNum << 1;
            if (mIsPageDone || mIsLastPageShown) {
                if (mAutoPageFrames == 0) {
                    if (!mIsLastPageShown) return;
                } else {
                    s32 v9 = mAutoPageTimer - 1 << 16;
                    mAutoPageTimer = (u32)v9 >> 16;
                    if ((s32)((u32)v9 >> 16) != 0) return;
                    if (!mIsLastPageShown) {
                        if (!mIsStarted) return;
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
                            if (isDone) return;
                        } else {
                            if (isDone) {
                                mLetterNum = letterNum;
                                return;
                            }
                            mLetterNum = mPageSize >> 1;
                        }
                        hasBigText(mText, mLetterNum << 1, mLineNum);
                        return;
                    }
                }
                mIsDone = true;
                return;
            }
            if (mPageSize <= (u32)(v + 2)) {
                u16 textSize = mTextSize;
                s32 v2 = 1;
                while (textSize > (u32)(letterNum << 1)) {
                    const char16* p = &text[letterNum];
                    letterNum++;
                    if (*p == 0xA) v2 = 0;
                }
                if (v2 == 0) {
                    bool playsSound = mPlaysSound;
                    mIsPageDone = true;
                    if (playsSound) sSoundMgr->playTalkSE("SE_S_TALK_CHAR_END");
                }
            }
            if (mLetterInterval <= mLetterTimer) {
                u16 textSize2 = mTextSize;
                mLetterTimer = 0;
                if (textSize2 <= (u32)v) {
                    if (mReadSize < mMessageSize) {
                        mIsPageDone = true;
                    } else if (mShowsAtOnce != 0) {
                        mIsLastPageShown = true;
                    } else {
                        mIsDone = true;
                    }
                    if (mPlaysSound && mShowsAtOnce == 0) sSoundMgr->playTalkSE("SE_S_TALK_CHAR_END");
                } else {
                    u16 letterNum2 = mLetterNum;
                    const char16* text2 = mText;
                    const char16* p2 = &text2[letterNum2];
                    char16 p22 = *p2;
                    if (p22 == 0xE) {
                        p3 = p2;
                        p2 = (const char16*)((u8*)p2 + p2[3] + 0x8);
                    } else {
                        if (p22 != 0xF) goto LA7;
                        p3 = p2;
                        p2 = &p2[3];
                    }
                    if (p3) {
                        for (i = 0; &text2[letterNum2 + i] != p2; i++) {
                        }
                        mLetterNum = letterNum2 + i;
                        goto L99;
                    }
                LA7:;
                    hasVisibleLetter = mHasVisibleLetter;
                    mLetterNum = letterNum2 + 1;
                    if (!hasVisibleLetter) {
                        char16 p23 = *p2;
                        if (p23 != 32 && p23 != 0x3000 && p23 != 0xA && p23 != 9) mHasVisibleLetter = true;
                    }
                L99:;
                    if (mPlaysSound && mHasVisibleLetter) sSoundMgr->playTalkSE("SE_S_TALK_CHAR");
                }
            }
            mLetterTimer++;
            return;
        }
        s32 v13 = (pauseTimer - 1) * 0x10000;
        mPauseTimer = (u32)v13 >> 16;
        if ((s32)((u32)v13 >> 16) == 0) mPauseNum++;
    } else {
        u16 autoPageTimer = mAutoPageTimer;
        if (autoPageTimer != 0) mAutoPageTimer = autoPageTimer - 1;
    }
}
