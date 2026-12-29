#pragma once


namespace nn { namespace ngc { class RegexNfaTransitionList; } }
namespace nn { namespace ngc { class RegexNfaTransitionNode; } }
namespace nn { namespace ngc { class RegexPool; } }

// 0xc bytes, as far as is known
class nn::ngc::RegexNfaTransitionList
{
public:
    nn::ngc::RegexNfaTransitionNode* mLast; // 0
    nn::ngc::RegexNfaTransitionNode* mFirst; // 4
    nn::ngc::RegexPool* mPool; // 8
};
