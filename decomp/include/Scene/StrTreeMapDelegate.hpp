#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/EffectDrawList.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TreeMapNodeColor.hpp"
#include "Types.hpp"

class ActorBase;
class ActorMgr;
class ActorProfile;
class ActorStageWork;
class CourseInfo;
class CourseWork;
class EffectSystem;
class FilterMgr;
class MapIcon;
class MapIconBuffer;
class MassRemovedFlags;
class PlayerModelResources;
class PlayerObject;
class PlayerObjectMgr;
class PlayerSaveData;
struct S_001BAD4C_18;
struct S_001BAD4C_18_0;
struct S_001BAD4C_FC;
struct S_002700A8_20;
struct S_002761A0_;
struct S_002761A0_628;
struct S_002E2F20_18;
struct S_002E2F20_E8;
struct S_003521A8_20;
struct S_003F7CC4_0;
struct S_00476C08_210;
struct S_00476C08_210_0;
struct S_00476C08_214;
struct S_00476C08_214_0;
struct S_00476C08_218;
struct S_00476C08_218_0;
struct S_004AB5F8_76B4;
struct S_004AB5F8_76B4_0;
struct S_004AB6A8;
struct S_004AB708_76B4;
struct S_004AB708_76B4_0;
struct S_004ABA98;
struct S_004ABA98_38;
struct S_004AC000_769C;
struct S_004AC000_76B4;
struct S_004AC000_76B4_0;
struct S_004AD590_76AC;
struct S_004AD590_76B4;
struct S_004C4364_1C;
struct S_004C4364_1C_0;
struct S_004C4364_30;
struct S_004CD4D0_3C;
struct S_004CD4D0_3C_8;
struct S_004CD4D0_3C_8_20;
struct S_004CD4D0_40;
struct S_004CD4D0_C8;
struct S_004EE5AC_7C;
struct S_004EE5AC_80;
struct S_004EE5AC_84;
struct S_004EE5AC_B4;
struct S_0052A0A0;
struct S_0052A0A0_;
struct S_0052A0A0__0;
struct S_00584150;
struct S_00687F18_C;
struct S_00687F18__0;
struct S_00687F18__18;
class StageEntrance;
namespace nngx { class Cmdlist; }
namespace nw { namespace eft { class EmitterSet; } }
namespace nw { namespace eft { class ResHeader; } }
namespace nw { namespace eft { class ResourceVramConfig; } }
namespace nw { namespace eft { class System; } }
namespace sead { class Heap; }
namespace sead { class StrTreeMap; }
namespace sead { class StrTreeMapDelegate; }
namespace sead { class StrTreeMapNode; }

// 0x10 bytes, as far as is known
class sead::StrTreeMapDelegate
{
public:
    s32 unk0; // 0
    sead::StrTreeMap* mObject; // 4
    s32 mFunction; // 8
    s32 mAdjust; // C
};

// 0x4 bytes, as far as is known
struct S_001BAD4C_FC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001BAD4C_18_0
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
class MapIconBuffer
{
public:
    s32 mNum; // 0
    MapIcon* mIcons; // 4
};

// 0x14 bytes, as far as is known
struct S_00687F18__18
{
    S_00687F18__18* unk0; // 0
    u16 unk4; // 4
    u16 unk6; // 6
    u8 unk8[0x4];
    u16 unkC; // C
    u16 unkE; // E
    S_00687F18__18* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_002761A0_
{
    s32 unk0; // 0
};

// 0xb10c bytes, as far as is known
struct S_002761A0_628
{
    s32 unk0; // 0
    u8 unk4[0xae38];
    s32 unkAE3C; // AE3C
    u8 unkAE40[0x2c0];
    sead::BufferedSafeString unkB100; // B100
};

// Draws all effects: sorts the emitter sets by their distance and records the commands for each layer.
// 0xf4 bytes, as far as is known
class EffectSystem
{
public:
    void initialize(sead::Heap* heap); // 002E2F78
    void loadResource(); // 002E32DC
    void setGroupVisible(bool isVisible, s32 group); // 002E3608
    static void createInstance(sead::Heap* heap); // 002E38E0
    void draw(s32 layer, bool isLeftEye); // 002E39E8
    void calc(); // 002E3DF4
    void prepareCourse(s32 course); // 002E3494
    void exitCourse(); // 002E2F20
    void exitStage(); // 003F7D70
    void unloadResources(); // 002E4324

    s32 unk0; // 0
    u8 unk4[0xc];
    nw::eft::System* mSystem; // 10
    s32 unk14; // 14
    s32 mFrame; // 18
    u8 unk1C[0x4];
    sead::Heap* mHeap; // 20
    u8 unk24[0x8];
    s32 mResourceNum; // 2C
    u8 unk30[0x40];
    u8 unk70; // 70
    u8 unk71[0x23];
    u32* mCommandBuffers[2]; // 94
    s32 mCommandBufferIndex; // 9C
    bool mIsPaused; // A0
    bool mIsPausedInEvents; // A1
    u8 unkA2[0x2];
    EffectDrawList mDrawLists[4]; // A4
};

// 0x4 bytes, as far as is known
struct S_002E2F20_18
{
    u8 unk0[0x4];
};

// 0x118 bytes, as far as is known
struct S_004CD4D0_C8
{
    s32 unk0; // 0
    u8 unk4[0x108];
    s32 unk10C; // 10C
    u8 unk110[0x8];
};

// 0x48 bytes, as far as is known
class nw::eft::ResHeader
{
public:
    u8 unk0[0x8];
    s32 mEmitterSetNum; // 8
    u8 unkC[0x4];
    s32 mNameTableOffset; // 10
    s32 mTextureTableOffset; // 14
    u8 unk18[0x4];
    s32 mShaderTableOffset; // 1C
    u8 unk20[0x4];
    s32 mAnimTableOffset; // 24
    u8 unk28[0x4];
    s32 mPrimitiveTableOffset; // 2C
    u8 unk30[0x10];
    s32 mMaterialCommandTableOffset; // 40
    u8 unk44[0x4];
};

// 0x10 bytes, as far as is known
struct S_003F7CC4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x44 bytes, as far as is known
struct S_00476C08_218_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x44 bytes, as far as is known
struct S_00476C08_210_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x44 bytes, as far as is known
struct S_00476C08_214_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x4 bytes, as far as is known
struct S_004AB6A8
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_004AB708_76B4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0052A0A0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x7ac0 bytes, as far as is known
struct S_004ABA98
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    u16 unk2C; // 2C
    u16 unk2E; // 2E
    u16 unk30; // 30
    u16 unk32; // 32
    s32 unk34; // 34
    S_004ABA98_38* unk38; // 38
    S_004ABA98_38* unk3C; // 3C
    CourseInfo* unk40; // 40
    s32 unk44; // 44
    u8 unk48[0x5afc];
    S_0052A0A0 unk5B44; // 5B44
    s32 unk5B50; // 5B50
    s32 unk5B54; // 5B54
    sead::SafeString unk5B58; // 5B58
    u8 unk5B60[0x4];
    s32 unk5B64; // 5B64
    u8 unk5B68[0x4];
    s32 unk5B6C; // 5B6C
    u8 unk5B70[0x1b34];
    s32 unk76A4; // 76A4
    s32 unk76A8; // 76A8
    u8 unk76AC[0x60];
    s32 unk770C; // 770C
    s32 unk7710; // 7710
    s32 unk7714; // 7714
    s32 unk7718; // 7718
    s32 unk771C; // 771C
    u8 unk7720[0x8];
    s32 unk7728; // 7728
    s32 unk772C; // 772C
    u8 unk7730[0x38d];
    u8 unk7ABD; // 7ABD
    u8 unk7ABE[0x2];
};

// 0xe64 bytes, as far as is known
struct S_004ABA98_38
{
    u8 unk0[0xe3c];
    s32 unkE3C; // E3C
    s32 unkE40; // E40
    s32 unkE44; // E44
    s32 unkE48; // E48
    s32 unkE4C; // E4C
    s32 unkE50; // E50
    s32 unkE54; // E54
    u16 unkE58; // E58
    u16 unkE5A; // E5A
    u16 unkE5C; // E5C
    u16 unkE5E; // E5E
    s32 unkE60; // E60
};

// 0x4 bytes, as far as is known
struct S_004AC000_769C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004AC000_76B4_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00687F18_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004AD590_76B4
{
    MassRemovedFlags* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004AD590_76AC
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_004C4364_1C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_004C4364_30
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004CD4D0_40
{
    u8 unk0[0x4];
};

// 0x24 bytes, as far as is known
struct S_004CD4D0_3C_8
{
    u8 unk0[0x20];
    S_004CD4D0_3C_8_20* unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_004EE5AC_7C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004EE5AC_80
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004EE5AC_84
{
    u8 unk0[0x4];
};

// Holds the player's object and passes on the changes of course and stage.
// 0x18 bytes, as far as is known
class PlayerObjectMgr
{
public:
    void exitCourse(); // 001DB518
    void prepareCourse(); // 005183A4
    void prepareStage(); // 001DCD9C
    void enterStage(StageEntrance* entrance); // 001DB8D8
    void save(void* out); // 0058D59C
    void onStageSwitch(); // 001DD34C
    void load(PlayerSaveData* data); // 001DBC94
    void createPlayer(); // 005182D0
    static void createInstance(sead::Heap* heap); // 005183CC
    void exitScene(); // 00518488

    s32 unk0; // 0
    u8 unk4[0xc];
    PlayerModelResources* mModelResources; // 10
    PlayerObject* mPlayer; // 14
};

// 0x8 bytes, as far as is known
struct S_0052A0A0_
{
    S_0052A0A0__0* unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0052A0A0__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x6c bytes, as far as is known
class sead::StrTreeMapNode
{
public:
    void callForEach(sead::StrTreeMapDelegate* callback); // 006880E4
    void callForEach_00688160(sead::StrTreeMapDelegate* callback); // 00688160

    S_00687F18__0* unk0; // 0
    sead::StrTreeMapNode* mLeft; // 4
    sead::StrTreeMapNode* mRight; // 8
    TreeMapNodeColor mColor; // C
    u8 unkD[0x3];
    sead::SafeString mKey; // 10
    S_00687F18__18 unk18; // 18
    u8 unk2C[0x24];
    u8 unk50; // 50
    u8 unk51[0xf];
    u8 unk60; // 60
    u8 unk61[0x7];
    u8 unk68; // 68
    u8 unk69[0x3];
};

// 0xc bytes, as far as is known
struct S_00687F18__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// All actors; finds them by their unique id or by their number in the map's data.
// 0x3dbf0 bytes, as far as is known
class ActorMgr
{
public:
    ActorMgr(); // 004C5B2C
    ~ActorMgr(); // 004C5C80
    void onFlagChange(s32 num, s32 kind, bool isOn); // 004C4D6C
    void calc(); // 004C5100
    ActorBase* createActor(ActorParam* param, bool isImmediate); // 004C4884
    ActorBase* spawn(ActorParam* param, s32 list); // 004C4AF4
    void requestSpawn(ActorParam* param); // 004C43E0
    void insertActor(ActorBase* actor); // 004C4C80
    void deleteDeadActors(); // 004C4674
    void removeDeadActors(); // 004C45C4
    void discardNewActors(); // 004C5080
    void cancelRequests(); // 004C5070
    void removeAll(); // 004C4364
    void removeRoomActors(s32 roomParity); // 004C4FF8
    void createActorHeap(ActorHeap* heap, bool isMass); // 004C4F6C
    void destroyActorHeap(ActorHeap* heap); // 004C5030
    void init(sead::Heap* heap); // 004C58F0
    void createMassHeap(bool isExpHeap); // 004C4708
    bool isReady(S_00584150* link); // 00584150
    ActorBase** findNextActor(s32 actorId, ActorBase** from); // 005841A8
    void exitStage(); // 004C5AF0
    s32 countActors(s32 actorId); // 005841D8
    void createStageWork(); // 004C457C

    u8 unk0[0x14];
    sead::Heap* mPlayerHeap; // 14
    sead::Heap* mMassUnitHeap; // 18
    sead::Heap* mMassExpHeap; // 1C
    sead::Heap* mSmallHeap; // 20
    sead::Heap* mActorHeap; // 24
    ActorParam* mRequests; // 28
    s32 mRequestCapacity; // 2C
    s32 mRequestStart; // 30
    s32 mRequestNum; // 34
    ActorParam unk38[357]; // 38
    sead::ListImpl mNewActors; // 3DB8C
    s32 mNewActorsOffset; // 3DB98
    sead::ListImpl mDeadActors; // 3DB9C
    s32 mDeadActorsOffset; // 3DBA8
    sead::ListImpl mActors; // 3DBAC
    s32 mActorsOffset; // 3DBB8
    ActorTable mTable; // 3DBBC
    s32 mNewId; // 3DBD4
    u8 unk3DBD8[0x4];
    ActorProfile* mCurrentProfile; // 3DBDC
    s32 mCurrentId; // 3DBE0
    CourseWork* mCourseWork; // 3DBE4
    ActorStageWork* mStageWork; // 3DBE8
    s32 mMassHeapSide; // 3DBEC
};

// 0x4 bytes, as far as is known
struct S_001BAD4C_18
{
    S_001BAD4C_18_0* unk0; // 0
};

// 0x37 bytes, as far as is known
struct S_002700A8_20
{
    u8 unk0[0x36];
    u8 unk36; // 36
};

// 0x8 bytes, as far as is known
struct S_002E2F20_E8
{
    nw::eft::EmitterSet* unk0; // 0
    u8 unk4[0x4];
};

// 0x30 bytes, as far as is known
struct S_003521A8_20
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// Where a resource's textures and models go, in place of what the system was set up with: 1 and 2 are the two banks of VRAM.
// 0x8 bytes, as far as is known
class nw::eft::ResourceVramConfig
{
public:
    u8 mTexturePlace; // 0
    u8 mPrimitivePlace; // 1
    u8 unk2[0x2];
    nngx::Cmdlist* mCmdlist; // 4
};

// 0x4 bytes, as far as is known
struct S_00476C08_218
{
    S_00476C08_218_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00476C08_210
{
    S_00476C08_210_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00476C08_214
{
    S_00476C08_214_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004AB5F8_76B4
{
    S_004AB5F8_76B4_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_004AB5F8_76B4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    sead::IDisposer* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_004AB708_76B4
{
    S_004AB708_76B4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004AC000_76B4
{
    S_004AC000_76B4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004C4364_1C
{
    S_004C4364_1C_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_004CD4D0_3C
{
    u8 unk0[0x4];
    S_004CD4D0_3C* unk4; // 4
    S_004CD4D0_3C_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_004CD4D0_3C_8_20
{
    s32* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_004EE5AC_B4
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

void loadWorldMapModel(s32 course); // 0027A4DC
void func_003521A8(EventPlayer* a0, s32 a1); // 003521A8

extern FilterMgr* sFilterMgr;
