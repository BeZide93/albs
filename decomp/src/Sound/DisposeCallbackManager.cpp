#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::DisposeCallbackManager::dispose(void* start, u32 size)
{
    nw::ut::internal::LinkListNode* node;
    nw::ut::internal::LinkListNode* nextNode;
    if ((sDisposeCallbackManagerGuard & 1) != 0) {
        node = data_007A87DC;
        if ((sDisposeCallbackManagerGuard & 1) != 0) goto L23;
    } else if (__cxa_guard_acquire(&sDisposeCallbackManagerGuard) == 0) {
        node = data_007A87DC;
        if ((sDisposeCallbackManagerGuard & 1) != 0) goto L23;
    } else {
        data_007A87DC = (nw::ut::internal::LinkListNode*)&data_007A87DC;
        data_007A87E0 = (nw::ut::internal::LinkListNode*)&data_007A87DC;
        sDisposeCallbackManager.mCallbackList.mCount = 0;
        node = data_007A87DC;
        if ((sDisposeCallbackManagerGuard & 1) != 0) goto L23;
    }
    if (__cxa_guard_acquire(&sDisposeCallbackManagerGuard) != 0) {
        data_007A87DC = (nw::ut::internal::LinkListNode*)&data_007A87DC;
        data_007A87E0 = (nw::ut::internal::LinkListNode*)&data_007A87DC;
        sDisposeCallbackManager.mCallbackList.mCount = 0;
    }
L23:;
    if ((s32)node != (s32)&data_007A87DC) {
        do {
            nw::ut::internal::LinkListNode* callbackNode = node;
            s32 callbackTable = field<s32>(node, -0x4);
            node = node->mNext;
            ((void (*)(s32, s32, s32))field<s32>(callbackTable, 0x8))((s32)((u8*)callbackNode + -0x4), (s32)start, (s32)((u8*)start + size));
            nextNode = node;
            if ((sDisposeCallbackManagerGuard & 1) == 0 && __cxa_guard_acquire(&sDisposeCallbackManagerGuard) != 0) {
                data_007A87DC = (nw::ut::internal::LinkListNode*)&data_007A87DC;
                data_007A87E0 = (nw::ut::internal::LinkListNode*)&data_007A87DC;
                sDisposeCallbackManager.mCallbackList.mCount = 0;
            }
        } while ((s32)nextNode != (s32)&data_007A87DC);
    }
}
