#pragma once

#include "Library/FileIo.hpp"
#include "Library/Net/RegexCharSet.hpp"
#include "Library/Net/RegexNfaTransition.hpp"
#include "Library/ProfanityPatternList.hpp"
#include "Library/RegexLexerError.hpp"
#include "Library/RegexParseResult.hpp"
#include "Library/RegexSimpleMatch.hpp"
#include "Library/RegexTokenType.hpp"
#include "Library/RegexTransitionKind.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ContentArchiveInfo;
struct S_00116428;
struct S_003C8BF0_;
struct S_003D5820;
struct S_003D5820_4;
struct S_003D5820_4_C;
struct S_003D59C0_;
struct S_003D59C0_10;
struct S_003D59C0__0;
struct S_003D5A00_;
struct S_003D5A00_10;
struct S_003D5A00__0;
struct S_003D5A40_;
struct S_003D5A40_10;
struct S_003D5A40__0;
struct S_003D5A90_;
struct S_003D5A90_10;
struct S_003D5A90__0;
struct S_003D5AD0_;
struct S_003D5D38_;
struct S_003D5D38_10;
struct S_003D5D38_C;
struct S_003D5D38__0;
struct S_003D5E68_;
struct S_003D5E68_10;
struct S_003D5E68__0;
struct S_003D5E94_;
struct S_003D5E94_10;
struct S_003D5E94__0;
struct S_003D5EC0_;
struct S_003D5EC0_10;
struct S_003D5EC0__0;
struct S_003D5EEC_;
struct S_003D5EEC_10;
struct S_003D5EEC__0;
struct S_003D5F80_;
struct S_003D5F80_10;
struct S_003D5F80__0;
struct S_003D5FAC_;
struct S_003D5FAC_10;
struct S_003D5FAC__0;
struct S_003D5FD8_;
struct S_003D5FD8_10;
struct S_003D5FD8__0;
struct S_003D6004_;
struct S_003D6004_10;
struct S_003D6004__0;
struct S_003D6030_;
struct S_003D6030_10;
struct S_003D6030__0;
struct S_003D605C_;
struct S_003D605C_10;
struct S_003D605C__0;
struct S_003D60C8_;
struct S_003D60C8_10;
struct S_003D60C8__0;
struct S_003D60F4_;
struct S_003D60F4_10;
struct S_003D60F4__0;
struct S_003D6120_;
struct S_003D6120_10;
struct S_003D6120__0;
struct S_003D614C_;
struct S_003D614C_10;
struct S_003D614C__0;
struct S_003D6178_;
struct S_003D6178_10;
struct S_003D6178__0;
struct S_003D620C_;
struct S_003D620C_10;
struct S_003D620C__0;
struct S_003D6238_;
struct S_003D6238_10;
struct S_003D6238__0;
struct S_003D6264_;
struct S_003D6264_10;
struct S_003D6264__0;
struct S_003D6290_10;
struct S_003D62B4_;
struct S_003D62B4_10;
struct S_003D62B4__0;
struct S_003D6304_;
struct S_003D6304_10;
struct S_003D6304__0;
struct S_003D6330;
struct S_003D6364_;
struct S_003D6364_10;
struct S_003D6364__0;
struct S_003D63A4_;
struct S_003D63A4_10;
struct S_003D63A4__0;
struct S_003D63E4_;
struct S_003D63E4_10;
struct S_003D63E4_C;
struct S_003D63E4__0;
struct S_003D6464_10;
struct S_003D6464_C;
struct S_003D64D0_;
struct S_003D64D0_10;
struct S_003D64D0__0;
struct S_003D66F8_;
struct S_003D66F8_10;
struct S_003D66F8__0;
struct S_003D6738_;
struct S_003D6738_10;
struct S_003D6738__0;
struct S_003D6778;
struct S_003D6778_0;
struct S_003D67B4;
struct S_003D6894_;
struct S_003D6894_10;
struct S_003D6894__0;
struct S_003D68D4_;
struct S_003D68D4_10;
struct S_003D68D4__0;
struct S_003D6914_;
struct S_003D6914_10;
struct S_003D6914_18;
struct S_003D6914_C;
struct S_003D6914__0;
struct S_003D697C_;
struct S_003D697C_10;
struct S_003D697C__0;
struct S_003D6A98;
struct S_003D6A98__;
struct S_003D6B50;
struct S_003D6E80;
struct S_003D6E80_;
struct S_003D6E80___18;
struct S_003D6F78;
struct S_003D7634;
struct S_003D7634_;
struct S_003D789C;
struct S_003D789C_;
struct S_003D789C__;
struct S_003D7C5C;
struct S_003D7C5C_;
struct S_003D7C6C_;
struct S_003D7C6C_0;
struct S_003D7C6C__;
struct S_003D7C6C___;
struct S_003D7EE8;
struct S_003D7EE8_;
struct S_003D7EE8__0;
struct S_003D7F98_;
struct S_003D7F98_0;
struct S_003D7F98__;
struct S_003D7F98___;
struct S_003D7F98___0;
struct S_003D8000;
struct S_003D8000_;
struct S_003D8000__0;
struct S_003D80C4;
struct S_003D80C4_;
struct S_003D80DC_;
struct S_003D80DC_0;
struct S_003D80DC__;
struct S_003D80DC__0;
struct S_003D80DC___;
struct S_003D8164_;
struct S_003D8164_0;
struct S_003D8164__;
struct S_003D8164___;
struct S_003D8164____0;
struct S_003D81CC_;
struct S_003D81CC_0;
struct S_003D81CC__;
struct S_003D81CC___;
struct S_003D81CC___0_C;
struct S_003D81CC___0_C_0;
struct S_003D81CC___0_C_4;
struct S_003D8460;
struct S_003D8460_;
struct S_003D858C;
struct S_003D8600;
struct S_003D8600_;
struct S_003D8600__0;
struct S_003D8690;
struct S_003D8690_;
struct S_003D8690__0;
struct S_003D874C;
struct S_003D874C_;
struct S_003D874C__0;
struct S_003D88D8_;
struct S_003D8A50;
struct S_003D8A50_0_18;
struct S_003D8A50_0_18_0;
struct S_003D8A50_0_18_8;
struct S_003D9234;
struct S_003D94F0;
struct S_003D94F0_;
struct S_003DA3F4;
struct S_003DA6F0;
struct S_003DA6F0_;
struct S_003DA8D8;
struct S_003DA934;
struct S_003DA934_;
struct S_003DABC4;
struct S_003DABC4_;
struct S_003DABC4_0;
struct S_003DAEB4;
struct S_003DB130;
struct S_003DB130_;
struct S_003DB130__0;
struct S_0067680C_;
struct S_00676824_;
struct S_0067683C;
struct S_00676878_;
struct S_006769D8_;
struct S_006769F0_;
struct S_C_006EFD44_24;
namespace nn { namespace fnd { class DateTimeParameters; } }
namespace nn { namespace ngc { class ProfanityFilter; } }
namespace nn { namespace ngc { class RegexDfaBuilder; } }
namespace nn { namespace ngc { class RegexDfaRunner; } }
namespace nn { namespace ngc { class RegexDfaState; } }
namespace nn { namespace ngc { class RegexDfaStateNode; } }
namespace nn { namespace ngc { class RegexDfaTransition; } }
namespace nn { namespace ngc { class RegexDfaTransitionNode; } }
namespace nn { namespace ngc { class RegexLexer; } }
namespace nn { namespace ngc { class RegexNfaBuilder; } }
namespace nn { namespace ngc { class RegexNfaState; } }
namespace nn { namespace ngc { class RegexNfaStateCopier; } }
namespace nn { namespace ngc { class RegexNfaTransitionNode; } }
namespace nn { namespace ngc { class RegexPool; } }
namespace nn { namespace ngc { class RegexRange; } }
namespace nn { namespace ngc { class RegexSimpleMatcher; } }
namespace nn { namespace ngc { class RegexStateMapNode; } }
namespace nn { namespace ngc { class RegexToken; } }

// Which content of which title an archive is opened from.
// 0x10 bytes, as far as is known
class ContentArchiveInfo
{
public:
    s32 mProgramIdLow; // 0
    s32 mProgramIdHigh; // 4
    s32 mMediaType; // 8
    s32 mIndex; // C
};

// 0x4 bytes, as far as is known
struct S_003C8BF0_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class nn::ngc::RegexDfaRunner
{
public:
    void followAnchors(s32 anchorMask); // 003D57CC
    bool matches(nn::ngc::RegexDfaStateNode** states, const char16* text); // 003D5820

    nn::ngc::RegexDfaStateNode* mState; // 0
};

// 0x8 bytes, as far as is known
struct S_003D5820
{
    u8 unk0[0x4];
    nn::ngc::RegexDfaStateNode* unk4; // 4
};

// 0x30 bytes, as far as is known
struct S_003D5820_4
{
    u8 unk0[0xc];
    S_003D5820_4_C* unkC; // C
    u8 unk10[0x1c];
    s8 unk2C; // 2C
    u8 unk2D[0x3];
};

// 0x4 bytes, as far as is known
struct S_003D59C0_
{
    S_003D59C0__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D59C0_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D5A00_
{
    S_003D5A00__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D5A00__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D5A00_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D5A40_
{
    S_003D5A40__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D5A40__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
    u8 unkB[0x1];
};

// 0x4 bytes, as far as is known
struct S_003D5A40_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D5A90_
{
    S_003D5A90__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D5A90__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D5A90_10
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
class nn::ngc::RegexLexer
{
public:
    RegexLexer(); // 003D69A8
    RegexLexerError tokenize(nn::ngc::RegexPool* pool, const char16* pattern, s32 length); // 003D5AD0
    RegexLexerError lexAnyChar(nn::ngc::RegexToken** token); // 003D59C0
    RegexLexerError lexPlus(nn::ngc::RegexToken** token); // 003D5A00
    RegexLexerError lexDollar(nn::ngc::RegexToken** token); // 003D5A40
    RegexLexerError lexMinus(nn::ngc::RegexToken** token); // 003D5A90
    RegexLexerError lexEscapeOctal(nn::ngc::RegexToken** token); // 003D5D38
    RegexLexerError lexEscapeTextStart(nn::ngc::RegexToken** token); // 003D5E68
    RegexLexerError lexEscapeNotWordBoundary(nn::ngc::RegexToken** token); // 003D5E94
    RegexLexerError lexEscapeNotDigit(nn::ngc::RegexToken** token); // 003D5EC0
    RegexLexerError lexEscapeNotNamedClass(nn::ngc::RegexToken** token); // 003D5EEC
    RegexLexerError lexEscapeNotSpace(nn::ngc::RegexToken** token); // 003D5F80
    RegexLexerError lexEscapeNotWord(nn::ngc::RegexToken** token); // 003D5FAC
    RegexLexerError lexEscapeTextEndOrLastLine(nn::ngc::RegexToken** token); // 003D5FD8
    RegexLexerError lexEscapeBell(nn::ngc::RegexToken** token); // 003D6004
    RegexLexerError lexEscapeWordBoundary(nn::ngc::RegexToken** token); // 003D6030
    RegexLexerError lexEscapeControl(nn::ngc::RegexToken** token); // 003D605C
    RegexLexerError lexEscapeDigit(nn::ngc::RegexToken** token); // 003D60C8
    RegexLexerError lexEscapeEscape(nn::ngc::RegexToken** token); // 003D60F4
    RegexLexerError lexEscapeFormFeed(nn::ngc::RegexToken** token); // 003D6120
    RegexLexerError lexEscapeNewLine(nn::ngc::RegexToken** token); // 003D614C
    RegexLexerError lexEscapeNamedClass(nn::ngc::RegexToken** token); // 003D6178
    RegexLexerError lexEscapeCarriageReturn(nn::ngc::RegexToken** token); // 003D620C
    RegexLexerError lexEscapeSpace(nn::ngc::RegexToken** token); // 003D6238
    RegexLexerError lexEscapeTab(nn::ngc::RegexToken** token); // 003D6264
    RegexLexerError lexEscapeUnicode(nn::ngc::RegexToken** token); // 003D6290
    RegexLexerError lexEscapeWord(nn::ngc::RegexToken** token); // 003D62B4
    RegexLexerError lexEscapeHex(nn::ngc::RegexToken** token); // 003D62E0
    RegexLexerError lexEscapeTextEnd(nn::ngc::RegexToken** token); // 003D6304
    RegexLexerError lexChar(nn::ngc::RegexToken** token); // 003D6330
    RegexLexerError lexAsterisk(nn::ngc::RegexToken** token); // 003D6364
    RegexLexerError lexQuestionMark(nn::ngc::RegexToken** token); // 003D63A4
    RegexLexerError lexAmpersand(nn::ngc::RegexToken** token); // 003D63E4
    RegexLexerError lexBackslash(nn::ngc::RegexToken** token); // 003D6464
    RegexLexerError lexBrace(nn::ngc::RegexToken** token); // 003D64D0
    RegexLexerError lexCaret(nn::ngc::RegexToken** token); // 003D66F8
    RegexLexerError lexVerticalBar(nn::ngc::RegexToken** token); // 003D6738
    RegexLexerError lexEscapeChar(nn::ngc::RegexToken** token); // 003D6778
    RegexLexerError lexGroupOpen(nn::ngc::RegexToken** token); // 003D6894
    RegexLexerError lexGroupClose(nn::ngc::RegexToken** token); // 003D68D4
    RegexLexerError lexBracketOpen(nn::ngc::RegexToken** token); // 003D6914
    RegexLexerError lexBracketClose(nn::ngc::RegexToken** token); // 003D697C
    RegexLexerError lexUnknownEscape(); // 003D67AC
    RegexLexerError lexHexDigits(nn::ngc::RegexToken** token, s32 digitCount); // 003D67B4

    nn::ngc::RegexToken* mLastToken; // 0
    nn::ngc::RegexToken* mFirstToken; // 4
    nn::ngc::RegexPool* mPool; // 8
    const char16* mPattern; // C
    s32 mPosition; // 10
    s32 mLength; // 14
    s32 mBracketDepth; // 18
};

// 0x4 bytes, as far as is known
struct S_003D5AD0_
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_003D5D38_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D5D38_
{
    S_003D5D38__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D5D38__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D5E68_
{
    S_003D5E68__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D5E68__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D5E68_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D5E94_
{
    S_003D5E94__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D5E94__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D5E94_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D5EC0_
{
    S_003D5EC0__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D5EC0__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D5EC0_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D5EEC_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D5EEC_
{
    S_003D5EEC__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D5EEC__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D5F80_
{
    S_003D5F80__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D5F80__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D5F80_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D5FAC_
{
    S_003D5FAC__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D5FAC__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D5FAC_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D5FD8_
{
    S_003D5FD8__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D5FD8__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D5FD8_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6004_
{
    S_003D6004__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D6004__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D6004_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6030_
{
    S_003D6030__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D6030__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D6030_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D605C_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D605C_
{
    S_003D605C__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D605C__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D60C8_
{
    S_003D60C8__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D60C8__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D60C8_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D60F4_
{
    S_003D60F4__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D60F4__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D60F4_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6120_
{
    S_003D6120__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D6120__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D6120_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D614C_
{
    S_003D614C__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D614C__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D614C_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6178_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6178_
{
    S_003D6178__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D6178__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D620C_
{
    S_003D620C__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D620C__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D620C_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6238_
{
    S_003D6238__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D6238__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D6238_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6264_
{
    S_003D6264__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D6264__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D6264_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D62B4_
{
    S_003D62B4__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D62B4__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D62B4_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6304_
{
    S_003D6304__0* unk0; // 0
};

// 0xb bytes, as far as is known
struct S_003D6304__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D6304_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6330
{
    nn::ngc::RegexToken* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D6364_
{
    S_003D6364__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D6364__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D6364_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D63A4_
{
    S_003D63A4__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D63A4__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D63A4_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D63E4_
{
    S_003D63E4__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D63E4_C
{
    u8 unk0[0x2];
    u16 unk2; // 2
};

// 0xc bytes, as far as is known
struct S_003D63E4__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D6464_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6464_C
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_003D64D0_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D64D0_
{
    S_003D64D0__0* unk0; // 0
};

// 0xe bytes, as far as is known
struct S_003D64D0__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
    u16 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_003D66F8_
{
    S_003D66F8__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D66F8_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6738_
{
    S_003D6738__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D6738__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D6738_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6778
{
    S_003D6778_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D6778_0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D67B4
{
    nn::ngc::RegexToken* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D6894_
{
    S_003D6894__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D6894__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D6894_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D68D4_
{
    S_003D68D4__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003D68D4__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_003D68D4_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D6914_
{
    S_003D6914__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D6914_C
{
    u8 unk0[0x2];
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_003D6914_18
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D697C_
{
    S_003D697C__0* unk0; // 0
};

// 0x9 bytes, as far as is known
struct S_003D697C__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003D697C_10
{
    u8 unk0[0x4];
};

// 0x28 bytes, as far as is known
class nn::ngc::RegexDfaState
{
public:
    RegexDfaState(); // 003D6A64
    bool initialize(nn::ngc::RegexPool* pool, s32 nfaStateCount, bool isCleared); // 003D69CC

    nn::ngc::RegexDfaTransitionNode* mLastTransition; // 0
    nn::ngc::RegexDfaTransitionNode* mFirstTransition; // 4
    nn::ngc::RegexPool* mTransitionPool; // 8
    nn::ngc::RegexNfaTransitionNode* mLastNfaTransition; // C
    nn::ngc::RegexNfaTransitionNode* mFirstNfaTransition; // 10
    nn::ngc::RegexPool* mNfaTransitionPool; // 14
    nn::ngc::RegexPool* mPool; // 18
    u8* mNfaStates; // 1C
    u32 mNfaStateCount; // 20
    bool mIsAccepting; // 24
    u8 unk25[0x3];
};

// 0x4 bytes, as far as is known
struct S_003D6A98__
{
    nn::ngc::RegexToken* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003D6A98
{
    u8 unk0[0x2];
    u16 unk2; // 2
    u16 unk4; // 4
    u16 unk6; // 6
};

// 0xc bytes, as far as is known
struct S_003D6B50
{
    u8 unk0[0x4];
    S_003D6B50* unk4; // 4
    u8 unk8; // 8
    u8 unk9[0x1];
    u8 unkA; // A
    u8 unkB[0x1];
};

// 0x4 bytes, as far as is known
struct S_003D6E80_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D6E80
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D6F78
{
    nn::ngc::RegexNfaState* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D7634_
{
    nn::ngc::RegexNfaState* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D7634
{
    nn::ngc::RegexNfaState* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D789C__
{
    nn::ngc::RegexNfaState* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D789C_
{
    nn::ngc::RegexNfaState* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D789C
{
    nn::ngc::RegexNfaStateCopier* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D7C5C_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D7C5C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D7C6C___
{
    nn::ngc::RegexNfaState* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D7C6C__
{
    nn::ngc::RegexNfaState* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D7C6C_
{
    nn::ngc::RegexNfaState* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D7EE8_
{
    S_003D7EE8__0* unk0; // 0
};

// 0x1c bytes, as far as is known
class nn::ngc::RegexNfaTransitionNode
{
public:
    nn::ngc::RegexNfaTransitionNode* mPrev; // 0
    nn::ngc::RegexNfaTransitionNode* mNext; // 4
    nn::ngc::RegexNfaTransition mTransition; // 8
};

// 0x24 bytes, as far as is known
struct S_003D7EE8__0
{
    u8 unk0[0x8];
    nn::ngc::RegexNfaTransitionNode unk8; // 8
};

// 0x1c bytes, as far as is known
class nn::ngc::RegexNfaBuilder
{
public:
    RegexNfaBuilder(); // 003D88B0
    RegexParseResult build(nn::ngc::RegexPool* pool, nn::ngc::RegexLexer* lexer); // 003D87F4
    RegexParseResult parseAlternatives(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start); // 003D7634
    RegexParseResult parseSequence(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start); // 003D6E80
    RegexParseResult parseBrackets(nn::ngc::RegexCharSet* charSet); // 003D6FE0
    RegexParseResult addCharIgnoringCase(nn::ngc::RegexCharSet* charSet, u16 character); // 003D7BE4
    RegexParseResult parseChar(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start); // 003D8460
    RegexParseResult parseCharClass(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start); // 003D874C
    RegexParseResult parseNotCharClass(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start); // 003D8690
    RegexParseResult parseBracketOpen(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start); // 003D7EE8
    RegexParseResult parseBracketOpenNot(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start); // 003D8000
    RegexParseResult parseGroup(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start); // 003D858C
    RegexParseResult parseAnchor(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start); // 003D8600
    RegexParseResult parseSequenceEnd(nn::ngc::RegexNfaState** end, nn::ngc::RegexNfaState** start); // 003D80C4
    RegexParseResult parseGroupClose(); // 003D8150
    RegexParseResult parseUnexpected(); // 003D80D4
    RegexParseResult parseUnmatchedBracket(); // 003D8148
    RegexParseResult parseNothingToRepeat(); // 003D85F8
    RegexParseResult repeatNone(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end); // 003D7C5C
    RegexParseResult repeatZeroOrOne(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end); // 003D7F98
    RegexParseResult repeatOneOrMore(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end); // 003D80DC
    RegexParseResult repeatZeroOrMore(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end); // 003D8164
    RegexParseResult repeatExactly(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end); // 003D81CC
    RegexParseResult repeatAtLeast(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end); // 003D7C6C
    RegexParseResult repeatBetween(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end); // 003D789C

    nn::ngc::RegexToken* mToken; // 0
    nn::ngc::RegexNfaState* mLastState; // 4
    nn::ngc::RegexNfaState* mFirstState; // 8
    nn::ngc::RegexPool* mStatePool; // C
    nn::ngc::RegexNfaState* mAcceptState; // 10
    nn::ngc::RegexPool* mPool; // 14
    s32 mGroupDepth; // 18
};

// 0x4 bytes, as far as is known
struct S_003D7EE8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D7F98__
{
    S_003D7F98___0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_003D7F98___0
{
    u8 unk0[0x8];
    nn::ngc::RegexNfaTransitionNode unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003D7F98___
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D7F98_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D8000_
{
    S_003D8000__0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_003D8000__0
{
    u8 unk0[0x8];
    nn::ngc::RegexNfaTransitionNode unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003D8000
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D80C4_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D80C4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D80DC___
{
    S_003D80DC__0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_003D80DC__0
{
    u8 unk0[0x8];
    nn::ngc::RegexNfaTransitionNode unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003D80DC__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D80DC_
{
    S_003D80DC__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D8164___
{
    S_003D8164____0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_003D8164____0
{
    u8 unk0[0x8];
    nn::ngc::RegexNfaTransitionNode unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003D8164__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D8164_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D81CC__
{
    nn::ngc::RegexNfaState* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003D81CC___0_C_0
{
    u8 unk0[0x4];
    S_003D81CC___0_C_4* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003D81CC___0_C_4
{
    S_003D81CC___0_C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D81CC___
{
    nn::ngc::RegexNfaStateCopier* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D81CC_
{
    nn::ngc::RegexNfaStateCopier* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D8460_
{
    nn::ngc::RegexNfaState* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D8460
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D6E80___18
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D858C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D8600_
{
    S_003D8600__0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_003D8600__0
{
    u8 unk0[0x8];
    nn::ngc::RegexNfaTransitionNode unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003D8600
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D8690_
{
    S_003D8690__0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_003D8690__0
{
    u8 unk0[0x8];
    nn::ngc::RegexNfaTransitionNode unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003D8690
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D874C_
{
    S_003D874C__0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_003D874C__0
{
    u8 unk0[0x8];
    nn::ngc::RegexNfaTransitionNode unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003D874C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D88D8_
{
    nn::ngc::RegexDfaStateNode* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003D8A50
{
    nn::ngc::RegexDfaStateNode* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_003D8A50_0_18
{
    S_003D8A50_0_18_0* unk0; // 0
    S_003D8A50_0_18* unk4; // 4
    nn::ngc::RegexNfaTransition unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_003D8A50_0_18_8
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_003D9234
{
    nn::ngc::RegexDfaStateNode* unk0; // 0
};

// 0x18 bytes, as far as is known
class nn::ngc::RegexDfaBuilder
{
public:
    RegexDfaBuilder(); // 003D974C
    void addEpsilonClosure(u8* nfaStates); // 003D89CC
    bool collectTransitions(nn::ngc::RegexDfaStateNode** state); // 003D9234
    bool buildCharTransitions(nn::ngc::RegexDfaStateNode** state); // 003D8F84
    bool buildCharSetTransitions(nn::ngc::RegexDfaStateNode** state); // 003D8A50
    bool buildAnchorTransitions(nn::ngc::RegexDfaStateNode** state); // 003D930C
    bool build(nn::ngc::RegexPool* pool, nn::ngc::RegexNfaState** states, nn::ngc::RegexNfaState** acceptState); // 003D94F0

    nn::ngc::RegexPool* mPool; // 0
    nn::ngc::RegexDfaStateNode* mLastState; // 4
    nn::ngc::RegexDfaStateNode* mFirstState; // 8
    nn::ngc::RegexPool* mStatePool; // C
    u32 mNfaStateCount; // 10
    nn::ngc::RegexNfaState** mNfaStates; // 14
};

// 0x4 bytes, as far as is known
struct S_003D94F0_
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
class nn::ngc::RegexRange
{
public:
    nn::ngc::RegexRange* mPrev; // 0
    nn::ngc::RegexRange* mNext; // 4
    u16 mFirst; // 8
    u16 mLast; // A
};

// 0x4 bytes, as far as is known
struct S_003DA3F4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003DA6F0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006EFD44_24
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0xf800 bytes, as far as is known
struct S_003DA8D8
{
    u8 unk0[0xb000];
    S_C_006EFD44_24 unkB000; // B000
    u8 unkB004[0x47fc];
};

// 0x4 bytes, as far as is known
struct S_003DABC4_
{
    s32 unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_003DABC4
{
    S_003DABC4_0* unk0; // 0
    nn::fs::FileBase unk4; // 4
};

// 0x28 bytes, as far as is known
struct S_003DABC4_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_003DAEB4
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_003DB130_
{
    S_003DB130__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003DB130__0
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0067680C_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
class nn::ngc::RegexDfaTransition
{
public:
    RegexDfaTransition(); // 00676854
    void setChar(nn::ngc::RegexDfaStateNode** target, u16 character); // 0067683C
    void setCharSet(nn::ngc::RegexDfaStateNode** target, nn::ngc::RegexPool* pool); // 00676824
    void setAnchor(nn::ngc::RegexDfaStateNode** target, u8 anchor); // 0067680C
    bool accepts(s32 character); // 0068FB40

    nn::ngc::RegexDfaStateNode* mTarget; // 0
    RegexTransitionKind mKind; // 4
    u8 unk5[0x1];
    u16 mValue; // 6
    nn::ngc::RegexCharSet mCharSet; // 8
};

// 0x4 bytes, as far as is known
struct S_00676824_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0067683C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00676878_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_006769D8_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_006769F0_
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_003D5820_4_C
{
    u8 unk0[0x4];
    S_003D5820_4_C* unk4; // 4
    nn::ngc::RegexDfaTransition unk8; // 8
};

// 0xc bytes, as far as is known
struct S_003D59C0__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x10 bytes, as far as is known
class nn::ngc::RegexToken
{
public:
    nn::ngc::RegexToken* mPrev; // 0
    nn::ngc::RegexToken* mNext; // 4
    RegexTokenType mType; // 8
    u8 unk9[0x1];
    u16 mValue; // A
    u16 mMax; // C
    u8 unkE[0x2];
};

// 0x6 bytes, as far as is known
struct S_003D5D38_C
{
    u16 unk0; // 0
    u16 unk2; // 2
    u16 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003D6290_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003D63E4_10
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_003D66F8__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x1];
    u16 unkA; // A
};

// 0x9 bytes, as far as is known
struct S_003D6914__0
{
    u8 unk0[0x8];
    u8 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003D6914_10
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
class nn::ngc::RegexPool
{
public:
    RegexPool(); // 003DA5D8
    void initialize(void* work); // 001164D4
    void* alloc(s32 blockCount); // 003DA498
    void free(void* block, s32 blockCount); // 003DA464

    u8* mUsed; // 0
    u8* mBlocks; // 4
    u32 mNext; // 8
};

// 0x18 bytes, as far as is known
class nn::ngc::RegexNfaState
{
public:
    nn::ngc::RegexNfaState* mPrev; // 0
    nn::ngc::RegexNfaState* mNext; // 4
    nn::ngc::RegexNfaTransitionNode* mLastTransition; // 8
    nn::ngc::RegexNfaTransitionNode* mFirstTransition; // C
    nn::ngc::RegexPool* mPool; // 10
    s32 mIndex; // 14
};

// 0xc bytes, as far as is known
struct S_003D7C6C_0
{
    u8 unk0[0x4];
    S_003D7C6C_0* unk4; // 4
    u8 unk8[0x2];
    u16 unkA; // A
};

// 0x8 bytes, as far as is known
struct S_003D7F98_0
{
    u8 unk0[0x4];
    S_003D7F98_0* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_003D80DC_0
{
    u8 unk0[0x4];
    S_003D80DC_0* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_003D8164_0
{
    u8 unk0[0x4];
    S_003D8164_0* unk4; // 4
};

// 0x1c bytes, as far as is known
struct S_003D81CC___0_C
{
    S_003D81CC___0_C_0* unk0; // 0
    S_003D81CC___0_C_4* unk4; // 4
    nn::ngc::RegexNfaTransition unk8; // 8
};

// 0xc bytes, as far as is known
struct S_003D81CC_0
{
    u8 unk0[0x4];
    S_003D81CC_0* unk4; // 4
    u8 unk8[0x2];
    u16 unkA; // A
};

// 0x30 bytes, as far as is known
class nn::ngc::RegexDfaStateNode
{
public:
    nn::ngc::RegexDfaStateNode* mPrev; // 0
    nn::ngc::RegexDfaStateNode* mNext; // 4
    nn::ngc::RegexDfaState mState; // 8
};

// 0x1c bytes, as far as is known
class nn::ngc::RegexDfaTransitionNode
{
public:
    nn::ngc::RegexDfaTransitionNode* mPrev; // 0
    nn::ngc::RegexDfaTransitionNode* mNext; // 4
    nn::ngc::RegexDfaTransition mTransition; // 8
};

// 0x8 bytes, as far as is known
struct S_003D8A50_0_18_0
{
    u8 unk0[0x4];
    S_003D8A50_0_18* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003D94F0
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00116428
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class nn::ngc::RegexSimpleMatcher
{
public:
    RegexSimpleMatcher(); // 003D6E70
    bool matchChars(nn::ngc::RegexToken** token, s32 start, s32 count); // 003D6A98
    RegexSimpleMatch match(nn::ngc::RegexLexer* lexer, const char16* text); // 003D6B50

    const char16* mText; // 0
    u32 mLength; // 4
};

// 0x4 bytes, as far as is known
struct S_003DA934
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003DA934_
{
    const char* unk0; // 0
};

// 0x2 bytes, as far as is known
struct S_003DB130
{
    u8 unk0; // 0
    u8 unk1; // 1
};

// 0x8 bytes, as far as is known
struct S_003DA6F0_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Checks words against the list of forbidden words of the system's archive "ngword:".
// 0x34 bytes, as far as is known
class nn::ngc::ProfanityFilter
{
public:
    ProfanityFilter(); // 003DAE18
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 checkProfanityWords(u32* results, s32 patternList, const char16**words, u32 count); // 003DA934 v14
    s32 func_003D25A0(); // 003D25A0
    void checkWithPattern(u32* results, const char16* pattern, s32 length, const char16**words, u32 count); // 003DA6F0
    s32 checkWithPatternFile(u32* results, S_003DABC4* stream, const char16**words, u32 count); // 003DABC4
    bool hasAtSign(const char16* text, s32 length); // 003DAE68
    void getPatternLists(ProfanityPatternList* patternLists, s32* count); // 003DB130
    s32 checkArguments(u32* results, const char16**words, u32 count); // 0056463C
    s32 initialize(void* workMemory); // 003DA8D8
    void finalize(); // 003DADBC
    s32 mountArchive(); // 003DAB28

    u8 unk4[0x14];
    bool mHasMemoryBlock; // 18
    bool mIsArchiveMounted; // 19
    bool mSkipsAtSignCheck; // 1A
    ProfanityPatternList mPatternList; // 1B
    void* mWorkMemory; // 1C
    u8* mRegexWork; // 20
    const char16* mPatternText; // 24
    u8* mArchiveWork; // 28
    u16* mWords; // 2C
    u8 unk30; // 30
    u8 unk31[0x3];
};

void func_001163A0(nn::fnd::DateTimeParameters* a0, nn::fnd::DateTimeParameters* a1, s32 a2); // 001163A0
void __aeabi_memmove4(void* to, void* from, u32 size); // 00116428
s32 func_001164A8(s32 a0, s32 a1, s32 a2); // 001164A8
void func_001164C4(s32 a0, s32 a1, s32 a2); // 001164C4
s32 mountContentArchive(const char* name, s32 mediaType, s32 programIdLow, s32 programIdHigh, s32 index, s32 maxFile, s32 maxDirectory, void* workMemory, s32 workMemorySize, bool useCache); // 003C7AEC
s32 calculateArchiveWorkSize(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 maxFile, s32 maxDirectory); // 003C7EC0
s32 createContentArchive(S_003C8BF0_* out, ContentArchiveInfo* info, s32 maxFile, s32 maxDirectory, s32 workMemory, s32 workMemorySize, bool useCache); // 003C8BF0
namespace nn { namespace ngc { void createRegexNfaState(nn::ngc::RegexNfaState** state, nn::ngc::RegexNfaBuilder* builder); } } // 003D6F78
namespace nn { namespace ngc { void findOrCreateRegexDfaState(nn::ngc::RegexDfaStateNode** state, nn::ngc::RegexDfaBuilder* builder, u8* nfaStates); } } // 003D88D8
namespace nn { namespace ngc { void findRegexStateCopy(nn::ngc::RegexStateMapNode** node, nn::ngc::RegexNfaStateCopier* copier, nn::ngc::RegexNfaState** original); } } // 003DA324
namespace nn { namespace ngc { s32 findRegexCharClass(const char16* text, s32 length, s32* nameLength); } } // 003DA3F4
s32 countNumbers(const char16* text); // 003DA5EC
void normalizeWord(u16* out, s32 size, const char16* word); // 003DAEB4
