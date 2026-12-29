#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 sSortedPriorityListsGuard;
extern nw::ut::internal::LinkListImpl sSortedPriorityLists[128];

void nw::snd::SoundPlayer::sortPriorityList(bool isReverse)
{
    nw::ut::internal::LinkListImpl* linkListImpl2;
    nw::ut::internal::LinkListNode* linkListNode;
    nw::ut::internal::LinkListNode* linkListNode2;
    if (mPriorityList.mCount >= 2) {
        if ((sSortedPriorityListsGuard & 1) == 0 && __cxa_guard_acquire(&sSortedPriorityListsGuard) != 0) __aeabi_vec_ctor_nocookie_nodtor((void*)sSortedPriorityLists, (void*)&nw::snd::constructSoundList, 0xC, 128);
        while ((s32)mPriorityList.mCount != 0) {
            nw::ut::internal::LinkListNode* next2 = mPriorityList.mNode.mNext;
            mPriorityList.eraseNode(next2);
            s32 priority = usat<7>(field<u8>(next2, -0x6B) + field<s32>(next2, -0xB4));
            nw::ut::internal::LinkListImpl* linkListImpl3 = &sSortedPriorityLists[priority];
            linkListImpl3->insert(&linkListImpl3->mNode, next2);
        }
        s32 i = 0;
        for (;;) {
            s32 listOffset = i * 3;
            if (((s32*)&sSortedPriorityLists)[listOffset] == 0) {
                i++;
                if (i >= 128) break;
            } else {
                nw::ut::internal::LinkListImpl* linkListImpl = (nw::ut::internal::LinkListImpl*)((listOffset << 2) + (s32)sSortedPriorityLists);
                if (!isReverse) {
                    nw::ut::internal::LinkListNode* next = linkListImpl->mNode.mNext;
                    linkListImpl->eraseNode(next);
                    linkListImpl2 = &mPriorityList;
                    linkListNode = &mPriorityList.mNode;
                    linkListNode2 = next;
                } else {
                    nw::ut::internal::LinkListNode* prev = linkListImpl->mNode.mPrev;
                    linkListImpl->eraseNode(prev);
                    linkListImpl2 = &mPriorityList;
                    linkListNode = &mPriorityList.mNode;
                    linkListNode2 = prev;
                }
                linkListImpl2->insert(linkListNode, linkListNode2);
            }
        }
    }
}

void nw::snd::SoundPlayer::setFxSend(s32 bus, f32 send)
{
    mFxSend[bus] = send;
}
