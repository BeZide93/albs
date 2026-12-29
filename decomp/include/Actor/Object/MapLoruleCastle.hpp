#pragma once

#include "Field/MapField.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class FieldAreaInfo;
class MapLoruleCastle;
struct S_001B975C;
struct S_002C43F8_590;
struct S_002C44E8;
struct S_002C44E8_580;
struct S_002C44E8_584;
struct S_002C44E8_588;
struct S_MapLoruleCastle_568;

// 0x8 bytes, as far as is known
struct S_001B975C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x59c bytes, as far as is known
struct S_002C44E8
{
    s32 unk0; // 0
    u8 unk4[0x2dc];
    s32 unk2E0; // 2E0
    u8 unk2E4[0x3c];
    s32 unk320; // 320
    u8 unk324[0x30];
    StateMachineBase* unk354; // 354
    u8 unk358[0x2];
    u16 unk35A; // 35A
    u8 unk35C[0x1d4];
    s32 unk530; // 530
    u8 unk534[0x34];
    StateMachine<MapLoruleCastle> unk568; // 568
    s32 unk58C; // 58C
    s32 unk590; // 590
    s32 unk594; // 594
    f32 unk598; // 598
};

// 0x18 bytes, as far as is known
struct S_002C44E8_580
{
    s32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x10];
};

// 0x4 bytes, as far as is known
struct S_MapLoruleCastle_568
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002C43F8_590
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_002C44E8_588
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_002C44E8_584
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// The area of Lorule Castle in its cutscene: the sky (m_Demo_u_Castle_vr) can fade away.
// 0x59c bytes
class MapLoruleCastle : public MapField
{
public:
    enum State {
        cState_Wait = 0,
        cState_ChangeSky = 1,
        cState_Hold = 2,
    };

    SEAD_RTTI_OVERRIDE(MapLoruleCastle, MapField);
    MapLoruleCastle(ActorParam* param); // 002C44E8
    ~MapLoruleCastle(); // 002C4980
    virtual void calc(); // 004ECF84 v1C
    void enterWait(); // 002C43B8
    void executeWait(); // 002C44E4
    void enterChangeSky(); // 002C4498
    void executeChangeSky(); // 002C43F8
    void enterHold(); // 002C4378
    void executeHold(); // 002C44E0
    void startChangeSky(s32 frameNum); // 002C44C4

    StateMachine<MapLoruleCastle> mStateMachine; // 568
    s32 mSkyMaterial; // 58C
    s32 mFrame; // 590
    s32 mFrameNum; // 594
    f32 mRate; // 598
};

FieldAreaInfo* findFieldAreaInfo(const sead::SafeString& name); // 001B975C
void switchSlitMeshes(ActorModel* model); // 004D18B4

extern s32 data_006F5990;
