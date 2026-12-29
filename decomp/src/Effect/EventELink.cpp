#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void xlink::EventELink::killEmitterSet()
{
    xlink::EventELink* self = this;
    nw::eft::EmitterSet* emitterSet = self->mEffect.mEmitterSet;
    if (emitterSet) {
        self = (xlink::EventELink*)self->mEffect.mCreateId;
        if ((u32)(s32)self == (u32)emitterSet->mCreateId) {
            self = (xlink::EventELink*)emitterSet;
            if (emitterSet->mEmitterNum > 0) ((nw::eft::EmitterSet*)self)->kill();
        }
    }
}

xlink::EventELink::EventELink()
{
    unk0 = 0;
    unk4 = 0.0f;
    mUser = NULL;
    mId = 0;
    mEffect.mEmitterSet = NULL;
    mColor[0] = cColorElementMin;
    mColor[1] = cColorElementMin;
    mColor[2] = cColorElementMin;
    f32 cColorElementMax2 = cColorElementMax;
    field<s32>(this, 0x38) = 0;
    mColor[3] = cColorElementMax2;
    mFlags = 0;
}

void xlink::HandleELink::fade()
{
    xlink::EventELink* event = mEvent;
    if (event && event->mId == mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
}
