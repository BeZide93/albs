#pragma once

#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

namespace nw { namespace ut { namespace internal { class LinkListImpl; } } }

// 0xc bytes, as far as is known
class nw::ut::internal::LinkListImpl
{
public:
    void erase(nw::ut::internal::LinkListNode* node); // 00111EF0
    void insert(nw::ut::internal::LinkListNode* at, nw::ut::internal::LinkListNode* node); // 00112364
    void eraseNode(nw::ut::internal::LinkListNode* node); // 003E696C
    void eraseRange(nw::ut::internal::LinkListNode* begin, nw::ut::internal::LinkListNode* end); // 003E69B8

    u32 mCount; // 0
    nw::ut::internal::LinkListNode mNode; // 4
};

namespace nw { namespace snd { namespace internal { namespace driver { void constructFxList(nw::ut::internal::LinkListImpl* list); } } } } // 00676B64
namespace nw { namespace snd { void constructSoundList(nw::ut::internal::LinkListImpl* list); } } // 00676B7C
namespace nw { namespace snd { void constructStreamSoundList(nw::ut::internal::LinkListImpl* list); } } // 00676B94
namespace nw { namespace snd { void constructSequenceSoundList(nw::ut::internal::LinkListImpl* list); } } // 00676BAC
namespace nw { namespace snd { namespace internal { void constructTaskList(nw::ut::internal::LinkListImpl* list); } } } // 00676BC4
namespace nw { namespace snd { void constructWaveSoundList(nw::ut::internal::LinkListImpl* list); } } // 00676BDC
