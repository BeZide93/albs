#pragma once

#include "Raw.hpp"
#include "Resource/DirectResource.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class GameDrawVisitor;
class GameResource;
class MapRoom;
class PaneBatch;
class PaneBatchVisitor;
class PartsPane;
struct S_00437244_C;
struct S_00437244_C_0;
struct S_0043729C_C;
struct S_0043729C_C_0;
struct S_004372F4_C;
struct S_004372F4_C_0;
struct S_00437438_4;
struct S_00437560_4;
struct S_00725B44;
namespace nngx { class Command; }
namespace nw { namespace lyt { class Bounding; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class Parts; } }
namespace nw { namespace lyt { class Picture; } }
namespace nw { namespace lyt { class TextBox; } }
namespace nw { namespace lyt { class Window; } }
namespace sead { class Heap; }

// Like nw::lyt::DrawVisitor, but parts that look the same are drawn in one go, when their leader comes.
// 0x10 bytes, as far as is known
class GameDrawVisitor
{
public:
    bool visitPane(nw::lyt::Pane* pane); // 0043736C
    bool visitBounding(nw::lyt::Bounding* bounding); // 0043734C
    bool visitPicture(nw::lyt::Picture* picture); // 0043729C
    bool visitTextBox(nw::lyt::TextBox* textBox); // 004372F4
    bool visitWindow(nw::lyt::Window* window); // 00437244
    bool visitParts(PartsPane* parts); // 004371D8

    void* mVTable; // 0
    nngx::Command* mCommand; // 4
    nw::lyt::DrawInfo* mDrawInfo; // 8
    nw::lyt::Drawer* mDrawer; // C
};

// 0x34 bytes, as far as is known
struct S_00437244_C_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x30 bytes, as far as is known
struct S_0043729C_C_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x2c bytes, as far as is known
struct S_004372F4_C_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// Draws the panes in the leader of a PaneBatch, the pictures once for each member.
// 0x18 bytes, as far as is known
class PaneBatchVisitor
{
public:
    bool visitPicture(nw::lyt::Picture* picture); // 004373AC
    bool visitParts(nw::lyt::Parts* parts); // 0043738C

    void* mVTable; // 0
    nngx::Command* mCommand; // 4
    nw::lyt::DrawInfo* mDrawInfo; // 8
    nw::lyt::Drawer* mDrawer; // C
    s32 mPaneIndex; // 10
    PaneBatch* mBatch; // 14
};

// 0x22 bytes, as far as is known
struct S_00437438_4
{
    u8 unk0[0x21];
    u8 unk21; // 21
};

// 0x18 bytes, as far as is known
struct S_00437560_4
{
    u8 unk0[0x18];
};

// 0x4 bytes, as far as is known
struct S_00437244_C
{
    S_00437244_C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0043729C_C
{
    S_0043729C_C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004372F4_C
{
    S_004372F4_C_0* unk0; // 0
};

// A resource that the game's resource manager keeps by its name in one of its levels.
// 0xb4 bytes, as far as is known
class GameResource : public sead::DirectResource
{
public:
    SEAD_RTTI_OVERRIDE(GameResource, sead::DirectResource);
    virtual void reload(sead::Heap* heap) {} // 0014AFE4, v1C
    virtual void unbind() {} // 0014AFE0, v20

    sead::FixedSafeString<128> mName; // 24
    u8 mLevel; // B0
    s8 mArchive; // B1
    u8 unkB2[0x2];
};

s32 compareResourceName(GameResource* resource, const sead::SafeString& name); // 00437144
void func_004371CC(); // 004371CC
void func_004371D4(); // 004371D4
s32 compareRoomHeight(MapRoom* a, MapRoom* b); // 00437414
void destroyIfOnFarFloor(ActorBase* actor, s32 floor); // 00437438
void destroyIfInRoom(ActorBase* actor, s32 room); // 00437560
void func_004377E0(); // 004377E0
void func_004377E4(); // 004377E4
void func_004377E8(); // 004377E8

extern s32 sCarriedId;
extern S_00725B44* data_00725B44;
