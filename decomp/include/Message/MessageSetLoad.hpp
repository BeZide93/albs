#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class LMS_Message;
class MessageSet;
struct S_00490BD8_14;
namespace sead { class Heap; }

// The texts of one file, read by the message library.
// 0xc bytes, as far as is known
class MessageSet
{
public:
    bool getLabel(sead::BufferedSafeString* out, s32 index); // 0057EA10
    s32 getTextSize(s32 index); // 0057E9F4
    bool load(void* data, sead::Heap* heap); // 00490988

    u8 unk0[0x4];
    LMS_Message* mMessage; // 4
    u32 mTextNum; // 8
};

// 0x14 bytes, as far as is known
struct S_00490BD8_14
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

void freeMessageProjectMemory(void* memory); // 00490970
void* allocateMessageProjectMemory(s32 size); // 00490974
void freeMessageSetMemory(void* memory); // 00490A00
void* allocateMessageSetMemory(s32 size); // 00490A04
