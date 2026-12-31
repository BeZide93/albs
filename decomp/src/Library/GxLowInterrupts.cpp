#include "Library/GxLowInterrupts.hpp"

#include "Library/Gfx/Command.hpp"
#include "Library/GxLowCommands.hpp"
#include "Library/OsLightEvent.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

void nn::gxlow::CTR::waitForInterrupt()
{
    sInterruptMgr->waitForInterrupt();
}

void nn::gxlow::CommandQueue::initialize(s32 address)
{
    s32 v2;
    mAddress = address;
    do {
        s32 address2 = mAddress;
        s32 v = ldrex(address2);
        if ((u8)v >= 0xF) v = v & ~0xFF | 0;
        v2 = strex(((v & ~0xFF00 | 0 & 0xFF00) & ~0xFF0000 | 0 & 0xFF0000) & 0xFFFFFF | 0, address2);
    } while (v2 != 0);
}

s32 nn::gxlow::CommandQueue::push(nn::gxlow::Command* command)
{
    s32 v;
    s32 address = mAddress;
    if (address == 0) {
        v = (s32)(s32)0xD8A02BF8;
    } else if (field<u8>(address, 0x1) >= 0xF) {
        v = (s32)(s32)0xD8A02A02;
    } else {
        s32 v2 = ldrex(address);
        s32 v3 = (u32)(v2 << 16) >> 0x18;
        s32 v4 = (u8)v2 + v3;
        s32 v5 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)v4)) >> 32) >> 3;
        s32 header = command->mHeader;
        s32 args2 = command->mArgs[0];
        s32 args3 = command->mArgs[1];
        s32 args4 = command->mArgs[2];
        s32 args = command->mArgs[3];
        s32 v6 = address + (v4 + (v5 - (v5 << 4))) * 32 + 32;
        s32 args5 = command->mArgs[4];
        s32 args6 = command->mArgs[5];
        field<s32>(v6, 0x1C) = command->mArgs[6];
        field<s32>(v6, 0x0) = header;
        field<s32>(v6, 0x4) = args2;
        field<s32>(v6, 0x8) = args3;
        field<s32>(v6, 0xC) = args4;
        field<s32>(v6, 0x10) = args;
        field<s32>(v6, 0x14) = args5;
        field<s32>(v6, 0x18) = args6;
        set_cp15<7, 10, 0, 4>(0);
        s32 v7 = (v3 + 1) * 0x100 & 0xFF00 | v2 & ~0xFF00;
        for (;;) {
            s32 v8 = strex(v7, mAddress);
            if (v8 == 0) break;
            s32 v11 = ldrex(mAddress);
            v7 = ((s32)((u32)(v11 << 16) >> 0x18) + 1) * 0x100 & 0xFF00 | v11 & ~0xFF00;
        }
        if ((s32)((u32)(v7 << 16) >> 0x18) == 1) nn::gxlow::cmdTriggerCmdReqQueue(nn::gxlow::getSession());
        v = 0;
    }
    return v;
}
