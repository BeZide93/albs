#include "Library/ProfanityFilter.hpp"

#include "Library/Applet.hpp"
#include "Library/ConfigRegion.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/Net/RegexCharSet.hpp"
#include "Library/Net/RegexNfaTransition.hpp"
#include "Library/Net/RegexNfaTransitionList.hpp"
#include "Library/OpenFileDirectly.hpp"
#include "Library/ProfanityPatternList.hpp"
#include "Library/RegexLexerError.hpp"
#include "Library/RegexNfaStateCopier.hpp"
#include "Library/RegexNfaTransition.hpp"
#include "Library/RegexParseResult.hpp"
#include "Library/RegexSimpleMatch.hpp"
#include "Library/RegexTokenType.hpp"
#include "Library/RegexTransitionKind.hpp"
#include "Library/RomArchiveMount.hpp"
#include "Library/RomFsArchive.hpp"
#include "Library/ServerFile.hpp"
#include "Library/SoundArchiveFileStream.hpp"
#include "Library/ThreadSync.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Save/FileOutputStream.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

void func_001164F8(s32, s32, s32, s32);
extern u16 sSmallKana[12][2];
extern u16 sHalfWidthKana[58][2];
extern u16 sHalfWidthVoicedKana[21][2];
extern u16 sHalfWidthSemiVoicedKana[5][2];
extern u16 sRegexClassRanges[2574][2];
extern s32 sRegexClassRangeSpans[132][2];
extern s32 sRegexClassNames[132][2];
extern s32 sRegexParseFunctions[19][2];
extern s32 sRegexRepeatFunctions[19][2];
extern s32 sRegexCharFunctions[95][2];
extern s32 sRegexEscapeFunctions[95][2];

void func_001163A0(nn::fnd::DateTimeParameters* a0, nn::fnd::DateTimeParameters* a1, s32 a2)
{
    s32 r12;
    s32 r3;
    s32 v = a2;
    if ((u32)v > 3) {
        r12 = (s32)a0 & 3;
        s32 v2 = r12;
        if (v2 == 0) {
            r3 = (s32)a1 & 3;
            if (r3 != 0) goto LF;
        } else {
            u8 v3 = field<u8>(a1, 0x0);
            a1 = (nn::fnd::DateTimeParameters*)((u8*)a1 + 0x1);
            s32 v4 = r12;
            s32 v5 = a2 + r12;
            if ((u32)v4 <= 2) {
                r12 = field<u8>(a1, 0x0);
                a1 = (nn::fnd::DateTimeParameters*)((u8*)a1 + 0x1);
            }
            field<u8>(a0, 0x0) = v3;
            a0 = (nn::fnd::DateTimeParameters*)((u8*)a0 + 0x1);
            if ((u32)v4 < 2) {
                v3 = field<u8>(a1, 0x0);
                a1 = (nn::fnd::DateTimeParameters*)((u8*)a1 + 0x1);
            } else if ((u32)v4 > 2) {
                goto LB;
            }
            field<u8>(a0, 0x0) = r12;
            a0 = (nn::fnd::DateTimeParameters*)((u8*)a0 + 0x1);
        LB:;
            a2 = v5 - 4;
            if ((u32)v4 < 2) {
                field<u8>(a0, 0x0) = v3;
                a0 = (nn::fnd::DateTimeParameters*)((u8*)a0 + 0x1);
                r3 = (s32)a1 & 3;
                if (r3 != 0) goto LF;
            } else {
                r3 = (s32)a1 & 3;
                if (r3 != 0) goto LF;
            }
        }
        memcpy(a0, a1, a2);
        return;
    LF:;
        s32 v7 = a2 - 8;
        s32 v8 = v7 + 8;
        s32 v9 = 8;
        while ((u32)v8 >= (u32)v9) {
            r3 = a1->mYear;
            v7 -= 8;
            v8 = v7 + 8;
            v9 = 8;
            r12 = field<s32>(a1, 0x4);
            a1 = (nn::fnd::DateTimeParameters*)&a1->mMinute;
            a0->mYear = r3;
            field<s32>(a0, 0x4) = r12;
            a0 = (nn::fnd::DateTimeParameters*)&a0->mMinute;
        }
        a2 = v7 + 4;
        if (a2 >= 0) {
            r3 = a1->mYear;
            a1 = (nn::fnd::DateTimeParameters*)&a1->mMonth;
            a0->mYear = r3;
            a0 = (nn::fnd::DateTimeParameters*)&a0->mMonth;
        }
    }
    s32 v11 = a2 << 0x1F;
    s32 v10 = (u32)a2 >> 1 & 1;
    s32 v12 = v11;
    if (v10 != 0) {
        r3 = field<u8>(a1, 0x0);
        r12 = field<u8>(a1, 0x1);
        a1 = (nn::fnd::DateTimeParameters*)((u8*)a1 + 0x2);
    }
    if (v12 < 0) v11 = field<u8>(a1, 0x0);
    if (v10 != 0) {
        field<u8>(a0, 0x0) = r3;
        field<u8>(a0, 0x1) = r12;
        a0 = (nn::fnd::DateTimeParameters*)((u8*)a0 + 0x2);
    }
    if (v12 < 0) field<u8>(a0, 0x0) = v11;
}

// memmove for words: where the two areas overlap, it copies from the end.
void func_00116428(void* to, const void* from, u32 size)
{
    struct Block {
        u32 mWords[4];
    };

    if (to < from || size <= (u32)((u8*)to - (const u8*)from)) {
        memcpy(to, from, size);
        return;
    }
    u8* toEnd = (u8*)to + size;
    const u8* fromEnd = (const u8*)from + size;
    for (; ((u32)toEnd & 3) != 0; --size) *--toEnd = *--fromEnd;
    for (; size >= sizeof(Block); size -= sizeof(Block)) {
        toEnd -= sizeof(Block);
        fromEnd -= sizeof(Block);
        *(Block*)toEnd = *(const Block*)fromEnd;
    }
    for (; size > 0; --size) *--toEnd = *--fromEnd;
}

s32 func_001164A8(s32 a0, s32 a1, s32 a2)
{
    s32 v = (u8)a1 | (u8)a1 << 8;
    func_001164F8(a0, a2, v | v << 16, (u8)a1);
    return a0;
}

void func_001164C4(s32 a0, s32 a1, s32 a2)
{
    s32 v = (u8)a2 | (u8)a2 << 8;
    func_001164F8(a0, a1, v | v << 16, (u8)a2);
}

void nn::ngc::RegexPool::initialize(void* work)
{
    mUsed = (u8*)work;
    mBlocks = (u8*)((u8*)work + 0xC00);
    mNext = 0;
    __aeabi_memclr(work, 0xC00);
}

s32 mountContentArchive(const char* name, s32 mediaType, s32 programIdLow, s32 programIdHigh, s32 index, s32 maxFile, s32 maxDirectory, void* workMemory, s32 workMemorySize, bool useCache)
{
    S_003C8BF0_ archive;
    ContentArchiveInfo info;
    info.mIndex = index;
    info.mMediaType = mediaType;
    info.mProgramIdLow = programIdLow;
    info.mProgramIdHigh = programIdHigh;
    s32 v = createContentArchive(&archive, &info, maxFile, maxDirectory, (s32)workMemory, workMemorySize, useCache);
    if ((s32)((u32)v >> 0x1F) == 0) {
        s32 v3 = 16;
        s32 v4 = (u32)programIdHigh >> 0xE;
        if (v3 == v4) {
            v3 = (u16)programIdHigh;
            v4 = 0x8C;
        }
        s32 registerResult = nn::fs::registerArchive(name, (void*)archive.unk0, v3 != v4 ? 0 : 1, false);
        v = (u32)registerResult >> 0x1F;
        if (v != 0) {
            s32 archiveObject = archive.unk0;
            vcall<void>(archiveObject, 0x30);
            v = registerResult;
        }
    }
    return v;
}

// 32 bytes for every open file and 24 for every open directory
s32 calculateArchiveWorkSize(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 maxFile, s32 maxDirectory)
{
    return (maxFile << 5) + maxDirectory * 0x18;
}

s32 createContentArchive(S_003C8BF0_* out, ContentArchiveInfo* info, s32 maxFile, s32 maxDirectory, s32 workMemory, s32 workMemorySize, bool useCache)
{
    s32 b88[8];
    s32 b68[2];
    s32 b60[6];
    s32 b48[5];
    s32 v;
    s32 v6;
    s32 v12;
    nn::fs::RomFsArchive* romFsArchive = NULL;
    nn::fs::RomFsArchive* romFsArchive2 = nn::fs::RomFsArchive::allocate();
    if (romFsArchive2) {
        __aeabi_memclr(romFsArchive2, 0x130);
        new (romFsArchive2) nn::fs::RomFsArchive();
        if (romFsArchive2) {
            field<s32>(b68, 0x0) = (s32)romFsArchive;
            b88[2] = maxFile;
            b88[1] = maxDirectory;
            s32 programIdLow = info->mProgramIdLow;
            s32 programIdHigh = info->mProgramIdHigh;
            field<s32>(b48, 0x8) = (u8)info->mMediaType | v & ~0xFF;
            field<s32>(b48, 0xC) = maxFile;
            field<s32>(b48, 0x0) = programIdLow;
            field<s32>(b48, 0x4) = programIdHigh;
            s32 index = info->mIndex;
            field<s32>(b60, 0x0) = (s32)romFsArchive;
            field<s32>(b60, 0x4) = index;
            field<s32>(b60, 0x8) = (s32)romFsArchive;
            field<s32>(b60, 0xC) = (s32)romFsArchive;
            field<s32>(b60, 0x10) = (s32)romFsArchive;
            b88[0] = sFsSession;
            s32 v7 = nn::fs::openFileDirectly((s32*)b88, (s32*)b68, (s32)romFsArchive, 0x2345678A, 2, (s32)b48, 16, 2, (s32)b60, 0x14, 1, (s32)romFsArchive);
            v6 = v7;
            if ((s32)((u32)v7 >> 0x1F) == 0) {
                s32 v9 = field<s32>(b68, 0x0);
                void* p = sFileStorageUnitHeap.allocate();
                if (!p) {
                    s32 v11 = svc<0x23, 0x1>(v12, field<s32>(b68, 0x0));
                    v6 = (s32)(s32)0xD8604659;
                } else {
                    field<s32>(p, 0x0) = (s32)data_006EFAFC;
                    field<s32>(p, 0x4) = v9;
                    s32 v13 = romFsArchive2->initialize((nn::fs::ServerFile*)p, b88[2], b88[1], workMemory, workMemorySize, useCache);
                    if ((s32)((u32)v13 >> 0x1F) == 0) {
                        v6 = 0;
                    } else {
                        vcall<void>(p, 0x30);
                        v6 = v13;
                    }
                }
            }
            if ((v6 & (s32)0x80000000) < 0) {
                romFsArchive2->destroy();
                goto L62;
            }
            romFsArchive = romFsArchive2;
            v6 = 0;
            goto L62;
        }
    }
    v6 = (s32)(s32)0xD8604659;
L62:;
    s32 v19 = v6;
    if ((s32)((u32)v6 >> 0x1F) == 0) {
        out->unk0 = (s32)romFsArchive;
        v19 = 0;
    }
    return v19;
}

// The console's region; a free function, no object is used.
s32 nn::ngc::ProfanityFilter::func_003D25A0()
{
    return nn::cfg::getRegion();
}

void nn::ngc::RegexDfaRunner::followAnchors(s32 anchorMask)
{
    nn::ngc::RegexDfaStateNode* state = mState;
    for (;;) {
        nn::ngc::RegexDfaState* regexDfaState = &state->mState;
        nn::ngc::RegexDfaTransitionNode* firstTransition = state->mState.mFirstTransition;
        if ((s32)firstTransition == (s32)regexDfaState) break;
        while (firstTransition->mTransition.mKind != cRegexTransitionKind_Anchor || (anchorMask & lsl(1, field<u8>(firstTransition, 0xE))) == 0) {
            firstTransition = firstTransition->mNext;
            if ((s32)firstTransition == (s32)regexDfaState) return;
        }
        state = firstTransition->mTransition.mTarget;
        mState = state;
    }
}

bool nn::ngc::RegexDfaRunner::matches(nn::ngc::RegexDfaStateNode** states, const char16* text)
{
    s32 lineChar;
    s32 charsToLineStart;
    s32 isSpaceNow;
    s32 wordAnchor;
    const char16* pos = text;
    s32 wasSpace = 1;
    mState = states[1];
    followAnchors(0x11);
    char16 character = *pos;
    if (character != 0) {
    LF:;
        for (;;) {
            lineChar = (u16)character;
            if (lineChar != 0x85) {
                if (lineChar > 0x85) {
                    if (lineChar - 0x2000 == 0x28 || lineChar - 0x2028 == 1) goto L22;
                } else {
                    if (lineChar == 0xA) goto L22;
                    if (lineChar == 0xD) {
                        if (pos[1] != 0xA) goto L22;
                        charsToLineStart = 2;
                        goto L23;
                    }
                }
                charsToLineStart = -1;
                goto L26;
            }
        L22:;
            charsToLineStart = 1;
        L23:;
            followAnchors(2);
        L26:;
            for (;;) {
                char16 nextChar = *pos;
                if (nextChar != 32) {
                    if (nextChar > 32) {
                        if (nextChar == 0x85 || nextChar - 0x2000 == 0x28 || nextChar - 0x2028 == 1 || nextChar - 0x2C28 == 0x3D8) goto L44;
                    } else if ((u32)(nextChar - 9) <= 4) {
                        goto L44;
                    }
                    isSpaceNow = 0;
                    goto L37;
                }
            L44:;
                isSpaceNow = 1;
            L37:;
                followAnchors((isSpaceNow ^ wasSpace) != 0 ? 4 : 8);
                nn::ngc::RegexDfaStateNode* state = mState;
                wasSpace = isSpaceNow;
                char16 inputChar = *pos;
                nn::ngc::RegexDfaTransitionNode* transition = state->mState.mFirstTransition;
                if ((s32)transition != (s32)&state->mState) {
                    for (;;) {
                        bool isAccepted = transition->mTransition.accepts(inputChar);
                        if (isAccepted) break;
                        transition = transition->mNext;
                        if ((s32)transition == (s32)&state->mState) return false;
                    }
                    mState = transition->mTransition.mTarget;
                    if (charsToLineStart != -1) {
                        charsToLineStart--;
                        if (charsToLineStart == 0) followAnchors(1);
                    }
                    character = pos[1];
                    pos = &pos[1];
                    if (character == 0) break;
                    if (charsToLineStart > 0) continue;
                    goto LF;
                }
                return false;
            }
            if (wasSpace != 0) goto L61;
        L5F_1:;
            wordAnchor = 4;
            goto L62;
        }
        if (wasSpace == 0) goto L5F_1;
    }
L61:;
    wordAnchor = 8;
L62:;
    followAnchors(wordAnchor | 0x62);
    return mState->mState.mIsAccepting;
}

RegexLexerError nn::ngc::RegexLexer::lexAnyChar(nn::ngc::RegexToken** token)
{
    nn::ngc::RegexToken* token2 = *token;
    s32 bracketDepth = mBracketDepth;
    if (bracketDepth <= 0) {
        token2->mType = cRegexTokenType_CharClass;
    } else {
        token2->mType = cRegexTokenType_Char;
    }
    nn::ngc::RegexToken* token3 = *token;
    if (bracketDepth > 0) {
        token3->mValue = 0x2E;
    } else {
        field<u8>(token3, 0xA) = 0;
    }
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexPlus(nn::ngc::RegexToken** token)
{
    nn::ngc::RegexToken* token2 = *token;
    if (mBracketDepth <= 0) {
        token2->mType = cRegexTokenType_OneOrMore;
    } else {
        token2->mType = cRegexTokenType_Char;
        (*token)->mValue = 0x2B;
    }
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexDollar(nn::ngc::RegexToken** token)
{
    nn::ngc::RegexToken* token2 = *token;
    if (mBracketDepth <= 0) {
        token2->mType = cRegexTokenType_Anchor;
        field<u8>(*token, 0xA) = 1;
    } else {
        token2->mType = cRegexTokenType_Char;
        (*token)->mValue = 0x24;
    }
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexMinus(nn::ngc::RegexToken** token)
{
    nn::ngc::RegexToken* token2 = *token;
    if (mBracketDepth > 0) {
        token2->mType = cRegexTokenType_Range;
    } else {
        token2->mType = cRegexTokenType_Char;
        (*token)->mValue = 0x2D;
    }
    mPosition++;
    return cRegexLexerError_None;
}

// Spaces are skipped, and what stands between \Q and \E is taken as it is.
RegexLexerError nn::ngc::RegexLexer::tokenize(nn::ngc::RegexPool* pool, const char16* pattern, s32 length)
{
    nn::ngc::RegexToken* token;
    s32* lexFunction;
    s32 thisOffset;
    s32 object;
    RegexLexerError error;
    s32 newPosition;
    s32 position;
    s32 patternLength;
    void* endToken;
    const char16* pattern6;
    char16 pattern7;
    void* quotedToken;
    s32 lastPosition;
    const char16* pattern2;
    const char16* pattern3;
    char16 pattern4;
    void* newToken;
    char16 character;
L0_0:;
    token = (nn::ngc::RegexToken*)length;
    mPool = pool;
    mPattern = pattern;
    s32 isQuoted = 0;
    mLength = length;
    mBracketDepth = 0;
    if (mPosition != length) goto LA_1;
    goto L88;
LA_1:;
L3C:;
    position = mPosition;
    lastPosition = mLength - 1;
    if (position == lastPosition) goto L4B;
L40:;
    pattern2 = mPattern;
    if (pattern2[position] == 0x5C && pattern2[position + 1] == 0x51) goto L48_1;
    goto L4B;
L48_1:;
    newPosition = position + 2;
    isQuoted = 1;
    goto L3A;
L4B:;
    if (position == lastPosition) goto L52;
L4D:;
    pattern3 = mPattern;
    if (pattern3[position] == 0x5C) goto L59;
    goto L52;
L59:;
    if (pattern3[position + 1] == 0x45) goto L7D;
    goto L5D;
L7D:;
    error = cRegexLexerError_UnmatchedQuoteEnd;
    goto L7E;
L52:;
    pattern4 = mPattern[position];
    if (pattern4 == 32 || pattern4 == 0x3000) goto L7F;
L5D:;
    newToken = mPool->alloc(1);
    if (!newToken) goto L97;
L63:;
    field<s32>(newToken, 0x0) = (s32)mLastToken;
    field<s32>(newToken, 0x4) = (s32)this;
    mLastToken = (nn::ngc::RegexToken*)newToken;
    field<s32>(field<s32>(newToken, 0x0), 0x4) = (s32)newToken;
    token = (nn::ngc::RegexToken*)newToken;
    character = mPattern[mPosition];
    if ((u32)(character - 32) > 0x5E) goto L81;
    goto L71;
L81:;
    error = lexChar(&token);
    goto L83;
L71:;
    lexFunction = &sRegexCharFunctions[character][0];
    thisOffset = lexFunction[-63];
    object = (s32)((u8*)this + (thisOffset >> 1));
    error = (RegexLexerError)((s32 (*)(s32, s32))((thisOffset & 1) == 0 ? lexFunction[-64] : field<s32>(field<s32>(object, 0x0), lexFunction[-64])))(object, (s32)&token);
L83:;
    if (error != cRegexLexerError_None) goto L7E;
    goto L85;
L7E:;
    return error;
L85:;
    position = mPosition;
    patternLength = mLength;
    if (position != patternLength) goto LE;
    goto L88;
LE:;
    if (isQuoted == 0) goto L3C;
L10:;
    if (position == patternLength - 1) goto L18;
L13:;
    pattern6 = mPattern;
    if (pattern6[position] == 0x5C) goto L1F;
    goto L18;
L1F:;
    if (pattern6[position + 1] == 0x45) goto L22_1;
    goto L25;
L22_1:;
    newPosition = position + 2;
    isQuoted = 0;
    goto L3A;
L18:;
    pattern7 = mPattern[position];
    if (pattern7 == 32 || pattern7 == 0x3000) goto L7F;
    goto L25;
L7F:;
    newPosition = position + 1;
L3A:;
    mPosition = newPosition;
    goto L85;
L25:;
    quotedToken = mPool->alloc(1);
    if (!quotedToken) goto L97;
L2B:;
    field<s32>(quotedToken, 0x0) = (s32)mLastToken;
    field<s32>(quotedToken, 0x4) = (s32)this;
    mLastToken = (nn::ngc::RegexToken*)quotedToken;
    field<s32>(field<s32>(quotedToken, 0x0), 0x4) = (s32)quotedToken;
    field<u8>(quotedToken, 0x8) = 0;
    field<u16>(quotedToken, 0xA) = mPattern[mPosition];
    mPosition++;
    goto L85;
L88:;
    endToken = mPool->alloc(1);
    if (!endToken) goto L97;
    goto L8E;
L97:;
    return cRegexLexerError_NoMemory;
L8E:;
    field<s32>(endToken, 0x0) = (s32)mLastToken;
    field<s32>(endToken, 0x4) = (s32)this;
    mLastToken = (nn::ngc::RegexToken*)endToken;
    field<s32>(field<s32>(endToken, 0x0), 0x4) = (s32)endToken;
    field<u8>(endToken, 0x8) = 0x12;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeOctal(nn::ngc::RegexToken** token)
{
    s32 length = mLength;
    s32 position = mPosition + 1;
    mPosition = position;
    if (position != length) {
        const char16* pattern = mPattern;
        char16 firstDigit = pattern[position];
        if ((u32)(firstDigit - 0x30) > 3) {
            if ((u32)(firstDigit - 0x34) > 3) return cRegexLexerError_BadOctal;
            s32 shortValue = (u16)(firstDigit - 0x30);
            mPosition = position + 1;
            if (position + 1 != length) {
                s32 secondDigit = pattern[position + 1] - 0x30;
                if ((u32)secondDigit <= 7) {
                    mPosition = position + 2;
                    shortValue = (u16)(0xFFFF & shortValue << 3 | secondDigit);
                }
            }
            (*token)->mType = cRegexTokenType_Char;
            (*token)->mValue = shortValue;
        } else {
            s32 longValue = (u16)(firstDigit - 0x30);
            mPosition = position + 1;
            if (position + 1 != length) {
                s32 digit2 = pattern[position + 1] - 0x30;
                if ((u32)digit2 <= 7) {
                    longValue = (u16)(0xFFFF & longValue << 3 | digit2);
                    mPosition = position + 2;
                    if (position + 2 != length) {
                        s32 digit3 = pattern[position + 2] - 0x30;
                        if ((u32)digit3 <= 7) {
                            longValue = (u16)(0xFFFF & longValue << 3 | digit3);
                            mPosition = position + 3;
                        }
                    }
                }
            }
            (*token)->mType = cRegexTokenType_Char;
            (*token)->mValue = longValue;
        }
        return cRegexLexerError_None;
    }
    return cRegexLexerError_BadOctal;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeTextStart(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Anchor;
    field<u8>(*token, 0xA) = 4;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeNotWordBoundary(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Anchor;
    field<u8>(*token, 0xA) = 3;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeNotDigit(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_NotCharClass;
    field<u8>(*token, 0xA) = 1;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeNotNamedClass(nn::ngc::RegexToken** token)
{
    s32 nameLength;
    s32 error;
    s32 length = mLength;
    s32 position = mPosition + 1;
    mPosition = position;
    if (position != length) {
        const char16* pattern = mPattern;
        if (pattern[position] == 0x7B) {
            mPosition = position + 1;
            if (position + 1 != length) {
                s32 charClass = nn::ngc::findRegexCharClass(&pattern[position + 1], length - (position + 1), &nameLength);
                if (charClass != 0x85) {
                    error = 0;
                    (*token)->mType = cRegexTokenType_NotCharClass;
                    field<u8>(*token, 0xA) = charClass;
                    mPosition += nameLength;
                    return (RegexLexerError)error;
                }
            }
        }
    }
    error = 9;
    return (RegexLexerError)error;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeNotSpace(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_NotCharClass;
    field<u8>(*token, 0xA) = 2;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeNotWord(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_NotCharClass;
    field<u8>(*token, 0xA) = 3;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeTextEndOrLastLine(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Anchor;
    field<u8>(*token, 0xA) = 6;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeBell(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Char;
    (*token)->mValue = 7;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeWordBoundary(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Anchor;
    field<u8>(*token, 0xA) = 2;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeControl(nn::ngc::RegexToken** token)
{
    s32 position = mPosition + 1;
    s32 length = mLength;
    mPosition = position;
    if (position == length || (u32)(mPattern[position] - 0x41) > 0x1E) return cRegexLexerError_BadControlChar;
    (*token)->mType = cRegexTokenType_Char;
    (*token)->mValue = mPattern[mPosition] - 64;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeDigit(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_CharClass;
    field<u8>(*token, 0xA) = 1;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeEscape(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Char;
    (*token)->mValue = 0x1B;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeFormFeed(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Char;
    (*token)->mValue = 0xC;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeNewLine(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Char;
    (*token)->mValue = 0xA;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeNamedClass(nn::ngc::RegexToken** token)
{
    s32 nameLength;
    s32 error;
    s32 length = mLength;
    s32 position = mPosition + 1;
    mPosition = position;
    if (position != length) {
        const char16* pattern = mPattern;
        if (pattern[position] == 0x7B) {
            mPosition = position + 1;
            if (position + 1 != length) {
                s32 charClass = nn::ngc::findRegexCharClass(&pattern[position + 1], length - (position + 1), &nameLength);
                if (charClass != 0x85) {
                    error = 0;
                    (*token)->mType = cRegexTokenType_CharClass;
                    field<u8>(*token, 0xA) = charClass;
                    mPosition += nameLength;
                    return (RegexLexerError)error;
                }
            }
        }
    }
    error = 9;
    return (RegexLexerError)error;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeCarriageReturn(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Char;
    (*token)->mValue = 0xD;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeSpace(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_CharClass;
    field<u8>(*token, 0xA) = 2;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeTab(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Char;
    (*token)->mValue = 9;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeUnicode(nn::ngc::RegexToken** token)
{
    s32 position = mPosition + 1;
    s32 length = mLength;
    mPosition = position;
    if (position == length) return cRegexLexerError_BadHex;
    return lexHexDigits(token, 4);
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeWord(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_CharClass;
    field<u8>(*token, 0xA) = 3;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeHex(nn::ngc::RegexToken** token)
{
    s32 position = mPosition + 1;
    s32 length = mLength;
    mPosition = position;
    if (position == length) return cRegexLexerError_BadHex;
    return lexHexDigits(token, 2);
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeTextEnd(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Anchor;
    field<u8>(*token, 0xA) = 5;
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexChar(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Char;
    (*token)->mValue = mPattern[mPosition];
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexAsterisk(nn::ngc::RegexToken** token)
{
    nn::ngc::RegexToken* token2 = *token;
    if (mBracketDepth <= 0) {
        token2->mType = cRegexTokenType_ZeroOrMore;
    } else {
        token2->mType = cRegexTokenType_Char;
        (*token)->mValue = 0x2A;
    }
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexQuestionMark(nn::ngc::RegexToken** token)
{
    nn::ngc::RegexToken* token2 = *token;
    if (mBracketDepth <= 0) {
        token2->mType = cRegexTokenType_ZeroOrOne;
    } else {
        token2->mType = cRegexTokenType_Char;
        (*token)->mValue = 0x3F;
    }
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexAmpersand(nn::ngc::RegexToken** token)
{
    s32 newPosition;
    nn::ngc::RegexToken* token2 = *token;
    if (mBracketDepth > 0) {
        s32 position = mPosition;
        if (position != mLength - 1 && mPattern[position + 1] == 0x26) {
            token2->mType = cRegexTokenType_And;
            newPosition = mPosition + 2;
            goto L17;
        }
    }
    token2->mType = cRegexTokenType_Char;
    (*token)->mValue = 0x26;
    newPosition = mPosition + 1;
L17:;
    mPosition = newPosition;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexBackslash(nn::ngc::RegexToken** token)
{
    s32 position = mPosition + 1;
    s32 length = mLength;
    mPosition = position;
    if (position == length) return cRegexLexerError_TrailingBackslash;
    char16 pattern = mPattern[position];
    if ((u32)(pattern - 32) > 0x5E) return lexEscapeChar(token);
    return (RegexLexerError)pcall<s32>(this, (void*)sRegexCharFunctions[pattern + 63], (s32)token);
}

RegexLexerError nn::ngc::RegexLexer::lexBrace(nn::ngc::RegexToken** token)
{
    s32 position;
    s32 max;
    if (mBracketDepth > 0) {
        (*token)->mType = cRegexTokenType_Char;
        (*token)->mValue = 0x7B;
        mPosition++;
        return cRegexLexerError_None;
    }
    s32 length = mLength;
    s32 start = mPosition + 1;
    mPosition = start;
    if (start != length) {
        const char16* pattern = mPattern;
        if ((u32)(pattern[start] - 0x30) < 0xA) {
            s32 min = 0;
            for (;;) {
                position = mPosition;
                if (position == length) break;
                char16 minDigit = pattern[position];
                if (minDigit < 0x30 || minDigit > 0x39) break;
                min = min * 0xA + minDigit - 0x30;
                if (min >= 0x10000) return cRegexLexerError_BadRepeat;
                mPosition = position + 1;
            }
            if (min != -1 && position != length) {
                char16 separator = pattern[position];
                if (separator != 0x7D) {
                    if (separator != 0x2C) return cRegexLexerError_BadRepeat;
                    s32 maxPosition = position + 1;
                    mPosition = maxPosition;
                    if (maxPosition == length) return cRegexLexerError_BadRepeat;
                    if ((u32)(pattern[maxPosition] - 0x30) < 0xA) {
                        max = 0;
                        for (;;) {
                            if (maxPosition == length) goto L55;
                            char16 maxDigit = pattern[maxPosition];
                            if (maxDigit < 0x30 || maxDigit > 0x39) goto L55;
                            max = max * 0xA + maxDigit - 0x30;
                            if (max >= 0x10000) break;
                            maxPosition++;
                            mPosition = maxPosition;
                        }
                    }
                    max = -1;
                L55:;
                    if (maxPosition == length) return cRegexLexerError_BadRepeat;
                    if (max == -1) {
                        if (pattern[maxPosition] != 0x7D) return cRegexLexerError_BadRepeat;
                        (*token)->mValue = min;
                        (*token)->mType = cRegexTokenType_RepeatAtLeast;
                        mPosition++;
                        return cRegexLexerError_None;
                    }
                    if (pattern[maxPosition] != 0x7D) return cRegexLexerError_BadRepeat;
                    s32 v5 = min;
                    s32 v6 = max;
                    if (v5 != v6) {
                        if (v5 >= v6) return cRegexLexerError_BadRepeat;
                        (*token)->mValue = min;
                        (*token)->mMax = max;
                        (*token)->mType = cRegexTokenType_RepeatBetween;
                        mPosition++;
                        return cRegexLexerError_None;
                    }
                }
                (*token)->mValue = min;
                (*token)->mType = cRegexTokenType_RepeatExactly;
                mPosition++;
                return cRegexLexerError_None;
            }
        }
    }
    return cRegexLexerError_BadRepeat;
}

RegexLexerError nn::ngc::RegexLexer::lexCaret(nn::ngc::RegexToken** token)
{
    nn::ngc::RegexToken* token2 = *token;
    s32 bracketDepth = mBracketDepth;
    if (bracketDepth <= 0) {
        token2->mType = cRegexTokenType_Anchor;
    } else {
        token2->mType = cRegexTokenType_Char;
    }
    nn::ngc::RegexToken* token3 = *token;
    if (bracketDepth > 0) {
        token3->mValue = 0x5E;
    } else {
        field<u8>(token3, 0xA) = 0;
    }
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexVerticalBar(nn::ngc::RegexToken** token)
{
    nn::ngc::RegexToken* token2 = *token;
    if (mBracketDepth <= 0) {
        token2->mType = cRegexTokenType_Or;
    } else {
        token2->mType = cRegexTokenType_Char;
        (*token)->mValue = 0x7C;
    }
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexEscapeChar(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_Char;
    (*token)->mValue = mPattern[mPosition];
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexUnknownEscape()
{
    return cRegexLexerError_UnknownEscape;
}

RegexLexerError nn::ngc::RegexLexer::lexHexDigits(nn::ngc::RegexToken** token, s32 digitCount)
{
    (*token)->mType = cRegexTokenType_Char;
    (*token)->mValue = 0;
    s32 readCount = 0;
    if (digitCount > 0) {
        for (;;) {
            nn::ngc::RegexToken* token2 = *token;
            s32 shifted = 0xFFFF & token2->mValue << 4;
            token2->mValue = shifted;
            s32 position = mPosition;
            if (position == mLength) break;
            char16 digit = mPattern[position];
            if ((u32)(digit - 0x30) > 9) {
                if ((u32)(digit - 0x61) > 5) {
                    if ((u32)(digit - 0x41) > 5) break;
                    (*token)->mValue = digit - 0x37 | shifted;
                } else {
                    (*token)->mValue = digit - 0x57 | shifted;
                }
            } else {
                (*token)->mValue = shifted | digit - 0x30;
            }
            readCount++;
            mPosition++;
            if (readCount >= digitCount) return cRegexLexerError_None;
        }
        return cRegexLexerError_BadHex;
    }
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexGroupOpen(nn::ngc::RegexToken** token)
{
    nn::ngc::RegexToken* token2 = *token;
    if (mBracketDepth <= 0) {
        token2->mType = cRegexTokenType_GroupOpen;
    } else {
        token2->mType = cRegexTokenType_Char;
        (*token)->mValue = 0x28;
    }
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexGroupClose(nn::ngc::RegexToken** token)
{
    nn::ngc::RegexToken* token2 = *token;
    if (mBracketDepth <= 0) {
        token2->mType = cRegexTokenType_GroupClose;
    } else {
        token2->mType = cRegexTokenType_Char;
        (*token)->mValue = 0x29;
    }
    mPosition++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexBracketOpen(nn::ngc::RegexToken** token)
{
    s32 newPosition;
    nn::ngc::RegexToken* token2 = *token;
    s32 position = mPosition;
    if (position != mLength - 1 && mPattern[position + 1] == 0x5E) {
        token2->mType = cRegexTokenType_BracketOpenNot;
        newPosition = mPosition + 2;
    } else {
        token2->mType = cRegexTokenType_BracketOpen;
        newPosition = mPosition + 1;
    }
    mPosition = newPosition;
    mBracketDepth++;
    return cRegexLexerError_None;
}

RegexLexerError nn::ngc::RegexLexer::lexBracketClose(nn::ngc::RegexToken** token)
{
    (*token)->mType = cRegexTokenType_BracketClose;
    mPosition++;
    mBracketDepth--;
    return cRegexLexerError_None;
}

nn::ngc::RegexLexer::RegexLexer()
{
    mPool = NULL;
    mLastToken = (nn::ngc::RegexToken*)this;
    mPattern = NULL;
    mPosition = 0;
    mLength = 0;
    mBracketDepth = 0;
    mFirstToken = (nn::ngc::RegexToken*)this;
}

bool nn::ngc::RegexDfaState::initialize(nn::ngc::RegexPool* pool, s32 nfaStateCount, bool isCleared)
{
    mPool = pool;
    mNfaStateCount = nfaStateCount;
    s32 v = (s32)pool->alloc((u32)(nfaStateCount + 0xF) >> 4);
    s32 nfaStates = v;
    mNfaStates = (u8*)v;
    if (nfaStates != 0) {
        if (isCleared && nfaStateCount != 0) {
            s32 index = 0;
            s32 v5 = nfaStateCount & 1;
            s32 v6 = index;
            if (v5 == 1) {
                index = 1;
                field<u8>(nfaStates, 0x0) = v6;
            }
            while ((u32)v5 < (u32)nfaStateCount) {
                v5 += 2;
                mNfaStates[index] = v6;
                mNfaStates[index + 1] = v6;
                index += 2;
            }
        }
        nn::ngc::RegexPool* pool2 = mPool;
        mTransitionPool = pool2;
        mNfaTransitionPool = pool2;
        v = 1;
    }
    return v;
}

nn::ngc::RegexDfaState::RegexDfaState()
{
    mTransitionPool = NULL;
    mLastTransition = (nn::ngc::RegexDfaTransitionNode*)this;
    mNfaTransitionPool = NULL;
    mLastNfaTransition = (nn::ngc::RegexNfaTransitionNode*)&mLastNfaTransition;
    mFirstTransition = (nn::ngc::RegexDfaTransitionNode*)this;
    mPool = NULL;
    mFirstNfaTransition = (nn::ngc::RegexNfaTransitionNode*)&mLastNfaTransition;
    mNfaStates = NULL;
    mNfaStateCount = 0;
    mIsAccepting = false;
}

bool nn::ngc::RegexSimpleMatcher::matchChars(nn::ngc::RegexToken** token, s32 start, s32 count)
{
    const char16* variants;
    s32 position = start;
    if ((u32)start < (u32)(start + count)) {
        for (;;) {
            u16 value = (*token)->mValue;
            if (mText[position] != value) {
                variants = nn::ngc::findRegexCaseVariants(value);
                if (variants) {
                    char16 variant1 = variants[1];
                    if (variant1 == 0) break;
                    char16 text = mText[position];
                    if (text == variant1) goto L26;
                    char16 variant2 = variants[2];
                    if (variant2 == 0) break;
                    if (text == variant2) goto L26;
                    char16 variant3 = variants[3];
                    if (variant3 != 0 && text == variant3) goto L26;
                    break;
                }
                return (s32)variants;
            }
        L26:;
            position++;
            *token = (*token)->mNext;
            if ((u32)position >= (u32)(start + count)) return true;
        }
        variants = NULL;
        return (s32)variants;
    }
    return true;
}

// Patterns of plain characters, with .* or an anchor around them at most, need no automaton.
RegexSimpleMatch nn::ngc::RegexSimpleMatcher::match(nn::ngc::RegexLexer* lexer, const char16* text)
{
    nn::ngc::RegexToken* startToken7;
    nn::ngc::RegexToken* startToken6;
    nn::ngc::RegexToken* startToken5;
    nn::ngc::RegexToken* startToken4;
    nn::ngc::RegexToken* startToken3;
    nn::ngc::RegexToken* startToken2;
    nn::ngc::RegexToken* startToken;
    RegexTokenType type2;
    RegexTokenType type3;
    RegexTokenType type4;
    mText = text;
    u32 textLength = wcslen(text);
    mLength = textLength;
    nn::ngc::RegexToken* firstToken = lexer->mFirstToken;
    RegexTokenType type = firstToken->mType;
    if (type == cRegexTokenType_Char) {
        nn::ngc::RegexToken* afterStart = firstToken->mNext;
        s32 startCount = 1;
        for (;;) {
            type2 = afterStart->mType;
            if (type2 != cRegexTokenType_Char) break;
            afterStart = afterStart->mNext;
            startCount++;
        }
        if (type2 == cRegexTokenType_CharClass) {
            if (field<u8>(afterStart, 0xA) == 0) {
                nn::ngc::RegexToken* next2 = afterStart->mNext;
                if (next2->mType == cRegexTokenType_ZeroOrMore && next2->mNext->mType == cRegexTokenType_End) {
                    if (textLength < (u32)startCount) return cRegexSimpleMatch_NoMatch;
                    startToken = firstToken;
                    if (matchChars(&startToken, 0, startCount)) return cRegexSimpleMatch_Match;
                    return cRegexSimpleMatch_NoMatch;
                }
            }
        } else if (type2 == cRegexTokenType_Anchor) {
            if (field<u8>(afterStart, 0xA) == 1 && afterStart->mNext->mType == cRegexTokenType_End) {
                if ((s32)textLength != startCount) return cRegexSimpleMatch_NoMatch;
                startToken2 = firstToken;
                if (matchChars(&startToken2, 0, startCount)) return cRegexSimpleMatch_Match;
                return cRegexSimpleMatch_NoMatch;
            }
        } else if (type2 == cRegexTokenType_End) {
            if ((s32)textLength != startCount) return cRegexSimpleMatch_NoMatch;
            startToken3 = firstToken;
            if (!matchChars(&startToken3, 0, startCount)) return cRegexSimpleMatch_NoMatch;
            return cRegexSimpleMatch_Match;
        }
    } else if (type == cRegexTokenType_CharClass) {
        if (field<u8>(firstToken, 0xA) == 0) {
            nn::ngc::RegexToken* next3 = firstToken->mNext;
            if (next3->mType == cRegexTokenType_ZeroOrMore) {
                nn::ngc::RegexToken* afterMiddle = next3->mNext;
                s32 middleCount = 0;
                nn::ngc::RegexToken* middleStart = afterMiddle;
                for (;;) {
                    type3 = afterMiddle->mType;
                    if (type3 != cRegexTokenType_Char) break;
                    afterMiddle = afterMiddle->mNext;
                    middleCount++;
                }
                if (type3 == cRegexTokenType_CharClass) {
                    if (middleCount != 0 && field<u8>(afterMiddle, 0xA) == 0) {
                        nn::ngc::RegexToken* next5 = afterMiddle->mNext;
                        if (next5->mType == cRegexTokenType_ZeroOrMore && next5->mNext->mType == cRegexTokenType_End) {
                            s32 v6 = middleCount;
                            s32 offset = 0;
                            if ((u32)middleCount > textLength) return cRegexSimpleMatch_NoMatch;
                            for (;;) {
                                startToken4 = middleStart;
                                if (matchChars(&startToken4, offset, v6)) return cRegexSimpleMatch_Match;
                                offset++;
                                if ((u32)(offset + v6) > mLength) return cRegexSimpleMatch_NoMatch;
                            }
                        }
                    }
                } else if (type3 == cRegexTokenType_End && middleCount != 0) {
                    if (textLength < (u32)middleCount) return cRegexSimpleMatch_NoMatch;
                    startToken5 = middleStart;
                    if (matchChars(&startToken5, textLength - middleCount, middleCount)) return cRegexSimpleMatch_Match;
                    return cRegexSimpleMatch_NoMatch;
                }
            }
        }
    } else if (type == cRegexTokenType_Anchor && field<u8>(firstToken, 0xA) == 0) {
        nn::ngc::RegexToken* afterExact = firstToken->mNext;
        s32 exactCount = 0;
        nn::ngc::RegexToken* exactStart = afterExact;
        for (;;) {
            type4 = afterExact->mType;
            if (type4 != cRegexTokenType_Char) break;
            afterExact = afterExact->mNext;
            exactCount++;
        }
        if (type4 == cRegexTokenType_Anchor) {
            if (exactCount != 0 && field<u8>(afterExact, 0xA) == 1 && afterExact->mNext->mType == cRegexTokenType_End) {
                if ((s32)textLength != exactCount) return cRegexSimpleMatch_NoMatch;
                startToken6 = exactStart;
                if (matchChars(&startToken6, 0, exactCount)) return cRegexSimpleMatch_Match;
                return cRegexSimpleMatch_NoMatch;
            }
        } else if (type4 == cRegexTokenType_End && exactCount != 0) {
            if ((s32)textLength != exactCount) return cRegexSimpleMatch_NoMatch;
            startToken7 = exactStart;
            if (matchChars(&startToken7, 0, exactCount)) return cRegexSimpleMatch_Match;
            return cRegexSimpleMatch_NoMatch;
        }
    }
    return cRegexSimpleMatch_NotSimple;
}

nn::ngc::RegexSimpleMatcher::RegexSimpleMatcher()
{
    mText = NULL;
    mLength = 0;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseSequence(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start)
{
    nn::ngc::RegexNfaState* startCopy;
    s32 repeatedEnd;
    s32 atomEnd;
    s32 atomEndCopy;
    s32 result;
    repeatedEnd = 0;
    atomEnd = 0;
    for (;;) {
        s32* parseFunction = &sRegexParseFunctions[mToken->mType][0];
        s32 thisOffset = parseFunction[1];
        s32 object = (s32)((u8*)this + (thisOffset >> 1));
        s32 function = (thisOffset & 1) == 0 ? *parseFunction : field<s32>(field<s32>(object, 0x0), *parseFunction);
        startCopy = *start;
        result = ((s32 (*)(s32, s32, s32))function)(object, (s32)&atomEnd, (s32)&startCopy);
        if (result == 1) {
            *end = *start;
            return cRegexParseResult_Ok;
        }
        if (result != 0) break;
        s32* p3 = &sRegexRepeatFunctions[mToken->mType][0];
        s32 p32 = p3[1];
        s32 v5 = (s32)((u8*)this + (p32 >> 1));
        s32 v6 = (p32 & 1) == 0 ? *p3 : field<s32>(field<s32>(v5, 0x0), *p3);
        startCopy = *start;
        atomEndCopy = atomEnd;
        result = ((s32 (*)(s32, s32, s32, s32))v6)(v5, (s32)&repeatedEnd, (s32)&startCopy, (s32)&atomEndCopy);
        if (result != 1 && result != 0) break;
        *start = (nn::ngc::RegexNfaState*)repeatedEnd;
    }
    return (RegexParseResult)result;
}

void nn::ngc::createRegexNfaState(nn::ngc::RegexNfaState** state, nn::ngc::RegexNfaBuilder* builder)
{
    void* newState = builder->mStatePool->alloc(2);
    if (!newState) {
        *state = NULL;
    } else {
        if ((s32)((u8*)newState + 0x8) != 0) {
            field<s32>(newState, 0x10) = 0;
            field<s32>(newState, 0x8) = (s32)((u8*)newState + 0x8);
            field<s32>(newState, 0x14) = 0;
            field<s32>(newState, 0xC) = (s32)((u8*)newState + 0x8);
        }
        field<s32>(newState, 0x0) = (s32)builder->mLastState;
        field<s32>(newState, 0x4) = (s32)&builder->mLastState;
        builder->mLastState = (nn::ngc::RegexNfaState*)newState;
        field<s32>(field<s32>(newState, 0x0), 0x4) = (s32)newState;
        *state = (nn::ngc::RegexNfaState*)newState;
        field<s32>(newState, 0x10) = (s32)builder->mPool;
    }
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseBrackets(nn::ngc::RegexCharSet* charSet)
{
    nn::ngc::RegexCharSet nestedSet;
    RegexParseResult addResult;
    RegexParseResult result;
    s32 v4;
    nn::ngc::RegexCharSet* regexCharSet;
    RegexParseResult notSetResult;
    nn::ngc::RegexToken* next2;
    s32 itemCount = 0;
    for (;;) {
        nn::ngc::RegexToken* token = mToken;
        RegexTokenType type = token->mType;
        if (type != cRegexTokenType_Range) {
            if (type >= cRegexTokenType_Range) {
                if (type != cRegexTokenType_And) {
                    if (type == cRegexTokenType_CharClass) {
                        if (!charSet->addClass(field<u8>(token, 0xA))) return cRegexParseResult_NoMemory;
                        itemCount++;
                        next2 = mToken->mNext;
                    } else {
                        if (type != cRegexTokenType_NotCharClass) {
                            if (type != cRegexTokenType_End) goto L1C;
                            result = cRegexParseResult_UnmatchedBracket;
                            return result;
                        }
                        nestedSet.mLastRange = (nn::ngc::RegexRange*)&nestedSet;
                        nestedSet.mFirstRange = (nn::ngc::RegexRange*)&nestedSet;
                        nestedSet.mPool = NULL;
                        nestedSet.mPool = mPool;
                        if (!nestedSet.addClass(field<u8>(mToken, 0xA)) || !nestedSet.invert() || !charSet->add(&nestedSet)) {
                            regexCharSet = &nestedSet;
                            if (!nestedSet.mPool) return cRegexParseResult_NoMemory;
                            nn::ngc::RegexRange* firstRange4 = nestedSet.mFirstRange;
                            if ((s32)firstRange4 == (s32)regexCharSet) goto LC0;
                            for (;;) {
                                nn::ngc::RegexRange* regexRange4 = firstRange4;
                                firstRange4 = firstRange4->mNext;
                                nestedSet.mPool->free(regexRange4, 1);
                                if ((s32)firstRange4 == (s32)regexCharSet) goto LC0;
                            }
                        }
                        if (nestedSet.mPool) {
                            nn::ngc::RegexRange* firstRange5 = nestedSet.mFirstRange;
                            while ((s32)firstRange5 != (s32)&nestedSet) {
                                nn::ngc::RegexRange* regexRange5 = firstRange5;
                                firstRange5 = firstRange5->mNext;
                                nestedSet.mPool->free(regexRange5, 1);
                            }
                            nestedSet.mLastRange = (nn::ngc::RegexRange*)&nestedSet;
                            nestedSet.mFirstRange = (nn::ngc::RegexRange*)&nestedSet;
                            nestedSet.mPool = NULL;
                        }
                        itemCount++;
                        next2 = mToken->mNext;
                    }
                    mToken = next2;
                    continue;
                }
                nn::ngc::RegexToken* next = token->mNext;
                mToken = next;
                RegexTokenType type2 = next->mType;
                if (itemCount == 0) {
                    if (type2 != cRegexTokenType_And && type2 != cRegexTokenType_BracketClose) continue;
                    return cRegexParseResult_EmptyBrackets;
                }
                if (type2 == cRegexTokenType_And || type2 == cRegexTokenType_BracketClose) continue;
                v4 = 0;
                nestedSet.mLastRange = (nn::ngc::RegexRange*)&nestedSet;
                nestedSet.mFirstRange = (nn::ngc::RegexRange*)&nestedSet;
                nestedSet.mPool = (nn::ngc::RegexPool*)v4;
                nestedSet.mPool = mPool;
                RegexParseResult nestedResult = parseBrackets(&nestedSet);
                if (nestedResult != cRegexParseResult_Ok) {
                    if (nestedSet.mPool) {
                        nn::ngc::RegexRange* firstRange3 = nestedSet.mFirstRange;
                        while ((s32)firstRange3 != (s32)&nestedSet) {
                            nn::ngc::RegexRange* regexRange3 = firstRange3;
                            firstRange3 = firstRange3->mNext;
                            nestedSet.mPool->free(regexRange3, 1);
                        }
                        nestedSet.mLastRange = (nn::ngc::RegexRange*)&nestedSet;
                        nestedSet.mPool = NULL;
                        nestedSet.mFirstRange = (nn::ngc::RegexRange*)&nestedSet;
                    }
                    return nestedResult;
                }
                bool v7 = charSet->intersect(&nestedSet);
                nn::ngc::RegexPool* pool = nestedSet.mPool;
                regexCharSet = &nestedSet;
                if (v7) {
                    if (!pool) continue;
                    nn::ngc::RegexRange* firstRange2 = nestedSet.mFirstRange;
                    if ((s32)firstRange2 == (s32)regexCharSet) goto L137;
                    for (;;) {
                        nn::ngc::RegexRange* regexRange2 = firstRange2;
                        firstRange2 = firstRange2->mNext;
                        nestedSet.mPool->free(regexRange2, 1);
                        if ((s32)firstRange2 == (s32)regexCharSet) goto L137;
                    }
                }
                if (!pool) return cRegexParseResult_NoMemory;
                nn::ngc::RegexRange* firstRange = nestedSet.mFirstRange;
                while ((s32)firstRange != (s32)regexCharSet) {
                    nn::ngc::RegexRange* regexRange = firstRange;
                    firstRange = firstRange->mNext;
                    nestedSet.mPool->free(regexRange, 1);
                }
            } else {
                if (type == cRegexTokenType_Char) {
                    nn::ngc::RegexToken* next3 = token->mNext;
                    s32 first = token->mValue;
                    mToken = next3;
                    if (next3->mType == cRegexTokenType_Range) {
                        nn::ngc::RegexToken* next4 = next3->mNext;
                        mToken = next4;
                        if (next4->mType == cRegexTokenType_Char) {
                            u16 last = next4->mValue;
                            if (last < (u32)first) return cRegexParseResult_BadRange;
                            s32 character = first;
                            if ((u32)first <= last) {
                                while (charSet->addRange(character, character)) {
                                    const char16* variants = nn::ngc::findRegexCaseVariants(character);
                                    if (variants) {
                                        for (s32 variantIndex = 0; variantIndex < 3; variantIndex++) {
                                            char16 variant = variants[variantIndex + 1];
                                            if (variant == 0) break;
                                            if (!charSet->addRange(variant, variant)) goto L65;
                                        }
                                    }
                                    character = (u16)(character + 1);
                                    if ((u32)character > last) goto L60;
                                }
                            L65:;
                                addResult = cRegexParseResult_NoMemory;
                                goto L28;
                            }
                        L60:;
                            addResult = cRegexParseResult_Ok;
                            mToken = mToken->mNext;
                            goto L28;
                        }
                        addResult = addCharIgnoringCase(charSet, first);
                        if (addResult != cRegexParseResult_Ok) goto L28;
                        first = 0x2D;
                    }
                    addResult = addCharIgnoringCase(charSet, first);
                L28:;
                    if (addResult != cRegexParseResult_Ok) return addResult;
                    itemCount++;
                    continue;
                }
                if (type == cRegexTokenType_BracketOpen) {
                    mToken = token->mNext;
                    result = parseBrackets(charSet);
                    if (result != cRegexParseResult_Ok) return result;
                    mToken = mToken->mNext;
                    continue;
                }
                if (type != cRegexTokenType_BracketOpenNot) {
                    if (type != cRegexTokenType_BracketClose) goto L1C;
                    if (itemCount == 0) return cRegexParseResult_EmptyBrackets;
                    result = cRegexParseResult_Ok;
                    return result;
                }
                v4 = 0;
                nestedSet.mLastRange = (nn::ngc::RegexRange*)&nestedSet;
                nestedSet.mFirstRange = (nn::ngc::RegexRange*)&nestedSet;
                nestedSet.mPool = (nn::ngc::RegexPool*)v4;
                nestedSet.mPool = mPool;
                mToken = mToken->mNext;
                notSetResult = parseBrackets(&nestedSet);
                if (notSetResult != cRegexParseResult_Ok) break;
                mToken = mToken->mNext;
                if (nestedSet.invert() && charSet->add(&nestedSet)) {
                    regexCharSet = &nestedSet;
                    if (!nestedSet.mPool) continue;
                    nn::ngc::RegexRange* firstRange7 = nestedSet.mFirstRange;
                    if ((s32)firstRange7 == (s32)regexCharSet) goto L137;
                    for (;;) {
                        nn::ngc::RegexRange* regexRange7 = firstRange7;
                        firstRange7 = firstRange7->mNext;
                        nestedSet.mPool->free(regexRange7, 1);
                        if ((s32)firstRange7 == (s32)regexCharSet) goto L137;
                    }
                }
                regexCharSet = &nestedSet;
                if (!nestedSet.mPool) return cRegexParseResult_NoMemory;
                nn::ngc::RegexRange* firstRange6 = nestedSet.mFirstRange;
                while ((s32)firstRange6 != (s32)regexCharSet) {
                    nn::ngc::RegexRange* regexRange6 = firstRange6;
                    firstRange6 = firstRange6->mNext;
                    nestedSet.mPool->free(regexRange6, 1);
                }
            }
        LC0:;
            nestedSet.mLastRange = (nn::ngc::RegexRange*)regexCharSet;
            nestedSet.mPool = NULL;
            nestedSet.mFirstRange = (nn::ngc::RegexRange*)regexCharSet;
            return cRegexParseResult_NoMemory;
        L137:;
            nestedSet.mLastRange = (nn::ngc::RegexRange*)regexCharSet;
            nestedSet.mFirstRange = (nn::ngc::RegexRange*)regexCharSet;
            nestedSet.mPool = (nn::ngc::RegexPool*)v4;
            continue;
        L1C:;
            result = cRegexParseResult_UnexpectedToken;
            return result;
        }
        if (charSet->addRange(0x2D, 0x2D)) {
            const char16* dashVariants = nn::ngc::findRegexCaseVariants(0x2D);
            if (dashVariants) {
                for (s32 j = 0; j < 3; j++) {
                    char16 dashVariant = dashVariants[j + 1];
                    if (dashVariant == 0) break;
                    if (!charSet->addRange(dashVariant, dashVariant)) return cRegexParseResult_NoMemory;
                }
            }
            itemCount++;
            mToken = mToken->mNext;
            continue;
        }
        return cRegexParseResult_NoMemory;
    }
    if (nestedSet.mPool) {
        nn::ngc::RegexRange* firstRange8 = nestedSet.mFirstRange;
        while ((s32)firstRange8 != (s32)&nestedSet) {
            nn::ngc::RegexRange* regexRange8 = firstRange8;
            firstRange8 = firstRange8->mNext;
            nestedSet.mPool->free(regexRange8, 1);
        }
        nestedSet.mLastRange = (nn::ngc::RegexRange*)&nestedSet;
        nestedSet.mPool = NULL;
        nestedSet.mFirstRange = (nn::ngc::RegexRange*)&nestedSet;
    }
    return notSetResult;
}

// parseSequence is in here a second time.
RegexParseResult nn::ngc::RegexNfaBuilder::parseAlternatives(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start)
{
    s32 b64[3];
    nn::ngc::RegexNfaState* b58;
    nn::ngc::RegexNfaState* sequenceEnd;
    nn::ngc::RegexNfaState* branchEnd;
    nn::ngc::RegexNfaState* branchStart;
    s32 repeatedEnd;
    s32 atomEnd;
    s32 b34;
    s32 v15;
    branchEnd = NULL;
    branchStart = *start;
    RegexParseResult result = parseSequence(&branchEnd, &branchStart);
    if (result == cRegexParseResult_Ok) {
        if (mToken->mType == cRegexTokenType_Or) {
            void* commonEnd = mStatePool->alloc(2);
            if (commonEnd) {
                if ((s32)((u8*)commonEnd + 0x8) != 0) {
                    field<s32>(commonEnd, 0x10) = 0;
                    field<s32>(commonEnd, 0x8) = (s32)((u8*)commonEnd + 0x8);
                    field<s32>(commonEnd, 0x14) = 0;
                    field<s32>(commonEnd, 0xC) = (s32)((u8*)commonEnd + 0x8);
                }
                field<s32>(commonEnd, 0x0) = (s32)mLastState;
                field<s32>(commonEnd, 0x4) = (s32)&mLastState;
                mLastState = (nn::ngc::RegexNfaState*)commonEnd;
                field<s32>(field<s32>(commonEnd, 0x0), 0x4) = (s32)commonEnd;
                field<s32>(commonEnd, 0x10) = (s32)mPool;
                s32 firstEnd = (s32)branchEnd;
                void* firstTransition = ((nn::ngc::RegexPool*)field<s32>(firstEnd, 0x10))->alloc(2);
                if (firstTransition) {
                    if ((s32)((u8*)firstTransition + 0x8) != 0) new ((u8*)firstTransition + 0x8) nn::ngc::RegexNfaTransition();
                    field<s32>(firstTransition, 0x0) = field<s32>(firstEnd, 0x8);
                    field<s32>(firstTransition, 0x4) = firstEnd + 8;
                    field<s32>(firstEnd, 0x8) = (s32)firstTransition;
                    field<s32>(field<s32>(firstTransition, 0x0), 0x4) = (s32)firstTransition;
                    b58 = (nn::ngc::RegexNfaState*)commonEnd;
                    ((nn::ngc::RegexNfaTransition*)((u8*)firstTransition + 0x8))->setEpsilon(&b58);
                    for (;;) {
                        nn::ngc::RegexToken* token = mToken;
                        if (token->mType != cRegexTokenType_Or) {
                            *end = (nn::ngc::RegexNfaState*)commonEnd;
                            goto L46;
                        }
                        mToken = token->mNext;
                        nn::ngc::RegexNfaState* start2 = *start;
                        atomEnd = 0;
                        nn::ngc::RegexNfaState* sequenceEnd2 = start2;
                        repeatedEnd = 0;
                        for (;;) {
                            s32* p3 = &sRegexParseFunctions[mToken->mType][0];
                            s32 p32 = p3[1];
                            s32 v7 = (s32)((u8*)this + (p32 >> 1));
                            s32 v8 = (p32 & 1) == 0 ? *p3 : field<s32>(field<s32>(v7, 0x0), *p3);
                            field<s32>(b64, 0x0) = (s32)sequenceEnd2;
                            result = (RegexParseResult)((s32 (*)(s32, s32, s32))v8)(v7, (s32)&atomEnd, (s32)b64);
                            if (result == cRegexParseResult_SequenceEnd) break;
                            if (result != cRegexParseResult_Ok) return result;
                            s32* p6 = &sRegexRepeatFunctions[mToken->mType][0];
                            s32 p62 = p6[1];
                            s32 v13 = (s32)((u8*)this + (p62 >> 1));
                            s32 v14 = (p62 & 1) == 0 ? *p6 : field<s32>(field<s32>(v13, 0x0), *p6);
                            field<s32>(b64, 0x0) = (s32)sequenceEnd2;
                            b34 = atomEnd;
                            v15 = ((s32 (*)(s32, s32, s32, s32))v14)(v13, (s32)&repeatedEnd, (s32)b64, (s32)&b34);
                            if (v15 != 1 && v15 != 0) return (RegexParseResult)v15;
                            sequenceEnd2 = (nn::ngc::RegexNfaState*)repeatedEnd;
                        }
                        nn::ngc::RegexNfaTransitionNode** p4 = &sequenceEnd2->mLastTransition;
                        void* nextTransition = sequenceEnd2->mPool->alloc(2);
                        if (!nextTransition) {
                            nextTransition = NULL;
                        } else {
                            nn::ngc::RegexNfaTransition* regexNfaTransition = (nn::ngc::RegexNfaTransition*)((u8*)nextTransition + 0x8);
                            if ((s32)((u8*)nextTransition + 0x8) != 0) new (regexNfaTransition) nn::ngc::RegexNfaTransition();
                            field<s32>(nextTransition, 0x0) = (s32)*p4;
                            field<s32>(nextTransition, 0x4) = (s32)p4;
                            *p4 = (nn::ngc::RegexNfaTransitionNode*)nextTransition;
                            field<s32>(field<s32>(nextTransition, 0x0), 0x4) = (s32)nextTransition;
                        }
                        if (!nextTransition) return cRegexParseResult_NoMemory;
                        sequenceEnd = (nn::ngc::RegexNfaState*)commonEnd;
                        ((nn::ngc::RegexNfaTransition*)((u8*)nextTransition + 0x8))->setEpsilon(&sequenceEnd);
                    }
                    return (RegexParseResult)v15;
                }
            }
            return cRegexParseResult_NoMemory;
        }
        *end = branchEnd;
    L46:;
        result = cRegexParseResult_Ok;
    }
    return result;
}

RegexParseResult nn::ngc::RegexNfaBuilder::repeatBetween(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end)
{
    s32 stack[15];
    s32 v4;
    nn::ngc::createRegexNfaState((nn::ngc::RegexNfaState**)((s32)stack + 0x28), this);
    if (field<s32>(stack, 0x28) != 0) {
        nn::ngc::RegexNfaState* lastEnd = *end;
        s32 copyCount = 1;
        if (mToken->mMax > 1) {
            for (;;) {
                new (stack) nn::ngc::RegexNfaStateCopier(&mLastState, mPool);
                field<s32>(stack, 0x20) = 0;
                field<s32>(stack, 0x2C) = (s32)*start;
                field<s32>(stack, 0x1C) = (s32)*end;
                if (!((nn::ngc::RegexNfaStateCopier*)stack)->copy((nn::ngc::RegexNfaState**)((s32)stack + 32), (nn::ngc::RegexNfaState**)((s32)stack + 0x2C), (nn::ngc::RegexNfaState**)((s32)stack + 0x1C))) {
                    v4 = (s32)stack;
                    if (field<s32>(stack, 0x8) == 0) return cRegexParseResult_NoMemory;
                    s32 v5 = field<s32>(stack, 0x4);
                    while (v5 != v4) {
                        void* p = (void*)v5;
                        v5 = field<s32>(v5, 0x4);
                        ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p, 1);
                    }
                } else {
                    nn::ngc::RegexNfaTransitionNode** p2 = &lastEnd->mLastTransition;
                    void* linkNode = lastEnd->mPool->alloc(2);
                    if (linkNode) {
                        if ((s32)((u8*)linkNode + 0x8) != 0) new ((u8*)linkNode + 0x8) nn::ngc::RegexNfaTransition();
                        field<s32>(linkNode, 0x0) = (s32)*p2;
                        field<s32>(linkNode, 0x4) = (s32)p2;
                        *p2 = (nn::ngc::RegexNfaTransitionNode*)linkNode;
                        field<s32>(field<s32>(linkNode, 0x0), 0x4) = (s32)linkNode;
                        field<s32>(stack, 0x18) = field<s32>(stack, 0x20);
                        ((nn::ngc::RegexNfaTransition*)((u8*)linkNode + 0x8))->setEpsilon((nn::ngc::RegexNfaState**)((s32)stack + 0x18));
                        field<s32>(stack, 0x1C) = (s32)*end;
                        nn::ngc::findRegexStateCopy((nn::ngc::RegexStateMapNode**)((s32)stack + 0x30), (nn::ngc::RegexNfaStateCopier*)stack, (nn::ngc::RegexNfaState**)((s32)stack + 0x1C));
                        lastEnd = (nn::ngc::RegexNfaState*)field<s32>(field<s32>(stack, 0x30), 0xC);
                        if (mToken->mValue <= (u32)(copyCount + 1)) {
                            nn::ngc::RegexNfaTransitionNode** p5 = &lastEnd->mLastTransition;
                            void* skipNode = lastEnd->mPool->alloc(2);
                            if (!skipNode) break;
                            if ((s32)((u8*)skipNode + 0x8) != 0) new ((u8*)skipNode + 0x8) nn::ngc::RegexNfaTransition();
                            field<s32>(skipNode, 0x0) = (s32)*p5;
                            field<s32>(skipNode, 0x4) = (s32)p5;
                            *p5 = (nn::ngc::RegexNfaTransitionNode*)skipNode;
                            field<s32>(field<s32>(skipNode, 0x0), 0x4) = (s32)skipNode;
                            field<s32>(stack, 0x24) = field<s32>(stack, 0x28);
                            ((nn::ngc::RegexNfaTransition*)((u8*)skipNode + 0x8))->setEpsilon((nn::ngc::RegexNfaState**)((s32)stack + 0x24));
                        }
                        if (field<s32>(stack, 0x8) != 0) {
                            s32 v20 = field<s32>(stack, 0x4);
                            while (v20 != (s32)stack) {
                                void* p8 = (void*)v20;
                                v20 = field<s32>(v20, 0x4);
                                ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p8, 1);
                            }
                            field<s32>(stack, 0x0) = (s32)stack;
                            field<s32>(stack, 0x4) = (s32)stack;
                            field<s32>(stack, 0x8) = 0;
                        }
                        copyCount++;
                        if (mToken->mMax > (u32)copyCount) continue;
                        goto L6C;
                    }
                    v4 = (s32)stack;
                    if (field<s32>(stack, 0x8) == 0) return cRegexParseResult_NoMemory;
                    s32 v9 = field<s32>(stack, 0x4);
                    while (v9 != v4) {
                        void* p4 = (void*)v9;
                        v9 = field<s32>(v9, 0x4);
                        ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p4, 1);
                    }
                }
                field<s32>(stack, 0x0) = v4;
                field<s32>(stack, 0x4) = v4;
                field<s32>(stack, 0x8) = 0;
                return cRegexParseResult_NoMemory;
            }
            if (field<s32>(stack, 0x8) == 0) return cRegexParseResult_NoMemory;
            s32 v15 = field<s32>(stack, 0x4);
            while (v15 != (s32)stack) {
                void* p7 = (void*)v15;
                v15 = field<s32>(v15, 0x4);
                ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p7, 1);
            }
            field<s32>(stack, 0x0) = (s32)stack;
            field<s32>(stack, 0x4) = (s32)stack;
            field<s32>(stack, 0x8) = 0;
            return cRegexParseResult_NoMemory;
        }
    L6C:;
        if (mToken->mValue == 0) {
            nn::ngc::addRegexNfaTransition((nn::ngc::RegexNfaTransitionNode**)((s32)stack + 4), (nn::ngc::RegexNfaTransitionList*)&(*start)->mLastTransition);
            s32 v25 = field<s32>(stack, 0x4);
            if (v25 == 0) return cRegexParseResult_NoMemory;
            field<s32>(stack, 0x0) = field<s32>(stack, 0x28);
            ((nn::ngc::RegexNfaTransition*)(v25 + 8))->setEpsilon((nn::ngc::RegexNfaState**)stack);
        }
        nn::ngc::RegexToken* token = mToken;
        if (token->mValue <= 1 && token->mMax != 0) {
            nn::ngc::addRegexNfaTransition((nn::ngc::RegexNfaTransitionNode**)((s32)stack + 4), (nn::ngc::RegexNfaTransitionList*)&(*end)->mLastTransition);
            s32 v29 = field<s32>(stack, 0x4);
            if (v29 == 0) return cRegexParseResult_NoMemory;
            field<s32>(stack, 0x0) = field<s32>(stack, 0x28);
            ((nn::ngc::RegexNfaTransition*)(v29 + 8))->setEpsilon((nn::ngc::RegexNfaState**)stack);
        }
        *out = (nn::ngc::RegexNfaState*)field<s32>(stack, 0x28);
        mToken = mToken->mNext;
        return cRegexParseResult_Ok;
    }
    return cRegexParseResult_NoMemory;
}

RegexParseResult nn::ngc::RegexNfaBuilder::addCharIgnoringCase(nn::ngc::RegexCharSet* charSet, u16 character)
{
    if (charSet->addRange(character, character)) {
        const char16* variants = nn::ngc::findRegexCaseVariants(character);
        if (variants) {
            for (s32 i = 0; i < 3; i++) {
                char16 variant = variants[i + 1];
                if (variant == 0) break;
                if (!charSet->addRange(variant, variant)) return cRegexParseResult_NoMemory;
            }
        }
        return cRegexParseResult_Ok;
    }
    return cRegexParseResult_NoMemory;
}

RegexParseResult nn::ngc::RegexNfaBuilder::repeatNone(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end)
{
    *out = *end;
    return cRegexParseResult_SequenceEnd;
}

RegexParseResult nn::ngc::RegexNfaBuilder::repeatAtLeast(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end)
{
    nn::ngc::RegexNfaState* stack[19];
    s32 v5;
    s32 stack4;
    nn::ngc::RegexNfaTransitionNode** p2;
    void* linkNode;
    if (mToken->mValue == 0) {
        nn::ngc::addRegexNfaTransition((nn::ngc::RegexNfaTransitionNode**)&stack[1], (nn::ngc::RegexNfaTransitionList*)&(*end)->mLastTransition);
        s32 transition = (s32)stack[1];
        if (transition != 0) {
            stack[0] = *start;
            ((nn::ngc::RegexNfaTransition*)(transition + 8))->setEpsilon((nn::ngc::RegexNfaState**)stack);
            *out = *start;
            goto L63;
        }
    } else {
        s32 copyCount = 1;
        stack[17] = *start;
        nn::ngc::RegexNfaState* lastEnd = *end;
        if (mToken->mValue > 1) {
            for (;;) {
                new (&stack[3]) nn::ngc::RegexNfaStateCopier(&mLastState, mPool);
                stack[8] = NULL;
                stack[13] = *start;
                stack[0] = *end;
                if (!((nn::ngc::RegexNfaStateCopier*)&stack[3])->copy(&stack[8], &stack[13], (nn::ngc::RegexNfaState**)stack)) break;
                p2 = &lastEnd->mLastTransition;
                linkNode = lastEnd->mPool->alloc(2);
                if (linkNode) {
                    if ((s32)((u8*)linkNode + 0x8) != 0) new ((u8*)linkNode + 0x8) nn::ngc::RegexNfaTransition();
                    field<s32>(linkNode, 0x0) = (s32)*p2;
                    field<s32>(linkNode, 0x4) = (s32)p2;
                    *p2 = (nn::ngc::RegexNfaTransitionNode*)linkNode;
                    field<s32>(field<s32>(linkNode, 0x0), 0x4) = (s32)linkNode;
                    stack[0] = stack[8];
                    ((nn::ngc::RegexNfaTransition*)((u8*)linkNode + 0x8))->setEpsilon((nn::ngc::RegexNfaState**)stack);
                    stack[17] = stack[8];
                    stack[0] = *end;
                    nn::ngc::findRegexStateCopy((nn::ngc::RegexStateMapNode**)&stack[14], (nn::ngc::RegexNfaStateCopier*)&stack[3], (nn::ngc::RegexNfaState**)stack);
                    lastEnd = (nn::ngc::RegexNfaState*)stack[14]->mFirstTransition;
                    if (stack[5]) {
                        s32 stack5 = (s32)stack[4];
                        while ((u32)stack5 != (u32)(s32)&stack[3]) {
                            void* p5 = (void*)stack5;
                            stack5 = field<s32>(stack5, 0x4);
                            ((nn::ngc::RegexPool*)stack[5])->free(p5, 1);
                        }
                        stack[4] = (nn::ngc::RegexNfaState*)&stack[3];
                        stack[5] = NULL;
                        stack[3] = (nn::ngc::RegexNfaState*)&stack[3];
                    }
                    copyCount++;
                    if (mToken->mValue > copyCount) continue;
                    goto L56;
                }
                v5 = (s32)&stack[3];
                if (!stack[5]) return cRegexParseResult_NoMemory;
                stack4 = (s32)stack[4];
                while (stack4 != v5) {
                    void* p4 = (void*)stack4;
                    stack4 = field<s32>(stack4, 0x4);
                    ((nn::ngc::RegexPool*)stack[5])->free(p4, 1);
                }
            L88:;
                stack[3] = (nn::ngc::RegexNfaState*)v5;
                stack[4] = (nn::ngc::RegexNfaState*)v5;
                stack[5] = NULL;
                return cRegexParseResult_NoMemory;
            }
            v5 = (s32)&stack[3];
            if (!stack[5]) return cRegexParseResult_NoMemory;
            s32 stack3 = (s32)stack[4];
            if (stack3 == v5) goto L88;
            for (;;) {
                void* p = (void*)stack3;
                stack3 = field<s32>(stack3, 0x4);
                ((nn::ngc::RegexPool*)stack[5])->free(p, 1);
                if (stack3 == v5) goto L88;
            }
        }
    L56:;
        nn::ngc::addRegexNfaTransition((nn::ngc::RegexNfaTransitionNode**)&stack[12], (nn::ngc::RegexNfaTransitionList*)&lastEnd->mLastTransition);
        s32 loopTransition = (s32)stack[12];
        if (loopTransition != 0) {
            stack[9] = stack[17];
            ((nn::ngc::RegexNfaTransition*)(loopTransition + 8))->setEpsilon(&stack[9]);
            *out = lastEnd;
            goto L63;
        }
    }
    return cRegexParseResult_NoMemory;
L63:;
    mToken = mToken->mNext;
    return cRegexParseResult_Ok;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseBracketOpen(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start)
{
    nn::ngc::RegexNfaState* target;
    nn::ngc::RegexNfaState* newState;
    s32 node[2];
    nn::ngc::createRegexNfaState(&newState, this);
    if (newState) {
        nn::ngc::addRegexNfaTransition((nn::ngc::RegexNfaTransitionNode**)node, (nn::ngc::RegexNfaTransitionList*)&(*start)->mLastTransition);
        s32 transition = field<s32>(node, 0x0);
        if (transition != 0) {
            target = newState;
            ((nn::ngc::RegexNfaTransition*)(transition + 8))->setCharSet(&target, mPool);
            mToken = mToken->mNext;
            RegexParseResult result = parseBrackets((nn::ngc::RegexCharSet*)(field<s32>(node, 0x0) + 16));
            if (result == cRegexParseResult_Ok) {
                *end = newState;
                mToken = mToken->mNext;
                result = cRegexParseResult_Ok;
            }
            return result;
        }
    }
    return cRegexParseResult_NoMemory;
}

RegexParseResult nn::ngc::RegexNfaBuilder::repeatZeroOrOne(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end)
{
    nn::ngc::RegexNfaState* target;
    nn::ngc::RegexNfaTransitionNode* node;
    s32 result;
    nn::ngc::addRegexNfaTransition(&node, (nn::ngc::RegexNfaTransitionList*)&(*start)->mLastTransition);
    s32 transition = (s32)node;
    if (transition == 0) {
        result = 2;
    } else {
        target = *end;
        ((nn::ngc::RegexNfaTransition*)(transition + 8))->setEpsilon(&target);
        *out = *end;
        mToken = mToken->mNext;
        result = 0;
    }
    return (RegexParseResult)result;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseBracketOpenNot(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start)
{
    s32 target[2];
    nn::ngc::RegexNfaState* newState;
    nn::ngc::RegexNfaTransitionNode* node;
    nn::ngc::createRegexNfaState(&newState, this);
    if (newState) {
        nn::ngc::addRegexNfaTransition(&node, (nn::ngc::RegexNfaTransitionList*)&(*start)->mLastTransition);
        s32 transition = (s32)node;
        if (transition != 0) {
            field<s32>(target, 0x0) = (s32)newState;
            ((nn::ngc::RegexNfaTransition*)(transition + 8))->setCharSet((nn::ngc::RegexNfaState**)target, mPool);
            mToken = mToken->mNext;
            RegexParseResult result = parseBrackets(&node->mTransition.mCharSet);
            if (result == cRegexParseResult_Ok) {
                if (!node->mTransition.mCharSet.invert()) return cRegexParseResult_NoMemory;
                *end = newState;
                mToken = mToken->mNext;
                result = cRegexParseResult_Ok;
            }
            return result;
        }
    }
    return cRegexParseResult_NoMemory;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseSequenceEnd(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start)
{
    *end = *start;
    return cRegexParseResult_SequenceEnd;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseUnexpected()
{
    return cRegexParseResult_UnexpectedToken;
}

RegexParseResult nn::ngc::RegexNfaBuilder::repeatOneOrMore(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end)
{
    nn::ngc::RegexNfaState* target;
    s32 node[2];
    s32 result;
    nn::ngc::addRegexNfaTransition((nn::ngc::RegexNfaTransitionNode**)node, (nn::ngc::RegexNfaTransitionList*)&(*end)->mLastTransition);
    s32 transition = field<s32>(node, 0x0);
    if (transition == 0) {
        result = 2;
    } else {
        target = *start;
        ((nn::ngc::RegexNfaTransition*)(transition + 8))->setEpsilon(&target);
        *out = *end;
        mToken = mToken->mNext;
        result = 0;
    }
    return (RegexParseResult)result;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseUnmatchedBracket()
{
    return cRegexParseResult_UnmatchedBracket;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseGroupClose()
{
    return (RegexParseResult)(mGroupDepth == 0 ? 3 : 1);
}

RegexParseResult nn::ngc::RegexNfaBuilder::repeatZeroOrMore(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end)
{
    nn::ngc::RegexNfaState* target;
    nn::ngc::RegexNfaTransitionNode* node;
    s32 result;
    nn::ngc::addRegexNfaTransition(&node, (nn::ngc::RegexNfaTransitionList*)&(*end)->mLastTransition);
    s32 transition = (s32)node;
    if (transition == 0) {
        result = 2;
    } else {
        target = *start;
        ((nn::ngc::RegexNfaTransition*)(transition + 8))->setEpsilon(&target);
        *out = *start;
        mToken = mToken->mNext;
        result = 0;
    }
    return (RegexParseResult)result;
}

RegexParseResult nn::ngc::RegexNfaBuilder::repeatExactly(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end)
{
    s32 stack[9];
    s32 transition;
    s32 v10;
    s32 v15;
    nn::ngc::RegexNfaTransitionNode** p2;
    void* linkNode;
    nn::ngc::RegexNfaState* start2;
    nn::ngc::RegexNfaTransitionNode* transitionNode;
    if (mToken->mValue != 0) {
        nn::ngc::RegexNfaState* lastEnd = *end;
        s32 copyCount = 1;
        if (mToken->mValue > 1) {
            for (;;) {
                new (stack) nn::ngc::RegexNfaStateCopier(&mLastState, mPool);
                field<s32>(stack, 0x18) = 0;
                field<s32>(stack, 0x1C) = (s32)*start;
                field<s32>(stack, 0x14) = (s32)*end;
                if (!((nn::ngc::RegexNfaStateCopier*)stack)->copy((nn::ngc::RegexNfaState**)((s32)stack + 0x18), (nn::ngc::RegexNfaState**)((s32)stack + 0x1C), (nn::ngc::RegexNfaState**)((s32)stack + 0x14))) break;
                p2 = &lastEnd->mLastTransition;
                linkNode = lastEnd->mPool->alloc(2);
                if (linkNode) {
                    if ((s32)((u8*)linkNode + 0x8) != 0) new ((u8*)linkNode + 0x8) nn::ngc::RegexNfaTransition();
                    field<s32>(linkNode, 0x0) = (s32)*p2;
                    field<s32>(linkNode, 0x4) = (s32)p2;
                    *p2 = (nn::ngc::RegexNfaTransitionNode*)linkNode;
                    field<s32>(field<s32>(linkNode, 0x0), 0x4) = (s32)linkNode;
                    field<s32>(stack, 0x14) = field<s32>(stack, 0x18);
                    ((nn::ngc::RegexNfaTransition*)((u8*)linkNode + 0x8))->setEpsilon((nn::ngc::RegexNfaState**)((s32)stack + 0x14));
                    field<s32>(stack, 0x14) = (s32)*end;
                    nn::ngc::findRegexStateCopy((nn::ngc::RegexStateMapNode**)((s32)stack + 32), (nn::ngc::RegexNfaStateCopier*)stack, (nn::ngc::RegexNfaState**)((s32)stack + 0x14));
                    lastEnd = (nn::ngc::RegexNfaState*)field<s32>(field<s32>(stack, 0x20), 0xC);
                    if (field<s32>(stack, 0x8) != 0) {
                        s32 v20 = field<s32>(stack, 0x4);
                        while (v20 != (s32)stack) {
                            void* p5 = (void*)v20;
                            v20 = field<s32>(v20, 0x4);
                            ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p5, 1);
                        }
                        field<s32>(stack, 0x0) = (s32)stack;
                        field<s32>(stack, 0x4) = (s32)stack;
                        field<s32>(stack, 0x8) = 0;
                    }
                    copyCount++;
                    if (mToken->mValue > copyCount) continue;
                    goto L53;
                }
                v10 = (s32)stack;
                if (field<s32>(stack, 0x8) == 0) return cRegexParseResult_NoMemory;
                v15 = field<s32>(stack, 0x4);
                while (v15 != v10) {
                    void* p4 = (void*)v15;
                    v15 = field<s32>(v15, 0x4);
                    ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p4, 1);
                }
            L8E:;
                field<s32>(stack, 0x0) = v10;
                field<s32>(stack, 0x4) = v10;
                field<s32>(stack, 0x8) = 0;
                return cRegexParseResult_NoMemory;
            }
            v10 = (s32)stack;
            if (field<s32>(stack, 0x8) == 0) return cRegexParseResult_NoMemory;
            s32 v11 = field<s32>(stack, 0x4);
            if (v11 == v10) goto L8E;
            for (;;) {
                void* p = (void*)v11;
                v11 = field<s32>(v11, 0x4);
                ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p, 1);
                if (v11 == v10) goto L8E;
            }
        }
    L53:;
        *out = lastEnd;
        goto L55;
    }
    start2 = *start;
    transitionNode = start2->mFirstTransition;
    while ((s32)transitionNode != (s32)&start2->mLastTransition) {
        transitionNode->mPrev->mNext = transitionNode->mNext;
        transitionNode->mNext->mPrev = transitionNode->mPrev;
        transitionNode->mTransition.~RegexNfaTransition();
        start2->mPool->free(transitionNode, 2);
        transitionNode = start2->mFirstTransition;
    }
    nn::ngc::addRegexNfaTransition((nn::ngc::RegexNfaTransitionNode**)((s32)stack + 4), (nn::ngc::RegexNfaTransitionList*)&start2->mLastTransition);
    transition = field<s32>(stack, 0x4);
    if (transition != 0) {
        field<s32>(stack, 0x0) = (s32)*end;
        ((nn::ngc::RegexNfaTransition*)(transition + 8))->setEpsilon((nn::ngc::RegexNfaState**)stack);
        *out = *end;
        goto L55;
    }
    return cRegexParseResult_NoMemory;
L55:;
    mToken = mToken->mNext;
    return cRegexParseResult_Ok;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseChar(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start)
{
    nn::ngc::RegexNfaState* newState;
    nn::ngc::RegexNfaTransitionNode* node;
    nn::ngc::RegexNfaState* target;
    nn::ngc::RegexNfaState* variantTarget;
    nn::ngc::createRegexNfaState(&newState, this);
    if (newState) {
        const char16* variants = nn::ngc::findRegexCaseVariants(mToken->mValue);
        nn::ngc::addRegexNfaTransition(&node, (nn::ngc::RegexNfaTransitionList*)&(*start)->mLastTransition);
        s32 transition = (s32)node;
        if (transition != 0) {
            target = newState;
            ((nn::ngc::RegexNfaTransition*)(transition + 8))->setChar(&target, mToken->mValue);
            if (variants) {
                s32 variantIndex = 0;
                s32 v7 = variantIndex;
                do {
                    const char16* p2 = &variants[variantIndex];
                    if (p2[1] == 0) break;
                    nn::ngc::RegexNfaState* start2 = *start;
                    void* variantNode = start2->mPool->alloc(2);
                    if (!variantNode) {
                        variantNode = (void*)v7;
                    } else {
                        nn::ngc::RegexNfaTransition* regexNfaTransition = (nn::ngc::RegexNfaTransition*)((u8*)variantNode + 0x8);
                        if ((s32)((u8*)variantNode + 0x8) != 0) new (regexNfaTransition) nn::ngc::RegexNfaTransition();
                        field<s32>(variantNode, 0x0) = (s32)start2->mLastTransition;
                        field<s32>(variantNode, 0x4) = (s32)&start2->mLastTransition;
                        start2->mLastTransition = (nn::ngc::RegexNfaTransitionNode*)variantNode;
                        field<s32>(field<s32>(variantNode, 0x0), 0x4) = (s32)variantNode;
                    }
                    if (!variantNode) return cRegexParseResult_NoMemory;
                    variantTarget = newState;
                    ((nn::ngc::RegexNfaTransition*)((u8*)variantNode + 0x8))->setChar(&variantTarget, p2[1]);
                    variantIndex++;
                } while (variantIndex < 3);
            }
            *end = newState;
            mToken = mToken->mNext;
            return cRegexParseResult_Ok;
        }
    }
    return cRegexParseResult_NoMemory;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseGroup(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start)
{
    nn::ngc::RegexNfaState* groupStart;
    mToken = mToken->mNext;
    mGroupDepth++;
    groupStart = *start;
    RegexParseResult result = parseAlternatives(end, &groupStart);
    if (result == cRegexParseResult_Ok) {
        nn::ngc::RegexToken* token = mToken;
        if (token->mType != cRegexTokenType_GroupClose) {
            result = cRegexParseResult_UnmatchedGroup;
        } else {
            mGroupDepth--;
            mToken = token->mNext;
            result = cRegexParseResult_Ok;
        }
    }
    return result;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseNothingToRepeat()
{
    return cRegexParseResult_NothingToRepeat;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseAnchor(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start)
{
    nn::ngc::RegexNfaState* target;
    nn::ngc::RegexNfaState* newState;
    s32 node[2];
    nn::ngc::createRegexNfaState(&newState, this);
    if (newState) {
        nn::ngc::addRegexNfaTransition((nn::ngc::RegexNfaTransitionNode**)node, (nn::ngc::RegexNfaTransitionList*)&(*start)->mLastTransition);
        s32 transition = field<s32>(node, 0x0);
        if (transition != 0) {
            target = newState;
            ((nn::ngc::RegexNfaTransition*)(transition + 8))->setAnchor(&target, field<u8>(mToken, 0xA));
            *end = newState;
            mToken = mToken->mNext;
            return cRegexParseResult_Ok;
        }
    }
    return cRegexParseResult_NoMemory;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseNotCharClass(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start)
{
    nn::ngc::RegexNfaState* target;
    nn::ngc::RegexNfaState* newState;
    nn::ngc::RegexNfaTransitionNode* node;
    nn::ngc::createRegexNfaState(&newState, this);
    if (newState) {
        nn::ngc::addRegexNfaTransition(&node, (nn::ngc::RegexNfaTransitionList*)&(*start)->mLastTransition);
        s32 transition = (s32)node;
        if (transition != 0) {
            target = newState;
            ((nn::ngc::RegexNfaTransition*)(transition + 8))->setCharSet(&target, mPool);
            if (node->mTransition.mCharSet.addClass(field<u8>(mToken, 0xA)) && node->mTransition.mCharSet.invert()) {
                *end = newState;
                mToken = mToken->mNext;
                return cRegexParseResult_Ok;
            }
        }
    }
    return cRegexParseResult_NoMemory;
}

RegexParseResult nn::ngc::RegexNfaBuilder::parseCharClass(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start)
{
    nn::ngc::RegexNfaState* target;
    nn::ngc::RegexNfaState* newState;
    s32 node[2];
    nn::ngc::createRegexNfaState(&newState, this);
    if (newState) {
        nn::ngc::addRegexNfaTransition((nn::ngc::RegexNfaTransitionNode**)node, (nn::ngc::RegexNfaTransitionList*)&(*start)->mLastTransition);
        s32 transition = field<s32>(node, 0x0);
        if (transition != 0) {
            target = newState;
            ((nn::ngc::RegexNfaTransition*)(transition + 8))->setCharSet(&target, mPool);
            if (((nn::ngc::RegexCharSet*)(field<s32>(node, 0x0) + 16))->addClass(field<u8>(mToken, 0xA))) {
                *end = newState;
                mToken = mToken->mNext;
                return cRegexParseResult_Ok;
            }
        }
    }
    return cRegexParseResult_NoMemory;
}

RegexParseResult nn::ngc::RegexNfaBuilder::build(nn::ngc::RegexPool* pool, nn::ngc::RegexLexer* lexer)
{
    nn::ngc::RegexNfaState* start;
    RegexParseResult result;
    mToken = lexer->mFirstToken;
    mStatePool = pool;
    mPool = pool;
    void* startState = pool->alloc(2);
    if (!startState) {
        result = cRegexParseResult_NoMemory;
    } else {
        if ((s32)((u8*)startState + 0x8) != 0) {
            field<s32>(startState, 0x10) = 0;
            field<s32>(startState, 0x8) = (s32)((u8*)startState + 0x8);
            field<s32>(startState, 0x14) = 0;
            field<s32>(startState, 0xC) = (s32)((u8*)startState + 0x8);
        }
        field<s32>(startState, 0x0) = (s32)mLastState;
        field<s32>(startState, 0x4) = (s32)&mLastState;
        mLastState = (nn::ngc::RegexNfaState*)startState;
        field<s32>(field<s32>(startState, 0x0), 0x4) = (s32)startState;
        field<s32>(startState, 0x10) = (s32)mPool;
        start = (nn::ngc::RegexNfaState*)startState;
        result = parseAlternatives(&mAcceptState, &start);
        if (result == cRegexParseResult_Ok) {
            nn::ngc::RegexNfaState* stateToNumber = mFirstState;
            s32 i = 0;
            while ((s32)stateToNumber != (s32)&mLastState) {
                stateToNumber->mIndex = i;
                stateToNumber = stateToNumber->mNext;
                i++;
            }
            result = cRegexParseResult_Ok;
        }
    }
    return result;
}

nn::ngc::RegexNfaBuilder::RegexNfaBuilder()
{
    mToken = NULL;
    mLastState = (nn::ngc::RegexNfaState*)&mLastState;
    mStatePool = NULL;
    mFirstState = (nn::ngc::RegexNfaState*)&mLastState;
    mAcceptState = NULL;
    mPool = NULL;
    mGroupDepth = 0;
}

void nn::ngc::findOrCreateRegexDfaState(nn::ngc::RegexDfaStateNode** state, nn::ngc::RegexDfaBuilder* builder, u8* nfaStates)
{
    nn::ngc::RegexDfaStateNode* newState;
    nn::ngc::RegexDfaStateNode* dfaState = builder->mFirstState;
    if ((s32)dfaState != (s32)&builder->mLastState) {
        while (memcmp(dfaState->mState.mNfaStates, nfaStates, builder->mNfaStateCount) != 0) {
            dfaState = dfaState->mNext;
            if ((s32)dfaState == (s32)&builder->mLastState) break;
        }
    }
    if ((s32)dfaState == (s32)&builder->mLastState) {
        dfaState = (nn::ngc::RegexDfaStateNode*)builder->mStatePool->alloc(3);
        if (!dfaState) {
            dfaState = NULL;
        } else {
            nn::ngc::RegexDfaState* stateData = &dfaState->mState;
            if (&dfaState->mState) new (stateData) nn::ngc::RegexDfaState();
            dfaState->mPrev = builder->mLastState;
            dfaState->mNext = (nn::ngc::RegexDfaStateNode*)&builder->mLastState;
            builder->mLastState = dfaState;
            dfaState->mPrev->mNext = dfaState;
        }
        if (dfaState && dfaState->mState.initialize(builder->mPool, builder->mNfaStateCount, false)) {
            memcpy(dfaState->mState.mNfaStates, nfaStates, builder->mNfaStateCount);
            newState = dfaState;
            if (builder->collectTransitions(&newState)) goto L39;
        }
        *state = NULL;
        return;
    }
L39:;
    *state = dfaState;
}

void nn::ngc::RegexDfaBuilder::addEpsilonClosure(u8* nfaStates)
{
    s32 index;
L2:;
    for (;;) {
        u32 nfaStateCount = mNfaStateCount;
        s32 i = 0;
        if ((s32)nfaStateCount == 0) break;
        for (;;) {
            if (nfaStates[i] != 0) {
                nn::ngc::RegexNfaTransitionNode** transitions = &mNfaStates[i]->mLastTransition;
                nn::ngc::RegexNfaTransitionNode* node = transitions[1];
                if ((s32)node != (s32)transitions) {
                    for (;;) {
                        if (node->mTransition.mKind == cRegexTransitionKind_Epsilon) {
                            index = node->mTransition.mTarget->mIndex;
                            if (nfaStates[index] == 0) break;
                        }
                        node = node->mNext;
                        if ((s32)node == (s32)transitions) goto L1A;
                    }
                    nfaStates[index] = 1;
                    goto L2;
                }
            }
        L1A:;
            i++;
            if (nfaStateCount <= (u32)i) return;
        }
        nfaStates[index] = 1;
    }
}

bool nn::ngc::RegexDfaBuilder::buildCharSetTransitions(nn::ngc::RegexDfaStateNode** state)
{
    s32 stack[5];
    nn::ngc::RegexNfaTransitionNode* otherNode;
    s32 v13;
    s32 blockCount;
    void* nfaStates;
    u32 nfaStateCount;
    s32 v6;
    s32 v7;
    nn::ngc::RegexRange* firstRange;
    nn::ngc::RegexCharSet* sourceSet;
    nn::ngc::RegexDfaStateNode* state2 = *state;
    nn::ngc::RegexNfaTransitionNode* node = state2->mState.mFirstNfaTransition;
    if ((s32)node != (s32)&state2->mState.mLastNfaTransition) {
        for (;;) {
            if (node->mTransition.mKind == cRegexTransitionKind_CharSet) {
                blockCount = (s32)mNfaStateCount + 0xF >> 4;
                nfaStates = mPool->alloc(blockCount);
                if (nfaStates) {
                    nfaStateCount = mNfaStateCount;
                    if ((s32)nfaStateCount != 0) {
                        s32 clearPos = (s32)((u8*)nfaStates + -0x1);
                        if ((s32)(nfaStateCount & 1) != 0) {
                            field<u8>(clearPos, 0x1) = 0;
                            clearPos++;
                        }
                        u32 nfaStateCount2 = mNfaStateCount;
                        s32 clearCount = nfaStateCount2 >> 1;
                        if (clearCount != 0) {
                            do {
                                field<u8>(clearPos, 0x1) = 0;
                                clearCount--;
                                field<u8>(clearPos, 0x2) = 0;
                                clearPos += 2;
                            } while (clearCount != 0);
                        }
                    }
                    sourceSet = &node->mTransition.mCharSet;
                    field<u8>(nfaStates, node->mTransition.mTarget->mIndex) = 1;
                    field<s32>(stack, 0x0) = (s32)stack;
                    field<s32>(stack, 0x4) = (s32)stack;
                    field<s32>(stack, 0x8) = 0;
                    field<s32>(stack, 0x8) = (s32)node->mTransition.mCharSet.mPool;
                    firstRange = node->mTransition.mCharSet.mFirstRange;
                    if ((s32)firstRange != (s32)sourceSet) {
                        for (;;) {
                            void* p2 = ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->alloc(1);
                            if (!p2) break;
                            field<s32>(p2, 0x0) = field<s32>(stack, 0x0);
                            field<s32>(p2, 0x4) = (s32)stack;
                            field<s32>(stack, 0x0) = (s32)p2;
                            field<s32>(field<s32>(p2, 0x0), 0x4) = (s32)p2;
                            field<s32>(p2, 0x8) = field<s32>(firstRange, 0x8);
                            firstRange = firstRange->mNext;
                            if ((s32)firstRange == (s32)sourceSet) goto L4B;
                        }
                        v6 = 0;
                        v7 = (s32)stack;
                        if (field<s32>(stack, 0x8) == 0) return false;
                        s32 v8 = field<s32>(stack, 0x4);
                        if (v8 == v7) goto L65;
                        for (;;) {
                            void* p3 = (void*)v8;
                            v8 = field<s32>(v8, 0x4);
                            ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p3, 1);
                            if (v8 == v7) goto L65;
                        }
                    }
                L4B:;
                    otherNode = state2->mState.mFirstNfaTransition;
                    if ((s32)otherNode != (s32)&state2->mState.mLastNfaTransition) {
                        for (;;) {
                            if (otherNode != node && otherNode->mTransition.mKind == cRegexTransitionKind_CharSet && otherNode->mTransition.mCharSet.intersects((nn::ngc::RegexCharSet*)stack)) {
                                if (!((nn::ngc::RegexCharSet*)stack)->intersect(&otherNode->mTransition.mCharSet) || !otherNode->mTransition.mCharSet.subtract((nn::ngc::RegexCharSet*)stack)) break;
                                nn::ngc::RegexNfaTransitionNode* regexNfaTransitionNode = otherNode;
                                field<u8>(nfaStates, otherNode->mTransition.mTarget->mIndex) = 1;
                                if ((s32)otherNode->mTransition.mCharSet.mFirstRange == (s32)&otherNode->mTransition.mCharSet) {
                                    nn::ngc::RegexNfaTransitionNode* regexNfaTransitionNode2 = otherNode;
                                    otherNode = regexNfaTransitionNode->mNext;
                                    regexNfaTransitionNode->mPrev->mNext = otherNode;
                                    regexNfaTransitionNode2->mNext->mPrev = regexNfaTransitionNode->mPrev;
                                    regexNfaTransitionNode2->mTransition.~RegexNfaTransition();
                                    state2->mState.mNfaTransitionPool->free(regexNfaTransitionNode2, 2);
                                    goto LA8;
                                }
                            }
                            otherNode = otherNode->mNext;
                        LA8:;
                            if ((s32)otherNode == (s32)&state2->mState.mLastNfaTransition) goto LAA;
                        }
                        v13 = (s32)stack;
                        if (field<s32>(stack, 0x8) == 0) return false;
                        s32 v14 = field<s32>(stack, 0x4);
                        if (v14 == v13) goto LA2;
                        for (;;) {
                            void* p4 = (void*)v14;
                            v14 = field<s32>(v14, 0x4);
                            ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p4, 1);
                            if (v14 == v13) goto LA2;
                        }
                    }
                LAA:;
                    if (!node->mTransition.mCharSet.subtract((nn::ngc::RegexCharSet*)stack)) {
                        v13 = (s32)stack;
                        if (field<s32>(stack, 0x8) == 0) return false;
                        s32 v22 = field<s32>(stack, 0x4);
                        while (v22 != v13) {
                            void* p5 = (void*)v22;
                            v22 = field<s32>(v22, 0x4);
                            ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p5, 1);
                        }
                    } else {
                        addEpsilonClosure((u8*)nfaStates);
                        nn::ngc::findOrCreateRegexDfaState((nn::ngc::RegexDfaStateNode**)((s32)stack + 0xC), this, (u8*)nfaStates);
                        if (field<s32>(stack, 0xC) != 0) {
                            mPool->free(nfaStates, blockCount);
                            nn::ngc::RegexDfaStateNode* state3 = *state;
                            void* newNode = state3->mState.mTransitionPool->alloc(2);
                            if (!newNode) break;
                            if ((s32)((u8*)newNode + 0x8) != 0) new ((u8*)newNode + 0x8) nn::ngc::RegexDfaTransition();
                            field<s32>(newNode, 0x0) = (s32)state3->mState.mLastTransition;
                            field<s32>(newNode, 0x4) = (s32)&state3->mState;
                            state3->mState.mLastTransition = (nn::ngc::RegexDfaTransitionNode*)newNode;
                            field<s32>(field<s32>(newNode, 0x0), 0x4) = (s32)newNode;
                            field<s32>(stack, 0x10) = field<s32>(stack, 0xC);
                            ((nn::ngc::RegexDfaTransition*)((u8*)newNode + 0x8))->setCharSet((nn::ngc::RegexDfaStateNode**)((s32)stack + 16), mPool);
                            if (field<s32>(newNode, 0x18) != 0) {
                                s32 v38 = field<s32>(newNode, 0x14);
                                while (v38 != (s32)((u8*)newNode + 0x10)) {
                                    void* p9 = (void*)v38;
                                    v38 = field<s32>(v38, 0x4);
                                    ((nn::ngc::RegexPool*)field<s32>(newNode, 0x18))->free(p9, 1);
                                }
                                field<s32>(newNode, 0x18) = 0;
                                field<s32>(newNode, 0x10) = (s32)((u8*)newNode + 0x10);
                                field<s32>(newNode, 0x14) = (s32)((u8*)newNode + 0x10);
                            }
                            nn::ngc::RegexNfaTransitionNode* regexNfaTransitionNode3 = node;
                            field<s32>(newNode, 0x14) = field<s32>(stack, 0x4);
                            field<s32>(field<s32>(stack, 0x4), 0x0) = (s32)((u8*)newNode + 0x10);
                            field<s32>(newNode, 0x10) = field<s32>(stack, 0x0);
                            field<s32>(field<s32>(stack, 0x0), 0x4) = (s32)((u8*)newNode + 0x10);
                            s32 v41 = field<s32>(stack, 0x8);
                            field<s32>(stack, 0x4) = (s32)stack;
                            field<s32>(stack, 0x0) = (s32)stack;
                            field<s32>(newNode, 0x18) = v41;
                            if ((s32)node->mTransition.mCharSet.mFirstRange == (s32)&node->mTransition.mCharSet) {
                                nn::ngc::RegexNfaTransitionNode* next = regexNfaTransitionNode3->mNext;
                                regexNfaTransitionNode3->mPrev->mNext = next;
                                node->mNext->mPrev = regexNfaTransitionNode3->mPrev;
                                node->mTransition.~RegexNfaTransition();
                                state2->mState.mNfaTransitionPool->free(node, 2);
                                node = next;
                            }
                            if (field<s32>(stack, 0x8) == 0) goto LD;
                            s32 v46 = field<s32>(stack, 0x4);
                            while (v46 != (s32)stack) {
                                void* p10 = (void*)v46;
                                v46 = field<s32>(v46, 0x4);
                                ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p10, 1);
                            }
                            field<s32>(stack, 0x0) = (s32)stack;
                            field<s32>(stack, 0x8) = 0;
                            field<s32>(stack, 0x4) = (s32)stack;
                            goto LD;
                        }
                        v13 = (s32)stack;
                        if (field<s32>(stack, 0x8) == 0) return false;
                        s32 v27 = field<s32>(stack, 0x4);
                        while (v27 != v13) {
                            void* p6 = (void*)v27;
                            v27 = field<s32>(v27, 0x4);
                            ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p6, 1);
                        }
                    }
                LA2:;
                    field<s32>(stack, 0x0) = v13;
                    field<s32>(stack, 0x8) = 0;
                    field<s32>(stack, 0x4) = v13;
                    return false;
                L65:;
                    field<s32>(stack, 0x0) = v7;
                    field<s32>(stack, 0x4) = v7;
                    field<s32>(stack, 0x8) = v6;
                }
                return false;
            }
            node = node->mNext;
        LD:;
            if ((s32)node == (s32)&state2->mState.mLastNfaTransition) return true;
        }
        v6 = 0;
        v7 = (s32)stack;
        if (field<s32>(stack, 0x8) == 0) return false;
        s32 v33 = field<s32>(stack, 0x4);
        if (v33 == v7) goto L65;
        for (;;) {
            void* p8 = (void*)v33;
            v33 = field<s32>(v33, 0x4);
            ((nn::ngc::RegexPool*)field<s32>(stack, 0x8))->free(p8, 1);
            if (v33 == v7) goto L65;
        }
    }
    return true;
}

bool nn::ngc::RegexDfaBuilder::buildCharTransitions(nn::ngc::RegexDfaStateNode** state)
{
    nn::ngc::RegexDfaStateNode* dfaState;
    nn::ngc::RegexDfaStateNode* target;
    s32 isOk;
    nn::ngc::RegexDfaStateNode* state2 = *state;
    nn::ngc::RegexNfaTransitionNode* node = state2->mState.mFirstNfaTransition;
    if ((s32)node != (s32)&state2->mState.mLastNfaTransition) {
        for (;;) {
            if (node->mTransition.mKind != cRegexTransitionKind_Char) {
                node = node->mNext;
            } else {
                s32 blockCount = (s32)mNfaStateCount + 0xF >> 4;
                u16 character = node->mTransition.mValue;
                void* nfaStates = mPool->alloc(blockCount);
                if (!nfaStates) break;
                u32 nfaStateCount = mNfaStateCount;
                if ((s32)nfaStateCount != 0) {
                    s32 clearPos = (s32)((u8*)nfaStates + -0x1);
                    if ((s32)(nfaStateCount & 1) != 0) {
                        field<u8>(clearPos, 0x1) = 0;
                        clearPos++;
                    }
                    u32 nfaStateCount2 = mNfaStateCount;
                    s32 clearCount = nfaStateCount2 >> 1;
                    if (clearCount != 0) {
                        do {
                            field<u8>(clearPos, 0x1) = 0;
                            clearCount--;
                            field<u8>(clearPos, 0x2) = 0;
                            clearPos += 2;
                        } while (clearCount != 0);
                    }
                }
                field<u8>(nfaStates, node->mTransition.mTarget->mIndex) = 1;
                nn::ngc::RegexNfaTransitionNode* otherNode = state2->mState.mFirstNfaTransition;
                while ((s32)otherNode != (s32)&state2->mState.mLastNfaTransition) {
                    if (otherNode != node) {
                        RegexTransitionKind otherKind = otherNode->mTransition.mKind;
                        if (otherKind == cRegexTransitionKind_Char) {
                            if (otherNode->mTransition.mValue == character) {
                                nn::ngc::RegexNfaTransitionNode* regexNfaTransitionNode = otherNode;
                                field<u8>(nfaStates, otherNode->mTransition.mTarget->mIndex) = 1;
                                nn::ngc::RegexNfaTransitionNode* prev = otherNode->mPrev;
                                otherNode = otherNode->mNext;
                                prev->mNext = otherNode;
                                regexNfaTransitionNode->mNext->mPrev = regexNfaTransitionNode->mPrev;
                                regexNfaTransitionNode->mTransition.~RegexNfaTransition();
                                state2->mState.mNfaTransitionPool->free(regexNfaTransitionNode, 2);
                                goto L73;
                            }
                        } else if (otherKind == cRegexTransitionKind_CharSet && otherNode->mTransition.accepts(character)) {
                            isOk = otherNode->mTransition.mCharSet.remove(character);
                            if (isOk == 0) return isOk;
                            field<u8>(nfaStates, otherNode->mTransition.mTarget->mIndex) = 1;
                            if ((s32)otherNode->mTransition.mCharSet.mFirstRange == (s32)&otherNode->mTransition.mCharSet) {
                                nn::ngc::RegexNfaTransitionNode* next = otherNode->mNext;
                                otherNode->mPrev->mNext = next;
                                otherNode->mNext->mPrev = otherNode->mPrev;
                                otherNode->mTransition.~RegexNfaTransition();
                                state2->mState.mNfaTransitionPool->free(otherNode, 2);
                                otherNode = next;
                                goto L73;
                            }
                        }
                    }
                    otherNode = otherNode->mNext;
                L73:;
                }
                addEpsilonClosure((u8*)nfaStates);
                nn::ngc::findOrCreateRegexDfaState(&dfaState, this, (u8*)nfaStates);
                isOk = (s32)dfaState;
                if (isOk == 0) return isOk;
                mPool->free(nfaStates, blockCount);
                nn::ngc::RegexDfaStateNode* state3 = *state;
                void* newNode = state3->mState.mTransitionPool->alloc(2);
                if (!newNode) break;
                if ((s32)((u8*)newNode + 0x8) != 0) new ((u8*)newNode + 0x8) nn::ngc::RegexDfaTransition();
                field<s32>(newNode, 0x0) = (s32)state3->mState.mLastTransition;
                field<s32>(newNode, 0x4) = (s32)&state3->mState;
                state3->mState.mLastTransition = (nn::ngc::RegexDfaTransitionNode*)newNode;
                field<s32>(field<s32>(newNode, 0x0), 0x4) = (s32)newNode;
                target = dfaState;
                ((nn::ngc::RegexDfaTransition*)((u8*)newNode + 0x8))->setChar(&target, character);
                nn::ngc::RegexNfaTransitionNode* regexNfaTransitionNode2 = node;
                nn::ngc::RegexNfaTransitionNode* regexNfaTransitionNode3 = node;
                nn::ngc::RegexNfaTransitionNode* prev2 = node->mPrev;
                node = node->mNext;
                prev2->mNext = node;
                regexNfaTransitionNode3->mNext->mPrev = regexNfaTransitionNode2->mPrev;
                regexNfaTransitionNode3->mTransition.~RegexNfaTransition();
                state2->mState.mNfaTransitionPool->free(regexNfaTransitionNode3, 2);
            }
            if ((s32)node == (s32)&state2->mState.mLastNfaTransition) goto L10;
        }
        return false;
    }
L10:;
    isOk = 1;
    return isOk;
}

bool nn::ngc::RegexDfaBuilder::collectTransitions(nn::ngc::RegexDfaStateNode** state)
{
    s32 i = 0;
    if ((s32)mNfaStateCount != 0) {
        for (;;) {
            if ((*state)->mState.mNfaStates[i] != 0) {
                nn::ngc::RegexNfaState* nfaState = mNfaStates[i];
                nn::ngc::RegexNfaTransitionNode* node = nfaState->mFirstTransition;
                if ((s32)node != (s32)&nfaState->mLastTransition) {
                    for (;;) {
                        if (node->mTransition.mKind != cRegexTransitionKind_Epsilon) {
                            nn::ngc::RegexDfaStateNode* state2 = *state;
                            void* newNode = state2->mState.mNfaTransitionPool->alloc(2);
                            if (!newNode) break;
                            if ((s32)((u8*)newNode + 0x8) != 0) new ((u8*)newNode + 0x8) nn::ngc::RegexNfaTransition();
                            field<s32>(newNode, 0x0) = (s32)state2->mState.mLastNfaTransition;
                            field<s32>(newNode, 0x4) = (s32)&state2->mState.mLastNfaTransition;
                            state2->mState.mLastNfaTransition = (nn::ngc::RegexNfaTransitionNode*)newNode;
                            field<s32>(field<s32>(newNode, 0x0), 0x4) = (s32)newNode;
                            if (!((nn::ngc::RegexNfaTransition*)((u8*)newNode + 0x8))->copyFrom(&node->mTransition, mPool)) break;
                        }
                        node = node->mNext;
                        if ((s32)node == (s32)&nfaState->mLastTransition) goto L2E;
                    }
                    return false;
                }
            }
        L2E:;
            i++;
            if (mNfaStateCount <= (u32)i) return true;
        }
        return false;
    }
    return true;
}

bool nn::ngc::RegexDfaBuilder::buildAnchorTransitions(nn::ngc::RegexDfaStateNode** state)
{
    nn::ngc::RegexDfaStateNode* dfaState;
    nn::ngc::RegexDfaStateNode* b2c[2];
    s32 isOk;
    nn::ngc::RegexDfaStateNode* state2 = *state;
    b2c[1] = (nn::ngc::RegexDfaStateNode*)&state2->mState.mLastNfaTransition;
    nn::ngc::RegexNfaTransitionNode* node = state2->mState.mFirstNfaTransition;
    if ((s32)node != (s32)&state2->mState.mLastNfaTransition) {
        for (;;) {
            s32 blockCount = (s32)mNfaStateCount + 0xF >> 4;
            void* nfaStates = mPool->alloc(blockCount);
            if (!nfaStates) break;
            memcpy(nfaStates, (*state)->mState.mNfaStates, mNfaStateCount);
            field<u8>(nfaStates, node->mTransition.mTarget->mIndex) = 1;
            nn::ngc::RegexNfaTransitionNode* otherNode = state2->mState.mFirstNfaTransition;
            while ((s32)otherNode != (s32)&state2->mState.mLastNfaTransition) {
                if (otherNode == node || field<u8>(node, 0xE) != field<u8>(otherNode, 0xE)) {
                    otherNode = otherNode->mNext;
                } else {
                    field<u8>(nfaStates, otherNode->mTransition.mTarget->mIndex) = 1;
                    nn::ngc::RegexNfaTransitionNode* next = otherNode->mNext;
                    otherNode->mPrev->mNext = next;
                    otherNode->mNext->mPrev = otherNode->mPrev;
                    otherNode->mTransition.~RegexNfaTransition();
                    state2->mState.mNfaTransitionPool->free(otherNode, 2);
                    otherNode = next;
                }
            }
            addEpsilonClosure((u8*)nfaStates);
            if (memcmp(nfaStates, (*state)->mState.mNfaStates, mNfaStateCount) != 0) {
                nn::ngc::findOrCreateRegexDfaState(&dfaState, this, (u8*)nfaStates);
                isOk = (s32)dfaState;
                if (isOk == 0) return isOk;
                nn::ngc::RegexDfaStateNode* state3 = *state;
                void* newNode = state3->mState.mTransitionPool->alloc(2);
                if (!newNode) break;
                if ((s32)((u8*)newNode + 0x8) != 0) new ((u8*)newNode + 0x8) nn::ngc::RegexDfaTransition();
                field<s32>(newNode, 0x0) = (s32)state3->mState.mLastTransition;
                field<s32>(newNode, 0x4) = (s32)&state3->mState;
                state3->mState.mLastTransition = (nn::ngc::RegexDfaTransitionNode*)newNode;
                field<s32>(field<s32>(newNode, 0x0), 0x4) = (s32)newNode;
                b2c[0] = dfaState;
                ((nn::ngc::RegexDfaTransition*)((u8*)newNode + 0x8))->setAnchor((nn::ngc::RegexDfaStateNode**)b2c, field<u8>(node, 0xE));
            }
            mPool->free(nfaStates, blockCount);
            nn::ngc::RegexNfaTransitionNode* regexNfaTransitionNode = node;
            nn::ngc::RegexNfaTransitionNode* prev = node->mPrev;
            node = node->mNext;
            prev->mNext = node;
            regexNfaTransitionNode->mNext->mPrev = regexNfaTransitionNode->mPrev;
            regexNfaTransitionNode->mTransition.~RegexNfaTransition();
            state2->mState.mNfaTransitionPool->free(regexNfaTransitionNode, 2);
            if ((s32)node == (s32)b2c[1]) goto L73;
        }
        return false;
    }
L73:;
    isOk = 1;
    return isOk;
}

bool nn::ngc::RegexDfaBuilder::build(nn::ngc::RegexPool* pool, nn::ngc::RegexNfaState** states, nn::ngc::RegexNfaState** acceptState)
{
    nn::ngc::RegexDfaStateNode* currentState;
    nn::ngc::RegexDfaStateNode* startState;
    mPool = pool;
    nn::ngc::RegexNfaState* countedState = states[1];
    s32 stateCount = 0;
    while ((s32)countedState != (s32)states) {
        countedState = countedState->mNext;
        stateCount++;
    }
    mNfaStateCount = stateCount;
    void* stateTable = pool->alloc((u32)((stateCount << 2) + 0xF) >> 4);
    mNfaStates = (nn::ngc::RegexNfaState**)stateTable;
    if (stateTable) {
        nn::ngc::RegexNfaState* tableState = states[1];
        s32 index = 0;
        while ((s32)tableState != (s32)states) {
            nn::ngc::RegexNfaState** p2 = &mNfaStates[index];
            index++;
            *p2 = tableState;
            tableState = tableState->mNext;
        }
        nn::ngc::RegexPool* pool2 = mPool;
        mStatePool = pool2;
        void* firstDfaState = pool2->alloc(3);
        if (firstDfaState) {
            if ((s32)((u8*)firstDfaState + 0x8) != 0) new ((u8*)firstDfaState + 0x8) nn::ngc::RegexDfaState();
            field<s32>(firstDfaState, 0x0) = (s32)mLastState;
            field<s32>(firstDfaState, 0x4) = (s32)&mLastState;
            mLastState = (nn::ngc::RegexDfaStateNode*)firstDfaState;
            field<s32>(field<s32>(firstDfaState, 0x0), 0x4) = (s32)firstDfaState;
            if (((nn::ngc::RegexDfaState*)((u8*)firstDfaState + 0x8))->initialize(mPool, mNfaStateCount, true)) {
                field<u8>(field<s32>(firstDfaState, 0x24), 0x0) = 1;
                addEpsilonClosure((u8*)field<s32>(firstDfaState, 0x24));
                startState = (nn::ngc::RegexDfaStateNode*)firstDfaState;
                stateTable = (void*)collectTransitions(&startState);
                if (!stateTable) return (s32)stateTable;
                nn::ngc::RegexDfaStateNode* dfaState = mFirstState;
                while ((s32)dfaState != (s32)&mLastState) {
                    if ((s32)dfaState->mState.mFirstNfaTransition != (s32)&dfaState->mState.mLastNfaTransition) {
                        currentState = dfaState;
                        if (!buildCharTransitions(&currentState)) goto L8A;
                        if ((s32)dfaState->mState.mFirstNfaTransition != (s32)&dfaState->mState.mLastNfaTransition) {
                            currentState = dfaState;
                            if (!buildCharSetTransitions(&currentState)) goto L8A;
                            if ((s32)dfaState->mState.mFirstNfaTransition != (s32)&dfaState->mState.mLastNfaTransition) {
                                currentState = dfaState;
                                if (!buildAnchorTransitions(&currentState)) goto L8A;
                            }
                        }
                    }
                    dfaState = dfaState->mNext;
                }
                nn::ngc::RegexDfaStateNode* checkedState = mFirstState;
                nn::ngc::RegexDfaStateNode* next = checkedState;
                if ((s32)checkedState != (s32)&mLastState) {
                    do {
                        next = next->mNext;
                    } while ((s32)next != (s32)&mLastState);
                }
                nn::ngc::RegexNfaState* acceptState2 = *acceptState;
                while ((s32)checkedState != (s32)&mLastState) {
                    u32 nfaStateCount = mNfaStateCount;
                    s32 isAccepting = 0;
                    s32 stateIndex = isAccepting;
                    if ((s32)nfaStateCount != 0) {
                        u8* nfaStates = checkedState->mState.mNfaStates;
                        while (nfaStates[stateIndex] == 0 || mNfaStates[stateIndex] != acceptState2) {
                            stateIndex++;
                            if (nfaStateCount <= (u32)stateIndex) goto L90;
                        }
                        isAccepting = 1;
                    }
                L90:;
                    checkedState->mState.mIsAccepting = isAccepting;
                    checkedState = checkedState->mNext;
                }
                return true;
            }
        }
    L8A:;
        stateTable = NULL;
    }
    return (s32)stateTable;
}

nn::ngc::RegexDfaBuilder::RegexDfaBuilder()
{
    mPool = NULL;
    mLastState = (nn::ngc::RegexDfaStateNode*)&mLastState;
    mStatePool = NULL;
    mFirstState = (nn::ngc::RegexDfaStateNode*)&mLastState;
    mNfaStateCount = 0;
    mNfaStates = NULL;
}

bool nn::ngc::RegexCharSet::subtract(nn::ngc::RegexCharSet* other)
{
    s32 range = (s32)mFirstRange;
    nn::ngc::RegexRange* otherRange = other->mFirstRange;
    for (;;) {
        if ((u32)range == (u32)(s32)this || (s32)otherRange == (s32)other) {
            range = 1;
            break;
        }
        u16 first = field<u16>(range, 0x8);
        u16 otherFirst = otherRange->mFirst;
        u16 last = field<u16>(range, 0xA);
        u16 otherLast = otherRange->mLast;
        if (first != otherFirst) {
            if (first > otherFirst) {
                if (first <= otherLast) {
                    if (otherLast >= last) goto L13;
                    field<u16>(range, 0x8) = otherLast + 1;
                    continue;
                }
            } else {
                if (last < otherFirst) {
                    range = field<s32>(range, 0x4);
                    continue;
                }
                field<u16>(range, 0xA) = otherFirst - 1;
                if (last <= otherLast) {
                    range = field<s32>(range, 0x4);
                    continue;
                }
                s32 nextRange = field<s32>(range, 0x4);
                range = (s32)mPool->alloc(1);
                if (range == 0) {
                    range = 0;
                } else {
                    field<s32>(range, 0x0) = field<s32>(nextRange, 0x0);
                    field<s32>(range, 0x4) = nextRange;
                    field<s32>(nextRange, 0x0) = range;
                    field<s32>(field<s32>(range, 0x0), 0x4) = range;
                }
                if (range == 0) break;
                field<u16>(range, 0x8) = otherLast + 1;
                field<u16>(range, 0xA) = last;
            }
        } else {
            if (last <= otherLast) goto L13;
            field<u16>(range, 0x8) = otherLast + 1;
        }
        otherRange = otherRange->mNext;
        continue;
    L13:;
        s32 followingRange = field<s32>(range, 0x4);
        field<s32>(field<s32>(range, 0x0), 0x4) = followingRange;
        field<s32>(field<s32>(range, 0x4), 0x0) = field<s32>(range, 0x0);
        mPool->free((void*)range, 1);
        range = followingRange;
    }
    return range;
}

bool nn::ngc::RegexCharSet::remove(s32 character)
{
    s32 newRange;
    u16 first;
    u16 last;
    nn::ngc::RegexRange* foundRange;
    nn::ngc::RegexRange* range = mFirstRange;
    if ((s32)range != (s32)this) {
        for (;;) {
            first = range->mFirst;
            last = range->mLast;
            foundRange = range;
            if (first == character) break;
            if (last == character) {
                foundRange->mLast = last - 1;
                goto L39;
            }
            if (first <= (u32)character && (u32)character <= last) {
                foundRange->mLast = character - 1;
                nn::ngc::RegexRange* next = foundRange->mNext;
                newRange = (s32)mPool->alloc(1);
                if (newRange == 0) return newRange;
                field<s32>(newRange, 0x0) = (s32)next->mPrev;
                field<s32>(newRange, 0x4) = (s32)next;
                next->mPrev = (nn::ngc::RegexRange*)newRange;
                field<s32>(field<s32>(newRange, 0x0), 0x4) = newRange;
                field<u16>(newRange, 0x8) = character + 1;
                field<u16>(newRange, 0xA) = last;
                goto L39;
            }
            range = range->mNext;
            if ((s32)range == (s32)this) goto L39;
        }
        if (last != character) {
            foundRange->mFirst = first + 1;
        } else {
            foundRange->mPrev->mNext = foundRange->mNext;
            range->mNext->mPrev = foundRange->mPrev;
            mPool->free(range, 1);
        }
    }
L39:;
    newRange = 1;
    return newRange;
}

bool nn::ngc::RegexCharSet::addRange(u16 first, u16 last)
{
    nn::ngc::RegexRange* current;
    s32 newRange;
    s32 isMerged = 0;
    nn::ngc::RegexRange* range = mFirstRange;
    s32 v2 = isMerged;
    if ((s32)range != (s32)this) {
        for (;;) {
            u16 rangeFirst = range->mFirst;
            u16 rangeLast = range->mLast;
            current = range;
            if (rangeFirst <= first && last <= rangeLast) goto L3E;
            if (first > rangeFirst || rangeLast > last) {
                if ((rangeFirst > first || first > rangeLast) && (rangeLast == 0xFFFF || rangeLast + 1 != first)) {
                    if ((rangeFirst <= last && last <= rangeLast) || (last != 0xFFFF && last + 1 == rangeFirst)) {
                        if (isMerged == 0) {
                            current->mFirst = first;
                            goto L3E;
                        }
                        nn::ngc::RegexRange* next2 = current->mNext;
                        current->mPrev->mNext = next2;
                        range->mNext->mPrev = current->mPrev;
                        mPool->free(range, 1);
                        next2->mPrev->mLast = rangeLast;
                        goto L3E;
                    }
                    if (last < rangeFirst) break;
                } else {
                    isMerged = 1;
                    current->mLast = last;
                }
                range = range->mNext;
            } else {
                nn::ngc::RegexRange* next = current->mNext;
                current->mPrev->mNext = next;
                range->mNext->mPrev = current->mPrev;
                mPool->free(range, 1);
                range = next;
            }
            if ((s32)range == (s32)this) {
                if (isMerged != 0) goto L3E;
                goto L58;
            }
        }
        if (isMerged != 0) goto L3E;
        newRange = (s32)mPool->alloc(1);
        if (newRange == 0) {
            newRange = v2;
        } else {
            field<s32>(newRange, 0x0) = (s32)current->mPrev;
            field<s32>(newRange, 0x4) = (s32)current;
            current->mPrev = (nn::ngc::RegexRange*)newRange;
            field<s32>(field<s32>(newRange, 0x0), 0x4) = newRange;
        }
        if (newRange == 0) return newRange;
        goto L65;
    }
L58:;
    newRange = (s32)mPool->alloc(1);
    if (newRange == 0) {
        newRange = v2;
    } else {
        field<s32>(newRange, 0x0) = (s32)mLastRange;
        field<s32>(newRange, 0x4) = (s32)this;
        mLastRange = (nn::ngc::RegexRange*)newRange;
        field<s32>(field<s32>(newRange, 0x0), 0x4) = newRange;
    }
    if (newRange == 0) return newRange;
L65:;
    field<u16>(newRange, 0x8) = first;
    field<u16>(newRange, 0xA) = last;
L3E:;
    newRange = 1;
    return newRange;
}

bool nn::ngc::RegexCharSet::add(nn::ngc::RegexCharSet* other)
{
    bool isOk;
    nn::ngc::RegexRange* range = other->mFirstRange;
    while ((s32)range != (s32)other) {
        isOk = addRange(range->mFirst, range->mLast);
        if (!isOk) return isOk;
        range = range->mNext;
    }
    isOk = true;
    return isOk;
}

bool nn::ngc::RegexCharSet::invert()
{
    s32 inverted[3];
    s32 fullRange;
    s32 v19;
    s32 v20;
    void* p6;
    s32 v4;
    s32 v5;
    void* p2;
    void* gap;
    s32 gapLast;
    u16 last;
    nn::ngc::RegexRange* range;
    s32 v10;
    void* p3;
    s32 v14;
    void* p5;
    nn::ngc::RegexRange* next;
    s32 rangeCount;
    u16 first;
    nn::ngc::RegexRange* nextRange;
    void* lastGap;
    nn::ngc::RegexRange* firstRange3;
    nn::ngc::RegexRange* regexRange;
L0_0:;
    nn::ngc::RegexRange* firstRange = mFirstRange;
    if ((s32)firstRange != (s32)this) goto L7_1;
    goto LA;
L7_1:;
    rangeCount = 0;
    next = firstRange;
L17:;
    next = next->mNext;
    rangeCount++;
    if ((s32)next != (s32)this) goto L17;
L1C:;
    if (rangeCount == 1 && firstRange->mFirst == 0 && firstRange->mLast == 0) goto L87;
    goto L24;
L87:;
    firstRange->mPrev->mNext = firstRange->mNext;
    firstRange->mNext->mPrev = firstRange->mPrev;
    mPool->free(firstRange, 1);
    goto L84;
L24:;
    field<s32>(inverted, 0x0) = (s32)inverted;
    field<s32>(inverted, 0x4) = (s32)inverted;
    field<s32>(inverted, 0x8) = 0;
    field<s32>(inverted, 0x8) = (s32)mPool;
    range = mFirstRange;
    if (range->mFirst == 0) goto L3E;
L2E:;
    gap = ((nn::ngc::RegexPool*)field<s32>(inverted, 0x8))->alloc(1);
    if (!gap) goto L91;
    goto L35;
L91:;
    v4 = (s32)inverted;
    if (field<s32>(inverted, 0x8) == 0) goto LD7;
L95:;
    v5 = field<s32>(inverted, 0x4);
    if (v5 == v4) goto LA0;
L98:;
    p2 = (void*)v5;
    v5 = field<s32>(v5, 0x4);
    ((nn::ngc::RegexPool*)field<s32>(inverted, 0x8))->free(p2, 1);
    if (v5 != v4) goto L98;
    goto LA0;
L35:;
    field<s32>(gap, 0x0) = field<s32>(inverted, 0x0);
    field<s32>(gap, 0x4) = (s32)inverted;
    field<s32>(inverted, 0x0) = (s32)gap;
    field<s32>(field<s32>(gap, 0x0), 0x4) = (s32)gap;
    first = range->mFirst;
    field<u16>(gap, 0x8) = 0;
    gapLast = first - 1;
L3D:;
    field<u16>(gap, 0xA) = gapLast;
L3E:;
    nextRange = range->mNext;
    if ((s32)nextRange != (s32)this) goto LA4;
    goto L41;
LA4:;
    gap = ((nn::ngc::RegexPool*)field<s32>(inverted, 0x8))->alloc(1);
    if (!gap) goto LB7;
    goto LAB;
LB7:;
    v4 = (s32)inverted;
    if (field<s32>(inverted, 0x8) == 0) goto LD7;
LBB:;
    v10 = field<s32>(inverted, 0x4);
    if (v10 == v4) goto LA0;
LBE:;
    p3 = (void*)v10;
    v10 = field<s32>(v10, 0x4);
    ((nn::ngc::RegexPool*)field<s32>(inverted, 0x8))->free(p3, 1);
    if (v10 != v4) goto LBE;
    goto LA0;
LAB:;
    field<s32>(gap, 0x0) = field<s32>(inverted, 0x0);
    field<s32>(gap, 0x4) = (s32)inverted;
    field<s32>(inverted, 0x0) = (s32)gap;
    field<s32>(field<s32>(gap, 0x0), 0x4) = (s32)gap;
    last = range->mLast;
    range = nextRange;
    gapLast = nextRange->mFirst - 1;
    field<u16>(gap, 0x8) = last + 1;
    goto L3D;
L41:;
    if (range->mLast == 0xFFFF) goto L54;
L44:;
    lastGap = ((nn::ngc::RegexPool*)field<s32>(inverted, 0x8))->alloc(1);
    if (!lastGap) goto LC7;
    goto L4B;
LC7:;
    v4 = (s32)inverted;
    if (field<s32>(inverted, 0x8) == 0) goto LD7;
LCB:;
    v14 = field<s32>(inverted, 0x4);
    if (v14 == v4) goto LA0;
LCE:;
    p5 = (void*)v14;
    v14 = field<s32>(v14, 0x4);
    ((nn::ngc::RegexPool*)field<s32>(inverted, 0x8))->free(p5, 1);
    if (v14 != v4) goto LCE;
LA0:;
    field<s32>(inverted, 0x0) = v4;
    field<s32>(inverted, 0x4) = v4;
    field<s32>(inverted, 0x8) = 0;
LD7:;
    return false;
L4B:;
    field<s32>(lastGap, 0x0) = field<s32>(inverted, 0x0);
    field<s32>(lastGap, 0x4) = (s32)inverted;
    field<s32>(inverted, 0x0) = (s32)lastGap;
    field<s32>(field<s32>(lastGap, 0x0), 0x4) = (s32)lastGap;
    field<u16>(lastGap, 0x8) = range->mLast + 1;
    field<u16>(lastGap, 0xA) = 0xFFFF;
L54:;
    if (!mPool) goto L66;
L58:;
    firstRange3 = mFirstRange;
    if ((s32)firstRange3 == (s32)this) goto L63;
L5B:;
    regexRange = firstRange3;
    firstRange3 = firstRange3->mNext;
    mPool->free(regexRange, 1);
    if ((s32)firstRange3 != (s32)this) goto L5B;
L63:;
    mPool = NULL;
    mLastRange = (nn::ngc::RegexRange*)this;
    mFirstRange = (nn::ngc::RegexRange*)this;
L66:;
    mFirstRange = (nn::ngc::RegexRange*)field<s32>(inverted, 0x4);
    field<s32>(field<s32>(inverted, 0x4), 0x0) = (s32)this;
    mLastRange = (nn::ngc::RegexRange*)field<s32>(inverted, 0x0);
    field<s32>(field<s32>(inverted, 0x0), 0x4) = (s32)this;
    v19 = field<s32>(inverted, 0x8);
    field<s32>(inverted, 0x4) = (s32)inverted;
    field<s32>(inverted, 0x0) = (s32)inverted;
    mPool = (nn::ngc::RegexPool*)v19;
    if (field<s32>(inverted, 0x8) == 0) goto L84;
L76:;
    v20 = field<s32>(inverted, 0x4);
    if (v20 == (s32)inverted) goto L81;
L79:;
    p6 = (void*)v20;
    v20 = field<s32>(v20, 0x4);
    ((nn::ngc::RegexPool*)field<s32>(inverted, 0x8))->free(p6, 1);
    if (v20 != (s32)inverted) goto L79;
L81:;
    field<s32>(inverted, 0x0) = (s32)inverted;
    field<s32>(inverted, 0x4) = (s32)inverted;
    field<s32>(inverted, 0x8) = 0;
    goto L84;
LA:;
    fullRange = (s32)mPool->alloc(1);
    if (fullRange == 0) goto L85;
LF:;
    field<s32>(fullRange, 0x0) = (s32)mLastRange;
    field<s32>(fullRange, 0x4) = (s32)this;
    mLastRange = (nn::ngc::RegexRange*)fullRange;
    field<s32>(field<s32>(fullRange, 0x0), 0x4) = fullRange;
    field<u16>(fullRange, 0x8) = 0;
    field<u16>(fullRange, 0xA) = 0xFFFF;
L84:;
    fullRange = 1;
L85:;
    return fullRange;
}

bool nn::ngc::RegexCharSet::intersect(nn::ngc::RegexCharSet* other)
{
    s32 v13;
    s32 range = (s32)mFirstRange;
    nn::ngc::RegexRange* otherRange = other->mFirstRange;
    for (;;) {
        if ((u32)range != (u32)(s32)this) {
            if ((s32)otherRange != (s32)other) {
                u16 first = field<u16>(range, 0x8);
                u16 otherFirst = otherRange->mFirst;
                u16 last = field<u16>(range, 0xA);
                u16 otherLast = otherRange->mLast;
                if (first != otherFirst) {
                    if (first >= otherFirst) {
                        if (otherLast < first) goto L36;
                        if (otherLast >= last) goto L22;
                        field<u16>(range, 0xA) = otherLast;
                        s32 v3 = field<s32>(range, 0x4);
                        range = (s32)mPool->alloc(1);
                        if (range == 0) {
                            range = 0;
                        } else {
                            field<s32>(range, 0x0) = field<s32>(v3, 0x0);
                            field<s32>(range, 0x4) = v3;
                            field<s32>(v3, 0x0) = range;
                            field<s32>(field<s32>(range, 0x0), 0x4) = range;
                        }
                        if (range == 0) return range;
                    } else {
                        if (last < otherFirst) {
                            s32 v8 = field<s32>(range, 0x4);
                            field<s32>(field<s32>(range, 0x0), 0x4) = v8;
                            field<s32>(field<s32>(range, 0x4), 0x0) = field<s32>(range, 0x0);
                            mPool->free((void*)range, 1);
                            range = v8;
                            continue;
                        }
                        s32 v5 = range + 8;
                        field<u16>(range, 0x8) = otherFirst;
                        if (last <= otherLast) {
                            range = field<s32>(range, 0x4);
                            continue;
                        }
                        field<u16>(v5, 0x2) = otherLast;
                        s32 v6 = field<s32>(range, 0x4);
                        range = (s32)mPool->alloc(1);
                        if (range == 0) {
                            range = 0;
                        } else {
                            field<s32>(range, 0x0) = field<s32>(v6, 0x0);
                            field<s32>(range, 0x4) = v6;
                            field<s32>(v6, 0x0) = range;
                            field<s32>(field<s32>(range, 0x0), 0x4) = range;
                        }
                        if (range == 0) break;
                    }
                    field<u16>(range, 0x8) = otherLast + 1;
                    field<u16>(range, 0xA) = last;
                    otherRange = otherRange->mNext;
                    continue;
                }
                if (last == otherLast) {
                    range = field<s32>(range, 0x4);
                } else {
                    if (last < otherLast) goto L22;
                    field<u16>(range, 0xA) = otherLast;
                    s32 v11 = field<s32>(range, 0x4);
                    range = (s32)mPool->alloc(1);
                    if (range == 0) {
                        range = 0;
                    } else {
                        field<s32>(range, 0x0) = field<s32>(v11, 0x0);
                        field<s32>(range, 0x4) = v11;
                        field<s32>(v11, 0x0) = range;
                        field<s32>(field<s32>(range, 0x0), 0x4) = range;
                    }
                    if (range == 0) break;
                    field<u16>(range, 0x8) = otherLast + 1;
                    field<u16>(range, 0xA) = last;
                }
            L36:;
                otherRange = otherRange->mNext;
                continue;
            L22:;
                range = field<s32>(range, 0x4);
                continue;
            }
            do {
                v13 = field<s32>(range, 0x4);
                field<s32>(field<s32>(range, 0x0), 0x4) = v13;
                field<s32>(field<s32>(range, 0x4), 0x0) = field<s32>(range, 0x0);
                mPool->free((void*)range, 1);
                range = v13;
            } while ((u32)v13 != (u32)(s32)this);
        }
        range = 1;
        break;
    }
    return range;
}

void nn::ngc::findRegexStateCopy(nn::ngc::RegexStateMapNode** node, nn::ngc::RegexNfaStateCopier* copier, nn::ngc::RegexNfaState** original)
{
    *node = NULL;
    nn::ngc::RegexStateMapNode* current = copier->mFirstNode;
    *node = current;
    if ((s32)current == (s32)copier) return;
    do {
        nn::ngc::RegexStateMapNode* regexStateMapNode = current;
        if (current->mOriginal == *original) break;
        current = regexStateMapNode->mNext;
        *node = current;
    } while ((s32)current != (s32)copier);
}

nn::ngc::RegexNfaStateCopier::RegexNfaStateCopier(nn::ngc::RegexNfaState** states, nn::ngc::RegexPool* pool)
{
    mPool = NULL;
    mLastNode = (nn::ngc::RegexStateMapNode*)this;
    mStates = states;
    mTransitionPool = pool;
    mFirstNode = (nn::ngc::RegexStateMapNode*)this;
    mPool = pool;
}

bool nn::ngc::RegexCharSet::addClass(s32 charClass)
{
    bool isOk;
    s32* span = &sRegexClassRangeSpans[charClass][0];
    s32 firstIndex = *span;
    s32 index = span[1] + firstIndex - 1;
    if (firstIndex <= index) {
        do {
            u16* range = &sRegexClassRanges[index][0];
            isOk = addRange(*range, range[1]);
            if (!isOk) return isOk;
            index--;
        } while (*span <= index);
    }
    isOk = true;
    return isOk;
}

s32 nn::ngc::findRegexCharClass(const char16* text, s32 length, s32* nameLength)
{
    for (s32 i = 0; i < 0x84; i++) {
        s32* entry = &sRegexClassNames[i][0];
        s32 name = *entry;
        if (name != 0) {
            s32 entryLength = entry[1];
            if ((u32)entryLength <= (u32)length && wcsncmp(text, (const char16*)name, entryLength) == 0) {
                *nameLength = entry[1];
                return (u8)i;
            }
        }
    }
    return 0x85;
}

void nn::ngc::RegexPool::free(void* block, s32 blockCount)
{
    u8* used = mUsed;
    s32 index = (u32)(s32)((u8*)block + -(s32)mBlocks) >> 4;
    s32 endIndex = blockCount + index;
    while ((u32)endIndex > (u32)index) {
        used[index] = 0;
        index++;
    }
}

void* nn::ngc::RegexPool::alloc(s32 blockCount)
{
    s32 i;
    u32 markIndex;
    s32 markEnd;
    u8* blocks;
    u8* p;
    s32 j;
    s32 secondMark;
    s32 secondEnd;
    u8* blocks2;
    u32 index = mNext;
    u8* used = mUsed;
    if (index < 0xA40) {
        for (;;) {
            i = 0;
            if (index < 0xA40) {
                for (;;) {
                    if (used[index + i] != 0) goto L25;
                    i++;
                    if (i == blockCount) break;
                    if (index + i >= 0xA40) goto L25;
                }
                markIndex = index;
                markEnd = index + blockCount;
                if ((u32)markEnd > markIndex) {
                L17:;
                    do {
                        used[markIndex] = 1;
                        markIndex = (s32)markIndex + 1;
                    } while ((u32)markEnd > markIndex);
                }
                blocks = mBlocks;
                mNext = markEnd;
                p = &blocks[index * 16];
                if (!&blocks[index * 16]) goto L29;
                return p;
            }
        L25:;
            index = (s32)(index + i) + 1;
            if (index >= 0xA40) goto L29;
        }
        markIndex = index;
        markEnd = index + blockCount;
        if ((u32)markEnd > markIndex) goto L17;
        blocks = mBlocks;
        mNext = markEnd;
        p = &blocks[index * 16];
        if (&blocks[index * 16]) return p;
    }
L29:;
    u32 limit = mNext;
    u8* usedAgain = mUsed;
    s32 secondIndex = 0;
    if ((s32)limit != 0) {
        for (;;) {
            j = 0;
            if ((u32)secondIndex < limit) {
                for (;;) {
                    if (usedAgain[secondIndex + j] != 0) goto L49;
                    j++;
                    if (j == blockCount) break;
                    if ((u32)(secondIndex + j) >= limit) goto L49;
                }
                secondMark = secondIndex;
                secondEnd = blockCount + secondIndex;
                if ((u32)secondEnd > (u32)secondMark) {
                L3D:;
                    do {
                        usedAgain[secondMark] = 1;
                        secondMark++;
                    } while ((u32)secondEnd > (u32)secondMark);
                }
                blocks2 = mBlocks;
                mNext = secondEnd;
                return &blocks2[secondIndex * 16];
            }
        L49:;
            secondIndex = secondIndex + j + 1;
            if ((u32)secondIndex >= limit) return NULL;
        }
        secondMark = secondIndex;
        secondEnd = blockCount + secondIndex;
        if ((u32)secondEnd > (u32)secondMark) goto L3D;
        blocks2 = mBlocks;
        mNext = secondEnd;
        return &blocks2[secondIndex * 16];
    }
    return NULL;
}

nn::ngc::RegexPool::RegexPool()
{
    mUsed = NULL;
    mBlocks = NULL;
    mNext = 0;
}

s32 countNumbers(const char16* text)
{
    const char16* start = text;
    if (!start) text = (const char16*)-1;
    if (start) {
        char16 character = *text;
        s32 count = 0;
        while (character != 0) {
            s32 code = (u16)character;
            if ((u32)(code - 0x30) <= 9 || (u32)(code - 0xFF10) <= 9 || (u32)(code - 0x2070) <= 9 || (u32)(code - 0x2080) <= 9 || (u32)(code - 0x2160) <= 0xB || (u32)(code - 0x2170) <= 0xB || (u32)(code - 0x2460) <= 0x13 || (u32)(code - 0x2474) <= 0x13 || (u32)(code - 0x2488) <= 0x13 || (u32)(code - 0x2776) <= 9 || (u32)(code - 0x2780) <= 9 || (u32)(code - 0x278A) <= 9 || code == 0xB2 || code == 0xB3 || code == 0xB9 || code == 0x24EA || code == (0x24EA | 0x24EA >> 3)) count++;
            character = text[1];
            text = &text[1];
        }
        text = (const char16*)count;
    }
    return (s32)text;
}

void nn::ngc::ProfanityFilter::checkWithPattern(u32* results, const char16* pattern, s32 length, const char16**words, u32 count)
{
    nn::ngc::RegexNfaState* acceptState;
    nn::ngc::RegexPool pool;
    pool.initialize(mRegexWork);
    void* lexer = pool.alloc(2);
    if (lexer) new (lexer) nn::ngc::RegexLexer();
    void* simpleMatcher = pool.alloc(1);
    if (simpleMatcher) new (simpleMatcher) nn::ngc::RegexSimpleMatcher();
    void* nfaBuilder = pool.alloc(2);
    if (nfaBuilder) new (nfaBuilder) nn::ngc::RegexNfaBuilder();
    void* dfaBuilder = pool.alloc(2);
    if (dfaBuilder) new (dfaBuilder) nn::ngc::RegexDfaBuilder();
    void* runner = pool.alloc(1);
    if (runner) field<s32>(runner, 0x0) = 0;
    if (((nn::ngc::RegexLexer*)lexer)->tokenize(&pool, pattern, length) == cRegexLexerError_None) {
        if (((nn::ngc::RegexSimpleMatcher*)simpleMatcher)->match((nn::ngc::RegexLexer*)lexer, L"") == cRegexSimpleMatch_NotSimple) {
            if (((nn::ngc::RegexNfaBuilder*)nfaBuilder)->build(&pool, (nn::ngc::RegexLexer*)lexer) == cRegexParseResult_Ok) {
                acceptState = (nn::ngc::RegexNfaState*)field<s32>(nfaBuilder, 0x10);
                if (((nn::ngc::RegexDfaBuilder*)dfaBuilder)->build(&pool, (nn::ngc::RegexNfaState**)((u8*)nfaBuilder + 0x4), &acceptState)) {
                    for (s32 wordIndex = 0; (u32)wordIndex < count; wordIndex++) {
                        if ((s32)(results[wordIndex] & lsl(1, mPatternList)) == 0 && ((nn::ngc::RegexDfaRunner*)runner)->matches((nn::ngc::RegexDfaStateNode**)((u8*)dfaBuilder + 0x4), words[wordIndex])) results[wordIndex] |= lsl(1, mPatternList);
                    }
                }
            }
        } else {
            for (s32 simpleWordIndex = 0; (u32)simpleWordIndex < count; simpleWordIndex++) {
                if ((s32)(results[simpleWordIndex] & lsl(1, mPatternList)) == 0 && ((nn::ngc::RegexSimpleMatcher*)simpleMatcher)->match((nn::ngc::RegexLexer*)lexer, words[simpleWordIndex]) == cRegexSimpleMatch_Match) results[simpleWordIndex] |= lsl(1, mPatternList);
            }
        }
    }
}

s32 nn::ngc::ProfanityFilter::initialize(void* workMemory)
{
    if (!workMemory) return (s32)(s32)0xE0E0EBF6;
    if (mHasMemoryBlock) return (s32)(s32)0xE0E0EBEB;
    mWorkMemory = workMemory;
    mRegexWork = (u8*)workMemory;
    mPatternText = (const char16*)((u8*)workMemory + 0xB000);
    mWords = (u16*)((u8*)workMemory + 0xF800);
    mArchiveWork = (u8*)((u8*)workMemory + 0xF000);
    s32 result = mountArchive();
    if ((result & (s32)0x80000000) >= 0) result = 0;
    return result;
}

s32 nn::ngc::ProfanityFilter::checkProfanityWords(u32* results, s32 patternList, const char16**words, u32 count)
{
    s32 patternListCount;
    S_003DABC4 stream;
    s32 path[33];
    s32 listIds[2];
    s32 v5;
    s32 openResult;
    s32 v8;
    s32 v16;
    s32 checkResult;
    s32 v11;
    s32 result = checkArguments(results, words, count);
    if ((result & (s32)0x80000000) >= 0) {
        if ((s32)count != 0) {
            u32* clearPos = &results[-1];
            if ((s32)(count & 1) != 0) {
                clearPos[1] = 0;
                clearPos = &clearPos[1];
            }
            s32 clearCount = count >> 1;
            if (clearCount != 0) {
                do {
                    clearPos[1] = 0;
                    clearCount--;
                    clearPos[2] = 0;
                    clearPos = &clearPos[2];
                } while (clearCount != 0);
            }
        }
        getPatternLists((ProfanityPatternList*)listIds, &patternListCount);
        s32 listIndex = 0;
        if (patternListCount > 0) {
            for (;;) {
                swprintf((char16*)path, 64, L"ngword:/%d.txt", field<u8>(listIds, listIndex));
                stream.unk4.mFile = 0;
                stream.unk4.mPosition[0] = 0;
                stream.unk4.mPosition[1] = 0;
                stream.unk4.mSize[0] = 0;
                stream.unk4.mSize[1] = 0;
                v5 = data_006EF950;
                stream.unk0 = (S_003DABC4_0*)v5;
                field<s32>(&stream, field<s32>(v5, -0x30)) = data_006EF95C;
                stream.unk4.mSize[0] = 0;
                stream.unk4.mSize[1] = 0;
                stream.unk4.mPosition[0] = 0;
                stream.unk4.mPosition[1] = 0;
                openResult = stream.unk4.tryOpen((const char16*)path, 1);
                v8 = (u32)openResult >> 0x1E & 1;
                if ((s32)((u32)openResult >> 0x1F) != 0) break;
                mPatternList = (ProfanityPatternList)field<u8>(listIds, listIndex);
                checkResult = checkWithPatternFile(results, &stream, words, count);
                v11 = (u32)checkResult >> 0x1E & 1;
                if ((s32)((u32)checkResult >> 0x1F) == 0) {
                    if ((stream.unk4.mFile & ~1) != 0) {
                        if ((stream.unk4.mFile & 1) != 0) nndbgPanic();
                        nn::fs::closeFile((void*)(stream.unk4.mFile & ~1));
                        stream.unk4.mFile = 0;
                    }
                    listIndex++;
                    if (listIndex < patternListCount) continue;
                    return 0;
                }
                v16 = checkResult;
                if ((stream.unk4.mFile & ~1) == 0) goto L49;
                if ((stream.unk4.mFile & 1) == 0) goto L45;
            L5E:;
                nndbgPanic();
            L45:;
                nn::fs::closeFile((void*)(stream.unk4.mFile & ~1));
                stream.unk4.mFile = 0;
            L49:;
                result = v16;
                return result;
            }
            v16 = openResult;
            if ((stream.unk4.mFile & ~1) == 0) goto L49;
            if ((stream.unk4.mFile & 1) != 0) goto L5E;
            goto L45;
        }
        return 0;
    }
    return result;
}

s32 nn::ngc::ProfanityFilter::mountArchive()
{
    s32 r1;
    s32 result;
    if (calculateArchiveWorkSize(0, r1, 0x10302, 0x400DB, 0, 1, 1) > 0x800) {
        result = (s32)(s32)0xD820EBEC;
    } else {
        result = mountContentArchive("ngword:", 0, 0x10302, 0x400DB, 0, 1, 1, mArchiveWork, 0x800, false);
        if ((result & (s32)0x80000000) >= 0) {
            result = 0;
            mIsArchiveMounted = true;
        }
    }
    return result;
}

s32 nn::ngc::ProfanityFilter::checkWithPatternFile(u32* results, S_003DABC4* stream, const char16**words, u32 count)
{
    const char16* normalizedWords[17];
    s32 bufferIndex = 0;
    s32 v2 = bufferIndex;
    do {
        v2 += 2;
        normalizedWords[bufferIndex] = (const char16*)&mWords[bufferIndex * 64];
        normalizedWords[bufferIndex + 1] = (const char16*)&mWords[bufferIndex * 64 + 64];
        bufferIndex += 2;
    } while (v2 < 16);
    s32 wordIndex = 0;
    if ((s32)count != 0) {
        for (;;) {
            const char16* word = words[wordIndex];
            if (!word) break;
            normalizeWord((u16*)normalizedWords[wordIndex], 64, word);
            wordIndex++;
            if (count <= (u32)wordIndex) goto L21;
        }
        return (s32)(s32)0xE0E0EBF6;
    }
L21:;
    if (!mSkipsAtSignCheck) {
        for (s32 atSignIndex = 0; (u32)atSignIndex < count; atSignIndex++) {
            if (hasAtSign(normalizedWords[atSignIndex], 64)) results[atSignIndex] |= lsl(1, mPatternList);
        }
    }
    s32 fileSize = vcall<s32>(stream, 0x24);
    if ((u32)fileSize < 2 || fileSize > 0x4000 || vcall<s32>(stream, 0x2C, (s32)mPatternText, fileSize) != fileSize) return (s32)(s32)0xD820EBEC;
    const char16* patternText = mPatternText;
    if (*patternText - 0xFE00 == 0xFF) {
        s32 position = 1;
        s32 lineStart = position;
        if ((u32)fileSize > 2) {
            do {
                char16 character = patternText[position];
                if (character == 0xA) {
                    position++;
                    checkWithPattern(results, &patternText[lineStart], position - lineStart - 1, (const char16**)normalizedWords, count);
                    lineStart = position;
                } else if (character == 0) {
                    return (s32)(s32)0xF820EBF0;
                }
                position++;
            } while ((u32)fileSize > (u32)(position << 1));
            if (position - 1 == lineStart) return 0;
        }
        checkWithPattern(results, &patternText[lineStart], position - lineStart, (const char16**)normalizedWords, count);
        return 0;
    }
    return (s32)(s32)0xF820EBF0;
}

void nn::ngc::ProfanityFilter::finalize()
{
    if (mIsArchiveMounted) nn::fs::unmount("ngword:");
    if (mHasMemoryBlock) ((nn::os::SharedMemoryBlock*)((u8*)this + 0x4))->freeInHeap();
    mHasMemoryBlock = false;
    mIsArchiveMounted = false;
    mSkipsAtSignCheck = false;
    mWorkMemory = NULL;
    mRegexWork = NULL;
    mPatternText = NULL;
    mArchiveWork = NULL;
    mWords = NULL;
    unk30 = 1;
}

nn::ngc::ProfanityFilter::ProfanityFilter()
{
    field<s32>(this, 0x4) = 0;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    field<s32>(this, 0x10) = 0;
    field<u8>(this, 0x14) = 0;
    mHasMemoryBlock = false;
    mIsArchiveMounted = false;
    mSkipsAtSignCheck = false;
    mWorkMemory = NULL;
    mRegexWork = NULL;
    mPatternText = NULL;
    mArchiveWork = NULL;
    mWords = NULL;
    unk30 = 1;
}

bool nn::ngc::ProfanityFilter::hasAtSign(const char16* text, s32 length)
{
    s32 i = 0;
    if (length > 0) {
        for (;;) {
            char16 character = text[i];
            if (character == 0) return false;
            if (character == 64 || character == 0xFF20) break;
            i++;
            if (length <= i) return false;
        }
        return true;
    }
    return false;
}

// Drops spaces, writes kana as large full-width katakana and full-width letters and digits as half-width ones.
void normalizeWord(u16* out, s32 size, const char16* word)
{
    s32 j;
    u16 (*voicedKana)[2];
    u16* voicedOut;
    u16* kanaOut;
    u16 p62;
    s32 m;
    s32 outLength = 0;
    s32 position = outLength;
    for (;;) {
        if (outLength == size - 1) {
            out[outLength] = 0;
            break;
        }
        const char16* source = &word[position];
        char16 character = *source;
        if (character == 32 || character == 0x3000) {
            position++;
        } else {
            if ((u32)(character - 0xFF41) > 0x19 && (u32)(character - 0xFF21) > 0x19 && (u32)(character - 0xFF10) > 9) {
                if ((u32)(character - 0x3041) > 0x55) {
                    if ((u32)(character - 0x30A1) <= 0x59) {
                        u16* katakanaOut = &out[outLength];
                        *katakanaOut = character;
                        u16 p72 = *katakanaOut;
                        for (s32 n = 0; n < 0xC; n++) {
                            if (sSmallKana[n][0] == p72) {
                                *katakanaOut = sSmallKana[n][1];
                                break;
                            }
                        }
                        position++;
                        outLength++;
                        continue;
                    }
                    if ((u32)(character - 0xFF66) <= 0x39) {
                        char16 voicedMark = source[1];
                        if (voicedMark != 0xFF9E) {
                            if (voicedMark == (0xFF9E | 0xFF9E >> 0xB)) {
                                voicedKana = &sHalfWidthSemiVoicedKana[0];
                                voicedOut = &out[outLength];
                                for (j = 0; 5 > j; j++) {
                                    if (voicedKana[j][0] == character) goto L5F;
                                }
                            }
                        } else {
                            voicedKana = &sHalfWidthVoicedKana[0];
                            voicedOut = &out[outLength];
                            for (j = 0; 0x15 > j; j++) {
                                if (voicedKana[j][0] == character) goto L5F;
                            }
                        }
                        kanaOut = &out[outLength];
                        for (s32 kanaIndex = 0; 0x3A > kanaIndex; kanaIndex++) {
                            if (sHalfWidthKana[kanaIndex][0] == character) {
                                *kanaOut = sHalfWidthKana[kanaIndex][1];
                                break;
                            }
                        }
                        p62 = *kanaOut;
                        m = 0;
                        while (sSmallKana[m][0] != p62) {
                            m++;
                            if (m >= 0xC) goto L93;
                        }
                        *kanaOut = sSmallKana[m][1];
                        goto L93;
                    L5F:;
                        position += 2;
                        *voicedOut = voicedKana[j][1];
                        goto L37;
                    }
                    out[outLength] = character;
                    if (character == 0) break;
                } else {
                    u16* hiraganaOut = &out[outLength];
                    *hiraganaOut = character + 0x60;
                    u16 p82 = *hiraganaOut;
                    s32 v2 = 0;
                    while (sSmallKana[v2][0] != p82) {
                        v2++;
                        if (v2 >= 0xC) goto L93;
                    }
                    *hiraganaOut = sSmallKana[v2][1];
                }
            L93:;
                position++;
            } else {
                position++;
                out[outLength] = character + 0x120;
            }
        L37:;
            outLength++;
        }
    }
}

void nn::ngc::ProfanityFilter::getPatternLists(ProfanityPatternList* patternLists, s32* count)
{
    s32 v7;
    s32 v9;
    s32 v3;
    *count = 1;
    switch (func_003D25A0()) {
    case 0:
        if (nn::cfg::getLanguage() != 0) goto L98;
        *patternLists = cProfanityPatternList_Japanese;
        break;
    case 1:
        v3 = nn::cfg::getLanguage();
        if (v3 == 1) {
            *patternLists = cProfanityPatternList_AmericanEnglish;
        } else {
            if (v3 != 2) {
                if (v3 == 5) {
                    *patternLists = cProfanityPatternList_LatinAmericanSpanish;
                    patternLists[1] = cProfanityPatternList_AmericanEnglish;
                    (*count)++;
                    return;
                }
                if (v3 != 9) goto L98;
                *patternLists = cProfanityPatternList_SouthAmericanPortuguese;
                patternLists[1] = cProfanityPatternList_AmericanEnglish;
                (*count)++;
                return;
            }
            *patternLists = cProfanityPatternList_CanadianFrench;
            patternLists[1] = cProfanityPatternList_AmericanEnglish;
            (*count)++;
        }
        break;
    case 2:
        switch (nn::cfg::getLanguage()) {
        case 1:
            *patternLists = cProfanityPatternList_BritishEnglish;
            return;
        case 2:
            *patternLists = cProfanityPatternList_EuropeanFrench;
            patternLists[1] = cProfanityPatternList_BritishEnglish;
            (*count)++;
            return;
        case 3:
            *patternLists = cProfanityPatternList_German;
            patternLists[1] = cProfanityPatternList_BritishEnglish;
            (*count)++;
            return;
        case 4:
            *patternLists = cProfanityPatternList_Italian;
            patternLists[1] = cProfanityPatternList_BritishEnglish;
            (*count)++;
            return;
        case 5:
            *patternLists = cProfanityPatternList_EuropeanSpanish;
            patternLists[1] = cProfanityPatternList_BritishEnglish;
            (*count)++;
            return;
        case 8:
            *patternLists = cProfanityPatternList_Dutch;
            patternLists[1] = cProfanityPatternList_BritishEnglish;
            (*count)++;
            return;
        case 9:
            *patternLists = cProfanityPatternList_Portuguese;
            patternLists[1] = cProfanityPatternList_BritishEnglish;
            (*count)++;
            return;
        case 10:
            *patternLists = cProfanityPatternList_Russian;
            patternLists[1] = cProfanityPatternList_BritishEnglish;
            (*count)++;
            return;
        case 0: case 6: case 7: default:
            goto L98;
        }
        break;
    case 4:
        if (nn::cfg::getLanguage() != 6) goto L98;
        v7 = 0xB;
        goto L8E;
    case 5:
        if (nn::cfg::getLanguage() != 7) goto L98;
        v7 = 0xA;
        goto L8E;
    case 6:
        v9 = nn::cfg::getLanguage();
        if (v9 == 1) {
            v7 = 16;
            goto L8E;
        }
        if (v9 != 0xB) goto L98;
        v7 = 0xF;
        goto L8E;
    case 3: default:
        goto L98;
    }
    return;
L8E:;
    *patternLists = (ProfanityPatternList)v7;
    return;
L98:;
    *count = 0;
}

bool nn::ngc::RegexCharSet::intersects(nn::ngc::RegexCharSet* other)
{
    nn::ngc::RegexRange* range = mFirstRange;
    nn::ngc::RegexRange* otherRange = other->mFirstRange;
    for (;;) {
        if ((s32)range == (s32)this || (s32)otherRange == (s32)other) return false;
        u16 first = range->mFirst;
        u16 otherFirst = otherRange->mFirst;
        if (first > otherFirst) {
            if (first <= otherRange->mLast) break;
            otherRange = otherRange->mNext;
        } else {
            if (otherFirst <= range->mLast) break;
            range = range->mNext;
        }
    }
    return true;
}

s32 nn::ngc::ProfanityFilter::checkArguments(u32* results, const char16**words, u32 count)
{
    return (s32)(!mWorkMemory ? (void*)(s32)0xD820EBF8 : !results || !words ? (void*)(s32)0xE0E0EBF6 : count > 16 ? (void*)(s32)0xE0E0EBEC : NULL);
}

void nn::ngc::RegexDfaTransition::setAnchor(nn::ngc::RegexDfaStateNode** target, u8 anchor)
{
    mKind = cRegexTransitionKind_Anchor;
    field<u8>(this, 0x6) = anchor;
    mTarget = *target;
}

void nn::ngc::RegexDfaTransition::setCharSet(nn::ngc::RegexDfaStateNode** target, nn::ngc::RegexPool* pool)
{
    mKind = cRegexTransitionKind_CharSet;
    mCharSet.mPool = pool;
    mTarget = *target;
}

void nn::ngc::RegexDfaTransition::setChar(nn::ngc::RegexDfaStateNode** target, u16 character)
{
    mKind = cRegexTransitionKind_Char;
    mValue = character;
    mTarget = *target;
}

nn::ngc::RegexDfaTransition::RegexDfaTransition()
{
    mTarget = NULL;
    mKind = cRegexTransitionKind_Epsilon;
    mCharSet.mLastRange = (nn::ngc::RegexRange*)&mCharSet;
    mCharSet.mPool = NULL;
    mCharSet.mFirstRange = (nn::ngc::RegexRange*)&mCharSet;
}

bool nn::ngc::RegexNfaTransition::copyFrom(nn::ngc::RegexNfaTransition* other, nn::ngc::RegexNfaState** target, nn::ngc::RegexPool* pool)
{
    nn::ngc::RegexNfaState* target3;
    s32 newRange;
    RegexTransitionKind kind = other->mKind;
    if (kind == cRegexTransitionKind_Epsilon) {
        nn::ngc::RegexNfaState* target2 = *target;
        mKind = cRegexTransitionKind_Epsilon;
        mTarget = target2;
    } else {
        if (kind == cRegexTransitionKind_Char) {
            u16 value = other->mValue;
            target3 = *target;
            mKind = cRegexTransitionKind_Char;
            mValue = value;
        } else {
            if (kind == cRegexTransitionKind_CharSet) {
                nn::ngc::RegexNfaState* target4 = *target;
                mKind = cRegexTransitionKind_CharSet;
                mTarget = target4;
                mCharSet.mPool = pool;
                if (pool) {
                    nn::ngc::RegexRange* firstRange = mCharSet.mFirstRange;
                    while ((s32)firstRange != (s32)&mCharSet) {
                        nn::ngc::RegexRange* regexRange = firstRange;
                        firstRange = firstRange->mNext;
                        mCharSet.mPool->free(regexRange, 1);
                    }
                    mCharSet.mPool = NULL;
                    mCharSet.mLastRange = (nn::ngc::RegexRange*)&mCharSet;
                    mCharSet.mFirstRange = (nn::ngc::RegexRange*)&mCharSet;
                }
                mCharSet.mPool = other->mCharSet.mPool;
                nn::ngc::RegexRange* sourceRange = other->mCharSet.mFirstRange;
                if ((s32)sourceRange == (s32)&other->mCharSet) goto L4A;
                for (;;) {
                    newRange = (s32)mCharSet.mPool->alloc(1);
                    if (newRange == 0) return newRange;
                    field<s32>(newRange, 0x0) = (s32)mCharSet.mLastRange;
                    field<s32>(newRange, 0x4) = (s32)&mCharSet;
                    mCharSet.mLastRange = (nn::ngc::RegexRange*)newRange;
                    field<s32>(field<s32>(newRange, 0x0), 0x4) = newRange;
                    field<s32>(newRange, 0x8) = field<s32>(sourceRange, 0x8);
                    sourceRange = sourceRange->mNext;
                    if ((s32)sourceRange == (s32)&other->mCharSet) goto L4A;
                }
            }
            if (kind != cRegexTransitionKind_Anchor) goto L4A;
            u8 anchor = field<u8>(other, 0x6);
            target3 = *target;
            mKind = cRegexTransitionKind_Anchor;
            field<u8>(this, 0x6) = anchor;
        }
        mTarget = target3;
    }
L4A:;
    newRange = 1;
    return newRange;
}

bool nn::ngc::RegexNfaTransition::copyFrom(nn::ngc::RegexNfaTransition* other, nn::ngc::RegexPool* pool)
{
    nn::ngc::RegexNfaState* b8;
    b8 = other->mTarget;
    return copyFrom(other, &b8, pool);
}

void nn::ngc::RegexNfaTransition::setEpsilon(nn::ngc::RegexNfaState** target)
{
    mKind = cRegexTransitionKind_Epsilon;
    mTarget = *target;
}

void nn::ngc::RegexNfaTransition::setAnchor(nn::ngc::RegexNfaState** target, u8 anchor)
{
    mKind = cRegexTransitionKind_Anchor;
    field<u8>(this, 0x6) = anchor;
    mTarget = *target;
}

void nn::ngc::RegexNfaTransition::setCharSet(nn::ngc::RegexNfaState** target, nn::ngc::RegexPool* pool)
{
    mKind = cRegexTransitionKind_CharSet;
    mCharSet.mPool = pool;
    mTarget = *target;
}

bool nn::ngc::RegexDfaTransition::accepts(s32 character)
{
    RegexTransitionKind kind = mKind;
    if (kind == cRegexTransitionKind_Char) {
        if (mValue != character) return false;
    } else {
        if (kind != cRegexTransitionKind_CharSet) return false;
        nn::ngc::RegexRange* range = mCharSet.mFirstRange;
        if ((s32)range == (s32)&mCharSet) return false;
        for (;;) {
            u16* p = &range->mFirst;
            if (range->mFirst <= (u32)character && (u32)character <= p[1]) break;
            range = range->mNext;
            if ((s32)range == (s32)&mCharSet) return false;
        }
    }
    return true;
}

bool nn::ngc::RegexNfaTransition::accepts(s32 character)
{
    RegexTransitionKind kind = mKind;
    if (kind == cRegexTransitionKind_Char) {
        if (mValue != character) return false;
    } else {
        if (kind != cRegexTransitionKind_CharSet) return false;
        nn::ngc::RegexRange* range = mCharSet.mFirstRange;
        if ((s32)range == (s32)&mCharSet) return false;
        for (;;) {
            u16* p = &range->mFirst;
            if (range->mFirst <= (u32)character && (u32)character <= p[1]) break;
            range = range->mNext;
            if ((s32)range == (s32)&mCharSet) return false;
        }
    }
    return true;
}
