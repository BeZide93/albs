#include "Sound/SoundArchiveStringBlock.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Goes down the tree: each step looks at one bit of the name, and only the name at the end is compared.
s32 nw::snd::internal::SoundArchiveStringBlock::getItemId(s32 section, const char* name)
{
    s32 leftIndex2;
    s32 leftNode2;
    s32 itemId;
    s64 q1;
    s32 tree = (s32)((u32)section > 1 ? NULL : (u8*)this + field<s32>(this, section * 8 + 0x4));
    const char* nodeName = NULL;
    s32 rootIndex = field<s32>(tree, 0x0);
    s32 nodeFlags = field<s32>(tree, 0x4);
    if ((u32)rootIndex < (u32)nodeFlags) {
        s32 node = tree + rootIndex * 0x14 + 8;
        s32 stringLength = getStringLength(name);
        nodeFlags = field<u16>(node, 0x0);
        if ((nodeFlags & 1) == 0) {
            for (;;) {
                u16 bit = field<u16>(node, 0x2);
                if ((s32)(bit >> 3) >= stringLength) {
                    leftIndex2 = field<s32>(node, 0x4);
                    leftNode2 = tree + leftIndex2 * 0x14;
                    nodeFlags = field<u16>(leftNode2, 0x8);
                    node = leftNode2 + 8;
                    if ((nodeFlags & 1) != 0) break;
                } else if (((s8)name[(bit >> 3)] & lsl(1, 7 - (bit & 7))) != 0) {
                    s32 rightIndex = field<s32>(node, 0x8);
                    leftNode2 = tree + rightIndex * 0x14;
                    nodeFlags = field<u16>(leftNode2, 0x8);
                    node = leftNode2 + 8;
                    if ((nodeFlags & 1) != 0) break;
                } else {
                    leftIndex2 = field<s32>(node, 0x4);
                    leftNode2 = tree + leftIndex2 * 0x14;
                    nodeFlags = field<u16>(leftNode2, 0x8);
                    node = leftNode2 + 8;
                    if ((nodeFlags & 1) != 0) break;
                }
            }
        }
        s32 leaf = node + 0xC;
        if (leaf != 0) {
            s32 stringIndex = field<s32>(leaf, 0x0);
            if (stringIndex != -1) {
                s32 stringTableOffset = mStringTableOffset;
                if ((s32)((u8*)this + stringTableOffset) != 0) nodeName = (const char*)((u8*)this + stringTableOffset + field<s32>(this, stringTableOffset + stringIndex * 12 + 0x8));
            }
            q1 = ((s64 (*)(void*, void*))&func_0010FBAC)((void*)name, (void*)nodeName);
            s32 difference = (s32)q1;
            nodeFlags = (s32)(q1 >> 32);
            if (difference == 0) {
                itemId = field<s32>(leaf, 0x4);
                return itemId;
            }
        }
    }
    itemId = -1;
    return itemId;
}

const char* nw::snd::internal::SoundArchiveStringBlock::getString(s32 index)
{
    s32 string;
    if (index == -1) {
        string = 0;
    } else {
        s32 stringTableOffset = mStringTableOffset;
        string = (s32)((u8*)this + stringTableOffset);
        if ((s32)((u8*)this + stringTableOffset) != 0) string = string + field<s32>(string, index * 12 + 0x8);
    }
    return (const char*)string;
}
