#pragma once

#include "Actor/Actor.hpp"
#include "Actor/EventPlayer.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class MojLightHole;
struct S_0065B8F0;
struct S_0065B8F0_18;
struct S_0065B8F0_20;
struct S_MojLightHole_418;
struct S_MojLightHole_424;
struct S_MojLightHole_42C;

// 0x2c bytes, as far as is known
struct S_MojLightHole_418
{
    u8 unk0[0x24];
    sead::SafeString unk24; // 24
};

// 0x8 bytes, as far as is known
struct S_MojLightHole_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojLightHole_424
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x24 bytes, as far as is known
struct S_0065B8F0
{
    s32 unk0; // 0
    s8 unk4; // 4
    u8 unk5; // 5
    u8 unk6[0x2];
    s32 unk8; // 8
    s32 unkC; // C
    EventPlayer* unk10; // 10
    s32 unk14; // 14
    S_0065B8F0_18* unk18; // 18
    u8 unk1C[0x4];
    S_0065B8F0_20* unk20; // 20
};

// 0x8 bytes, as far as is known
struct S_0065B8F0_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0065B8F0_18
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Place where light falls in from above once its flag is on; only an effect.
// 0x430 bytes
class MojLightHole : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Light = 1,
    };

    SEAD_RTTI_OVERRIDE(MojLightHole, Actor);
    MojLightHole(ActorParam* param); // 001C1A04
    ~MojLightHole(); // 001C1DD8
    virtual void calc(); // 001C19FC v1C
    virtual void onEventCalc(Event* event); // 001C188C v28
    void enterWait(); // 001C1884
    void executeWait(); // 001C1A00
    void enterLight(); // 001C1888
    void executeLight(); // 001C1880

    StateMachine<MojLightHole> mStateMachine; // 40C
};
