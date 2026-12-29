#include "Menu/MenuMgrPinRecord.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinRecord.hpp"
#include "Message/FlowFileEntryCreate.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void FlowFileEntry::copyFrom(S_004FC5F8* other)
{
    mName = (sead::SafeString*)other->unk0;
    mArchive = other->unk4;
}

PinRecord* MenuMgr::setPinRecord(s32 isLightWorld, s32 index, PinRecord* record)
{
    s32 v = (s32)((u8*)this + index * 6);
    if (isLightWorld == 0) {
        copySixBytes((void*)(v + 0x1AE), record);
        return (PinRecord*)(v + 0x1AE);
    }
    copySixBytes((void*)(v + 0x136), record);
    return (PinRecord*)(v + 0x136);
}

// The assignment of all structs of this size: pins, the state of ADPCM sounds, spawn requests.
void copySixBytes(void* out, void* in)
{
    field<s32>(out, 0x0) = field<s32>(in, 0x0);
    field<u16>(out, 0x4) = field<u16>(in, 0x4);
}
