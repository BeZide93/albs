#pragma once


namespace nw { namespace ut { namespace internal { class LinkListNode; } } }

// 0x8 bytes, as far as is known
class nw::ut::internal::LinkListNode
{
public:
    nw::ut::internal::LinkListNode* mNext; // 0
    nw::ut::internal::LinkListNode* mPrev; // 4
};
