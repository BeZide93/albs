#pragma once

#include "Types.hpp"

struct S_00676A08;
struct S_00676AA0_;
namespace nn { namespace ngc { class RegexNfaTransitionList; } }
namespace nn { namespace ngc { class RegexNfaTransitionNode; } }

// 0x4 bytes, as far as is known
struct S_00676A08
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00676AA0_
{
    nn::ngc::RegexNfaTransitionNode* unk0; // 0
};

namespace nn { namespace ngc { void addRegexNfaTransition(nn::ngc::RegexNfaTransitionNode** node, nn::ngc::RegexNfaTransitionList* transitions); } } // 00676AA0
