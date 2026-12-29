#pragma once

#include "Actor/AreaLoad.hpp"
#include "Scene/ColorFade.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class CameraAnimPlayer;
class FileSelectBackground;
struct S_0029BF74_0;
struct S_0029BFA8;
struct S_0029BFC8;
struct S_0029C008_0;
struct S_0029C0A8;
struct S_0029C0A8_0;
struct S_0029C0B8;
struct S_0029C0B8_0;
struct S_0029C0B8_28;
struct S_0029C3D8_0;
struct S_0029C420;
struct S_0029C420_0;
class TaskFileSelect;

// Changes the map that is shown behind the title and the file selection.
// 0xfc bytes, as far as is known
class FileSelectBackground
{
public:
    FileSelectBackground(TaskFileSelect* task); // 0029C760
    void setFlags(StageLocation* location); // 0029BD88
    void setEventFlags(StageLocation* location); // 0029C430
    void executeSleep(); // 0029BCE4
    void executeWait(); // 0029C5C8
    void executeFadeOut(); // 0029BF74
    void executeChange(); // 0029BD08
    void enterPreFileChange(); // 0029C594
    void executePreFileChange(); // 0029C3D8
    void executeFileChange(); // 0029C008
    void enterWait(); // 0029BFC8
    void enterFadeOut(); // 0029C0B8
    void enterFadeOut2(); // 0029C3C4
    void executeFadeOut2(); // 0029BFA8
    void enterChange(); // 0029C0A8
    void enterFileChange(); // 0029C420

    TaskFileSelect* mTask; // 0
    StateMachine<FileSelectBackground> mStateMachine; // 4
    StageLocation* mLocations; // 28
    s32 mLocationNumMax; // 2C
    s32 mFirstLocation; // 30
    s32 mLocationNum; // 34
    StageLocation mLocationBuffer[10]; // 38
    ColorFade mFade; // B0
    bool mIsCameraFast; // E8
    u8 unkE9[0x13];
};

// 0xec bytes, as far as is known
struct S_0029BF74_0
{
    u8 unk0[0xe0];
    StageLocation unkE0; // E0
};

// 0x18 bytes, as far as is known
struct S_0029BFA8
{
    u8 unk0[0x4];
    StateMachineBase unk4; // 4
};

// 0xea bytes, as far as is known
struct S_0029BFC8
{
    u8 unk0[0xe9];
    u8 unkE9; // E9
};

// 0xf8 bytes, as far as is known
struct S_0029C008_0
{
    u8 unk0[0xf4];
    CameraAnimPlayer* unkF4; // F4
};

// 0x4 bytes, as far as is known
struct S_0029C0A8
{
    S_0029C0A8_0* unk0; // 0
};

// 0x145 bytes, as far as is known
struct S_0029C0A8_0
{
    u8 unk0[0x144];
    u8 unk144; // 144
};

// 0x38 bytes, as far as is known
struct S_0029C0B8
{
    S_0029C0B8_0* unk0; // 0
    u8 unk4[0x24];
    S_0029C0B8_28* unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
};

// 0x140 bytes, as far as is known
struct S_0029C0B8_0
{
    u8 unk0[0xe0];
    s32 unkE0; // E0
    s32 unkE4; // E4
    f32 unkE8; // E8
    u8 unkEC[0x50];
    s32 unk13C; // 13C
};

// 0xc bytes, as far as is known
struct S_0029C0B8_28
{
    s8 unk0; // 0
    u8 unk1[0x3];
    s32 unk4; // 4
    u8 unk8[0x4];
};

// 0xec bytes, as far as is known
struct S_0029C3D8_0
{
    u8 unk0[0xe0];
    StageLocation unkE0; // E0
};

// 0x4 bytes, as far as is known
struct S_0029C420
{
    S_0029C420_0* unk0; // 0
};

// 0x145 bytes, as far as is known
struct S_0029C420_0
{
    u8 unk0[0x144];
    u8 unk144; // 144
};
