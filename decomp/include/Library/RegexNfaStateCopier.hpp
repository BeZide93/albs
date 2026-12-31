#pragma once

#include "Library/Net/RegexNfaTransition.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_003DA0FC_30;
struct S_003DA0FC__0_8;
struct S_003DA0FC__30;
struct S_003DA0FC__38;
struct S_003DA0FC__4;
namespace nn { namespace ngc { class RegexNfaState; } }
namespace nn { namespace ngc { class RegexNfaStateCopier; } }
namespace nn { namespace ngc { class RegexPool; } }
namespace nn { namespace ngc { class RegexStateMapNode; } }

// 0x10 bytes, as far as is known
struct S_003DA0FC_30
{
    u8 unk0[0xc];
    nn::ngc::RegexNfaState* unkC; // C
};

// 0x10 bytes, as far as is known
struct S_003DA0FC__38
{
    u8 unk0[0xc];
    nn::ngc::RegexNfaState* unkC; // C
};

// 0x10 bytes, as far as is known
class nn::ngc::RegexStateMapNode
{
public:
    nn::ngc::RegexStateMapNode* mPrev; // 0
    nn::ngc::RegexStateMapNode* mNext; // 4
    nn::ngc::RegexNfaState* mOriginal; // 8
    nn::ngc::RegexNfaState* mCopy; // C
};

// 0x14 bytes, as far as is known
class nn::ngc::RegexNfaStateCopier
{
public:
    RegexNfaStateCopier(nn::ngc::RegexNfaState** states, nn::ngc::RegexPool* pool); // 003DA36C
    bool copy(nn::ngc::RegexNfaState** out, nn::ngc::RegexNfaState** start, nn::ngc::RegexNfaState** end); // 003DA0FC

    nn::ngc::RegexStateMapNode* mLastNode; // 0
    nn::ngc::RegexStateMapNode* mFirstNode; // 4
    nn::ngc::RegexPool* mPool; // 8
    nn::ngc::RegexNfaState** mStates; // C
    nn::ngc::RegexPool* mTransitionPool; // 10
};

// 0x1c bytes, as far as is known
struct S_003DA0FC__4
{
    u8 unk0[0x8];
    nn::ngc::RegexNfaTransition unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_003DA0FC__30
{
    u8 unk0[0x8];
    nn::ngc::RegexNfaTransition unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_003DA0FC__0_8
{
    S_003DA0FC__0_8* unk0; // 0
    S_003DA0FC__0_8* unk4; // 4
    nn::ngc::RegexNfaTransition unk8; // 8
};

namespace nn { namespace ngc { const char16* findRegexCaseVariants(s32 character); } } // 003DA0A0
