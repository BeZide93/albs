#pragma once

#include "Library/Net/RegexCharSet.hpp"
#include "Library/RegexTransitionKind.hpp"
#include "Types.hpp"

namespace nn { namespace ngc { class RegexNfaState; } }
namespace nn { namespace ngc { class RegexNfaTransition; } }
namespace nn { namespace ngc { class RegexPool; } }

// 0x14 bytes, as far as is known
class nn::ngc::RegexNfaTransition
{
public:
    RegexNfaTransition(); // 00676A20
    ~RegexNfaTransition(); // 00676A44
    bool copyFrom(nn::ngc::RegexNfaTransition* other, nn::ngc::RegexNfaState** target, nn::ngc::RegexPool* pool); // 00676878
    bool copyFrom(nn::ngc::RegexNfaTransition* other, nn::ngc::RegexPool* pool); // 006769A8
    void setEpsilon(nn::ngc::RegexNfaState** target); // 006769C4
    void setChar(nn::ngc::RegexNfaState** target, u16 character); // 00676A08
    void setCharSet(nn::ngc::RegexNfaState** target, nn::ngc::RegexPool* pool); // 006769F0
    void setAnchor(nn::ngc::RegexNfaState** target, u8 anchor); // 006769D8
    bool accepts(s32 character); // 0068FBAC

    nn::ngc::RegexNfaState* mTarget; // 0
    RegexTransitionKind mKind; // 4
    u8 unk5[0x1];
    u16 mValue; // 6
    nn::ngc::RegexCharSet mCharSet; // 8
};
