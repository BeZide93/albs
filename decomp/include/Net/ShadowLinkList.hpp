#pragma once

#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Types.hpp"

class ShadowLinkListSaveData;

// The twenty shadow Links that can wait on the field; the file select and the staff roll have one of their own.
// 0x504 bytes
class ShadowLinkList
{
public:
    ShadowLinkList(); // 0019CE50
    virtual void load(ShadowLinkListSaveData* data); // 0019CDBC v00
    ShadowLinkEntry* findEntry(s32 room); // 00527E00
    bool hasEntry(s32 room); // 00527E38
    bool hasEntries(); // 005843F0
    bool hasNewEntries(); // 005846E4

    ShadowLinkEntry mEntries[20]; // 4
};
