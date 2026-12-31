#pragma once

#include "Actor/EventPlayer.hpp"
#include "Library/Color4fConstructor.hpp"

namespace nw { namespace eft { class EmitterSet; } }

// A set of emitters whose colors follow the light of the scene.
// 0x18 bytes, as far as is known
class LitEmitterSet
{
public:
    LitEmitterSet(); // 004C86E8

    EventPlayer* mPlayer; // 0
    nw::eft::EmitterSet* mEmitterSet; // 4
    sead::Color4f mColor; // 8
};
