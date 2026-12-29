#pragma once

#include "Types.hpp"

namespace nn { namespace ngc { class RegexCharSet; } }
namespace nn { namespace ngc { class RegexPool; } }
namespace nn { namespace ngc { class RegexRange; } }

// 0xc bytes, as far as is known
class nn::ngc::RegexCharSet
{
public:
    bool addRange(u16 first, u16 last); // 003D9974
    bool add(nn::ngc::RegexCharSet* other); // 003D9B18
    bool invert(); // 003D9B60
    bool intersect(nn::ngc::RegexCharSet* other); // 003D9ECC
    bool subtract(nn::ngc::RegexCharSet* other); // 003D9770
    bool remove(s32 character); // 003D9888
    bool intersects(nn::ngc::RegexCharSet* other); // 005645D8
    bool addClass(s32 charClass); // 003DA38C

    nn::ngc::RegexRange* mLastRange; // 0
    nn::ngc::RegexRange* mFirstRange; // 4
    nn::ngc::RegexPool* mPool; // 8
};
