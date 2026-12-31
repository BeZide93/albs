#include "Sound/TaskManager.hpp"

#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nw::snd::internal::TaskManager::cancelTaskByIdImpl(u32 id)
{
    mLock.enter();
    for (s32 i = 0; (u32)i < 3; i++) {
        nw::ut::internal::LinkListImpl* linkListImpl = (nw::ut::internal::LinkListImpl*)((u8*)this + (u8)i * 12);
        nw::ut::internal::LinkListNode* next = linkListImpl->mNode.mNext;
        for (;;) {
            nw::ut::internal::LinkListNode* linkListNode = next;
            if (next == &linkListImpl->mNode) break;
            nw::ut::internal::LinkListNode* linkListNode2 = next;
            next = linkListNode->mNext;
            if (field<s32>(linkListNode, 0x14) == (s32)id) {
                linkListImpl->eraseNode(linkListNode);
                field<u8>(linkListNode2, 0x10) = 4;
                ((nn::os::LightEvent*)((u8*)linkListNode2 + 0x8))->signal();
            }
        }
    }
    mLock.leave();
}

void nw::snd::internal::TaskManager::waitForTask()
{
    mIsWaitCanceled = false;
    while (!getNextTask(2, false) && !getNextTask(1, false) && !getNextTask(0, false) && !mIsWaitCanceled && mQueue.pop() != 0) {
    }
}

nw::snd::internal::TaskManager* nw::snd::internal::TaskManager::destruct()
{
    mQueue.finalize();
    mQueue.destruct();
    return this;
}

void nw::snd::internal::ThreadStack::finalize()
{
    mAddress = 0;
    mSize = 0;
}

nw::snd::internal::ThreadStack* nw::snd::internal::ThreadStack::destruct()
{
    finalize();
    return this;
}
