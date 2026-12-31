#include "Actor/EventPlayer.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Library/CompareText.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void DemoMgr::fadeActorEffect(s32 actorIndex, const sead::SafeString& name)
{
    DemoActor* actor = mActors[safeIndex(actorIndex, 16)];
    if (actor) {
        EventPlayer* eventPlayer_ = actor->getEventPlayer();
        const char* assetName = name.cstr();
        if (eventPlayer_->mEffects) {
            sead::OffsetListHead* events = &eventPlayer_->mEffects->mEvents;
            s32 nodeOffset = events->mOffset;
            s32 event = (s32)((u8*)events->mStartEnd.mNext + -nodeOffset);
            while (event != (s32)((u8*)events + -nodeOffset)) {
                bool v2 = isEqual(assetName, (const char*)field<s32>(field<s32>(event, 0x8), 0x4));
                if (v2) {
                    s32 emitterSet = field<s32>(event, 0x20);
                    if (emitterSet != 0 && field<s32>(event, 0x24) == field<s32>(emitterSet, 0xC) && field<s32>(emitterSet, 0x4) > 0) field<u8>(emitterSet, 0x280) = 1;
                    field<s32>(event, 0x3C) = field<s32>(event, 0x3C) & ~4 | 8;
                }
                event = field<s32>(event, nodeOffset + 0x4) - nodeOffset;
            }
        }
    }
}
