#pragma once

#include "Actor/AreaChangeBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class AreaChangeClip;
class RoomExit;

// 0x28 bytes, as far as is known
class RoomExit
{
public:
    sead::Vector3f mPosition; // 0
    u8 unkC[0xc];
    s32 mAngle; // 18
    u16 unk1C; // 1C
    s16 mRoom; // 1E
    u16 unk20; // 20
    u16 unk22; // 22
    s32 unk24; // 24
};

// Where the edge of a room leads to the next one: the player goes on at the linked entrance that lies ahead.
// 0x424 bytes
class AreaChangeClip : public AreaChangeBase
{
public:
    AreaChangeClip(ActorParam* param) : AreaChangeBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaChangeClip, AreaChangeBase);
    ~AreaChangeClip(); // 002612E4
    virtual sead::SafeString* getEventPlayerName(); // 00539BD4 v48
    virtual void onPlayerTouch(); // 002611BC v4C

};
