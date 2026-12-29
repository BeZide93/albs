#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/SystemELink.hpp"
#include "Effect/UserResourceELink.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Raw.hpp"
#include "Sound/ResourceBuffer.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Types.hpp"

void xlink::UserInstanceELink::searchAsset(xlink::LocatorELink* locator, const char* name)
{
    xlink::ResAssetSetELink* resAssetSetELink = mResource->mResource->searchSet(name);
    if (resAssetSetELink) {
        locator->mSet = resAssetSetELink;
    } else {
        locator->mSet = NULL;
    }
    locator->mAsset = NULL;
    locator->mTrigger = NULL;
    locator->mActionSlot = NULL;
}

s32 EffectNameTable::find(const char* name)
{
    s32 entry;
    s32 i = 0;
    if (mNum > 0) {
        for (;;) {
            entry = (s32)((u8*)mEntries + i * 8);
            if (func_0010FBAC((const char*)field<s32>(entry, 0x0), name) == 0) break;
            i++;
            if (mNum <= i) return -1;
        }
        return field<s32>(entry, 0x4);
    }
    return -1;
}

xlink::ResUserHeaderELink* xlink::ResourceBuffer::searchUser(const char* name)
{
    s32 v2c;
    s32 v30;
    xlink::SystemELink* system;
    const char* message;
    xlink::UserResourceNodeELink* userResourceNodeELink;
    s32 error;
    s32 j;
    void* resources;
    s32 i = 0;
    if (mResourceNum > 0) {
        for (;;) {
            resources = mResources[i];
            if (resources) {
                if (field<u8>(resources, 0x0) == 0x65 && field<u8>(resources, 0x1) == 0x66 && field<u8>(resources, 0x2) == 0x6C && field<u8>(resources, 0x3) == 0x6B) {
                    s32 v = field<s32>(resources, 0x4);
                    if (v == 9) {
                        j = 0;
                        s32 nameTable = (s32)((u8*)resources + field<s32>(resources, 0xC));
                        if (field<s32>(resources, 0x8) <= 0) goto L3A;
                        while (func_0010FBAC((const char*)(field<s32>(resources, j * 8 + 0x14) + nameTable), name) != 0) {
                            j++;
                            if (field<s32>(resources, 0x8) <= j) goto L3A;
                        }
                        return (xlink::ResUserHeaderELink*)((u8*)resources + field<s32>(resources, j * 8 + 0x10));
                    }
                    v2c = v;
                    v30 = 9;
                    system = mSystem;
                    message = "current:%d data:%d";
                    userResourceNodeELink = NULL;
                    error = 7;
                } else {
                    system = mSystem;
                    message = "magic code must be 'eflk'";
                    userResourceNodeELink = NULL;
                    error = 6;
                }
                system->addError(error, userResourceNodeELink, message, v30, v2c);
            }
        L3A:;
            i++;
            if (mResourceNum <= i) return NULL;
        }
        return (xlink::ResUserHeaderELink*)((u8*)resources + field<s32>(resources, j * 8 + 0x10));
    }
    return NULL;
}

bool xlink::HandleELink::isAlive()
{
    xlink::EventELink* event = mEvent;
    if (event && event->mId == mId) {
        s32 flags = event->mFlags;
        if ((flags & 4) == 0 && (flags & 64) == 0) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) return false;
        }
        return true;
    }
    return false;
}
