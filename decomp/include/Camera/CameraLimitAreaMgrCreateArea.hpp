#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class CameraLimitArea;
class CameraLimitAreaMgr;
class GameResource;
class H3dContents;
class MapRoom;
struct S_0016E9D4;
struct S_00394834_10;
struct S_00394834_18;
struct S_00394834_224;
namespace sead { class Heap; }

// 0x18 bytes, as far as is known
struct S_00394834_224
{
    u8 unk0[0x14];
    sead::IDisposer* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00394834_18
{
    S_0016E9D4* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00394834_10
{
    u8 unk0[0x4];
};

// How far the camera may go in each room, from Byaml/CameraLimitArea.byaml or from meshes in the room's model.
// 0x228 bytes, as far as is known
class CameraLimitAreaMgr
{
public:
    CameraLimitAreaMgr(); // 00394D28
    void clear(); // 00394794
    static void createInstance(sead::Heap* heap); // 003947D0
    CameraLimitArea* createArea(MapRoom* room, H3dContents* contents); // 00394834
    CameraLimitArea* createMeshArea(MapRoom* room, H3dContents* contents); // 00394BC4

    u8 unk0[0x10];
    sead::PtrArrayImpl mAreas; // 10
    void* mFreeAreas; // 1C
    void* mAreaWork; // 20
    s32 unk24; // 24
    u8 unk28[0xf8];
    s32 unk120; // 120
    void* mAreaBuffer[64]; // 124
    GameResource* mByaml; // 224
};
