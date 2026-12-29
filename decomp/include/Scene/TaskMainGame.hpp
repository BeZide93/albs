#pragma once

#include "Camera/SceneCameraParam.hpp"
#include "Field/StrTreeMap.hpp"
#include "Gfx/Color4u8.hpp"
#include "Hud/RupeeCounterParts.hpp"
#include "Math/BoundBox3f.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/TaskScene.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class ActorBase;
class ActorCircle;
class ActorCircleArg;
class ActorCircleMgr;
class AnimLayout;
class ArchiveResource;
class CameraLimitAreaMgr;
class CollisionTriangle;
class CourseInfo;
class DemoFogFade;
class EnemyMgr;
class EventMgr;
class FieldAreaInfo;
class FlowFileEntry;
class FlowMessageFile;
class FogMgr;
class GameResource;
class LMS_Project;
class Light;
class LightSet;
class LightSlot;
class MessageFile;
class MessageFlowMgr;
class MessageInfo;
class MessageMgr;
class MessageProject;
class ModelResource;
class RenderEnvironment;
struct S_001B7380;
struct S_001B7380_0_0_8;
struct S_001E38D4_24;
struct S_001E38D4_28;
struct S_001E38D4_2C;
struct S_001E38D4_30;
struct S_001E38D4_30_0;
struct S_001E38D4_34;
struct S_001E38D4_3C;
struct S_001E38D4_70;
struct S_001E38D4_70_0;
struct S_001E5884;
struct S_001E5884_;
struct S_001E5884_10;
struct S_001E5884_4;
struct S_001E5884_8;
struct S_001E5884__0;
struct S_001E5A50;
struct S_001E5A50_4;
struct S_00260E30_18;
struct S_00260E30_1C;
struct S_00260E30_524;
struct S_00260E30_52C;
struct S_00260E30_52C_0;
struct S_00260E30_52C_0_1C;
struct S_002923B0;
struct S_002CB110_10;
struct S_002CB110_14;
struct S_002CB110_18;
struct S_002CB110_58;
struct S_00325004_10;
struct S_003281AC;
struct S_00394794_18;
struct S_00394794_1C;
struct S_004AD918_76B4;
struct S_004AD918_76B4_0;
struct S_004AD9E8;
struct S_004B08FC_23D4;
struct S_004B08FC_23D8;
struct S_004B76D4_4;
struct S_004C4870;
struct S_004C4870_0;
struct S_004C5B2C;
struct S_004C6DD0_57C;
struct S_004C6DD0_580;
struct S_004EF628;
struct S_004EFE54_E8;
class SceneCameraParamMgr;
class SceneMgr;
class ShadowLinkEntry;
class ShadowLinkPacket;
class ShadowLinkRoom;
class ShapeTriangles;
class SoundMgr;
class TaskMainGame;
namespace sead { class Heap; }
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_001B7380
{
    LightSlot* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001B7380_0_0_8
{
    Light* unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_001E38D4_30
{
    S_001E38D4_30_0* unk0; // 0
    u8 unk4[0x18];
    AnimLayout* unk1C; // 1C
};

// 0x3c bytes, as far as is known
struct S_001E38D4_30_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x18 bytes, as far as is known
struct S_001E38D4_24
{
    f32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x10];
};

// 0x18 bytes, as far as is known
struct S_001E5884
{
    s32 unk0; // 0
    S_001E5884_4* unk4; // 4
    S_001E5884_8* unk8; // 8
    s32* unkC; // C
    S_001E5884_10* unk10; // 10
    u8 unk14; // 14
    u8 unk15[0x3];
};

// 0x4 bytes, as far as is known
struct S_001E5884_4
{
    S_001E5884_* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E5884_8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E5884_10
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_001E5A50
{
    s32 unk0; // 0
    S_001E5A50_4* unk4; // 4
    s32 unk8; // 8
    S_001E5A50_4* unkC; // C
    s32 unk10; // 10
    u8 unk14; // 14
    u8 unk15[0x3];
};

// Remembers circles that actors put around themselves for some frames. Nothing else in the game reads them.
// 0x5b0 bytes, as far as is known
class ActorCircleMgr
{
public:
    static void createInstance(sead::Heap* heap); // 00260D10
    void update(); // 00260E30
    void add(Actor* actor, ActorCircleArg* arg); // 00260FA4

    s32 unk0; // 0
    u8 unk4[0xc];
    sead::PtrArrayImpl mCircles; // 10
    ActorCircle* mFreeCircles; // 1C
    void* mCircleWork; // 20
    u8 unk24[0x45c];
    s32 unk480; // 480
    u8 unk484[0x20];
    sead::BufferedSafeString unk4A4; // 4A4
    u8 unk4B0[0x74];
    sead::PtrArrayImpl mActiveCircles; // 524
    u8 unk530[0x80];
};

// 0x4 bytes, as far as is known
struct S_00260E30_524
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00260E30_52C_0_1C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00260E30_52C
{
    S_00260E30_1C* unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_00325004_10
{
    u8 unk0[0x20];
    s32 unk20; // 20
    s32 unk24; // 24
};

// The camera's parameters for every course and stage, and those of the current stage.
// 0x5b0 bytes, as far as is known
class SceneCameraParamMgr
{
public:
    SceneCameraParamMgr(); // 003281AC
    void selectStage(); // 003280C4
    static void createInstance(sead::Heap* heap); // 00328114

    u8 unk0[0x10];
    SceneCameraParam mParam; // 10
    SceneCameraParamArray mStageParams[64]; // 38
    SceneCameraParam mFlatReal; // 538
    SceneCameraParam mFlatAppl; // 560
    SceneCameraParam mFlatApplField; // 588
};

// 0x5b0 bytes, as far as is known
struct S_003281AC
{
    u8 unk0[0x34];
    u8 unk34; // 34
    u8 unk35; // 35
    u8 unk36; // 36
    u8 unk37; // 37
    u8 unk38[0x524];
    u8 unk55C; // 55C
    u8 unk55D; // 55D
    u8 unk55E; // 55E
    u8 unk55F; // 55F
    u8 unk560[0x24];
    u8 unk584; // 584
    u8 unk585; // 585
    u8 unk586; // 586
    u8 unk587; // 587
    u8 unk588[0x24];
    u8 unk5AC; // 5AC
    u8 unk5AD; // 5AD
    u8 unk5AE; // 5AE
    u8 unk5AF; // 5AF
};

// 0x4 bytes, as far as is known
struct S_00394794_18
{
    S_00394794_1C* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_004AD918_76B4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x76a8 bytes, as far as is known
struct S_004AD9E8
{
    u8 unk0[0x40];
    CourseInfo* unk40; // 40
    u8 unk44[0x7660];
    s32 unk76A4; // 76A4
};

// 0x18 bytes, as far as is known
struct S_002CB110_10
{
    u8 unk0[0x14];
    sead::IDisposer* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_002CB110_58
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_002CB110_14
{
    u8 unk0[0x14];
    sead::IDisposer* unk14; // 14
};

// All texts of the game, by file and name, and the flow charts of the conversations.
// 0x68 bytes, as far as is known
class MessageMgr
{
public:
    MessageMgr(); // 004AF18C
    void loadProject(sead::Heap* heap); // 004ADEDC
    static void createInstance(sead::Heap* heap); // 004AE0E0
    void loadBootMessages(); // 004AE144
    void loadFlowCharts(); // 004AE81C
    FlowFileEntry* findFlowFile(FlowFileEntry* out, const sead::SafeString& label); // 0058FB38
    MessageFile* getMessageFile(const sead::SafeString& name); // 00582328
    void exitCourse(); // 004ADDA8
    void prepareCourse(const sead::SafeString& course); // 004ADFE4
    void update(); // 002CB110
    bool getMessage(MessageInfo* out, const sead::SafeString& file, const sead::SafeString& label); // 005826A4
    void loadMessageFiles(const sead::SafeString& course); // 004AE4E0
    void loadFlowFiles(const sead::SafeString& course); // 004AF000
    static void getColor(s32* out, MessageMgr* mgr, s32 index); // 00582388
    bool getMessageByPath(MessageInfo* out, const sead::SafeString& path); // 005823E0

    u8 unk0[0x10];
    GameResource* mMessageByaml; // 10
    GameResource* mFlowChartByaml; // 14
    MessageProject* mProject; // 18
    s32 mFlowFileNum; // 1C
    void* mFlowFiles; // 20
    sead::StrTreeMap mFlowEntries; // 24
    sead::StrTreeMap mMessageFiles; // 38
    sead::StrTreeMap mCourseMessageFiles; // 4C
    FlowMessageFile* mFlowMessageFile; // 60
    MessageFlowMgr* mFlowMgr; // 64
};

// Changes the color of the fog during a cutscene.
// 0x14 bytes, as far as is known
class DemoFogFade
{
public:
    void update(); // 004B76D4

    s32 mFrameNum; // 0
    s32 mFrame; // 4
    sead::Color4u8 mStart; // 8
    sead::Color4u8 mEnd; // C
    bool mIsActive; // 10
    u8 unk11[0x3];
};

// 0x4 bytes, as far as is known
struct S_004B76D4_4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004B08FC_23D8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004B08FC_23D4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E38D4_3C
{
    S_001E38D4_70* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E38D4_34
{
    u8 unk0[0x4];
};

// 0x7c bytes, as far as is known
struct S_001E38D4_70
{
    S_001E38D4_70_0* unk0; // 0
    u8 unk4[0x74];
    S_0036B150 unk78; // 78
};

// 0x40 bytes, as far as is known
struct S_001E38D4_70_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_004C4870
{
    S_004C4870_0* unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_004C4870_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_001E5884__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x8];
    s32 unk14; // 14
};

// 0x50 bytes, as far as is known
struct S_004C5B2C
{
    u8 unk0[0x14];
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    u8 unk38[0x18];
};

// 0x4 bytes, as far as is known
struct S_004C6DD0_57C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004C6DD0_580
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00260E30_18
{
    S_00260E30_1C* unk0; // 0
};

// 0xd8 bytes, as far as is known
struct S_004EF628
{
    u8 unk0[0xd4];
    ArchiveResource* unkD4; // D4
};

// 0x100 bytes, as far as is known
struct S_004EFE54_E8
{
    u8 unk0; // 0
    u8 unk1[0xfe];
    u8 unkFF; // FF
};

// Up to 16 lights that shine together, from one file.
// 0x54 bytes, as far as is known
class LightSet
{
public:
    LightSet(); // 00270DFC
    void load(ModelResource* resource, sead::Heap* heap, s32 a3); // 00270C14
    Light* add(sead::Heap* heap, s32 a2, Light* source); // 00270B6C
    void clear(); // 00270BF8
    void apply(s32 lightSetIndex, s32 firstLight, RenderEnvironment* environment, sead::Vector3f* position, sead::Matrix34f* leftView, sead::Matrix34f* rightView, bool isEnabled); // 00270D04
    void apply(s32 lightSetIndex, s32 firstLight, RenderEnvironment* environment, sead::Vector3f* position, sead::Matrix34f* view, bool isEnabled); // 00270A78
    sead::SafeString* getName(); // 0053AD64

    sead::PtrArray<LightSet> mLights; // 0
    Light* mLightBuffer[16]; // C
    ModelResource* mResource; // 4C
    u8 mFlags; // 50
    u8 unk51; // 51
    u8 unk52[0x2];
};

// 0x18 bytes, as far as is known
struct S_001E38D4_2C
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_001E38D4_28
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x2d8 bytes, as far as is known
struct S_001E5884_
{
    S_001E5884__0* unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x2c0];
    sead::Heap* unk2C8; // 2C8
    s32 unk2CC; // 2CC
    u8 unk2D0[0x6];
    u8 unk2D6; // 2D6
    u8 unk2D7; // 2D7
};

// 0x8 bytes, as far as is known
struct S_001E5A50_4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x24 bytes, as far as is known
struct S_00260E30_52C_0
{
    f32 unk0; // 0
    u8 unk4[0x18];
    S_00260E30_52C_0_1C* unk1C; // 1C
    s32 unk20; // 20
};

// 0x24 bytes, as far as is known
struct S_002CB110_18
{
    u8 unk0[0x4];
    LMS_Project* unk4; // 4
    u8 unk8[0x18];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_00394794_1C
{
    S_00394794_1C* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004AD918_76B4
{
    S_004AD918_76B4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00260E30_1C
{
    S_00260E30_1C* unk0; // 0
};

// 0x44 bytes, as far as is known
struct S_002923B0
{
    f32 unk0; // 0
    f32 unk4; // 4
    sead::Vector3f unk8; // 8
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    sead::Vector3f unk38; // 38
};

// The scene of the game itself. The title screen and the credits are made from it, too.
// 0xbc bytes
class TaskMainGame : public TaskScene
{
public:
    SEAD_RTTI_OVERRIDE(TaskMainGame, TaskScene);
    TaskMainGame(sead::TaskConstructArg* a1); // 001E31E8
    TaskMainGame(sead::TaskConstructArg* a1, const char* a2); // 001E3228
    ~TaskMainGame(); // 001E326C
    virtual void prepare(); // 001E316C v28
    virtual void enterScene(); // 001E3134 v60
    virtual void calcScene(); // 001E30D0 v64
    virtual void exitScene(); // 001E30E0 v68
    virtual void prepareGame(); // 001E3168 v6C

};

inline TaskMainGame::~TaskMainGame()
{

}

void initFieldAreaInfos(); // 001B9688
void func_001E38D0(); // 001E38D0
void createWallTracerWork(); // 001E8E70
void loadMadeUpEntry(ShadowLinkEntry* entry, s32 index); // 003C02E0
void makeUpPacket(ShadowLinkPacket* packet, s32 maxReward); // 003C0408
void makeUpRandomPacket(ShadowLinkPacket* packet, bool allowsAll); // 003C04F8
void initIndexTable(); // 0043283C
void createShapePolygons(); // 00435920
void createActorMgr(sead::Heap* heap); // 004C4808
void removeActor(ActorBase* actor, s32 room); // 004C4870
EventMgr* createEventMgr(sead::Heap* heap); // 004CD6EC

extern s32 cActorId_AreaNoCalcWallNrm;
extern s32 cActorId_NpcCrossOldMan;
extern s32 cActorId_NpcAttention1;
extern s32 cActorId_NpcAttention2;
extern s32 cActorId_NpcAttention3;
extern s32 cActorId_AreaGroundColor;
extern u8 data_006F54CC[];
extern ActorCircleMgr* sActorCircleMgr;
extern sead::IDisposer* sActorCircleMgrDisposer;
extern sead::IDisposer* sActorMgrDisposer;
extern CameraLimitAreaMgr* sCameraLimitAreaMgr;
extern sead::IDisposer* sCameraLimitAreaMgrDisposer;
extern sead::IDisposer* sCameraMgrDisposer;
extern SceneCameraParamMgr* sSceneCameraParamMgr;
extern sead::IDisposer* sSceneCameraParamMgrDisposer;
extern sead::IDisposer* sCollisionMgrDisposer;
extern sead::IDisposer* sStageMgrDisposer;
extern sead::IDisposer* sShadowLinkMgrDisposer;
extern ShadowLinkRoom sShadowLinkRooms[29];
extern EnemyMgr* sEnemyMgr;
extern sead::IDisposer* sEnemyMgrDisposer;
extern sead::IDisposer* sEventMgrDisposer;
extern FogMgr* sFogMgr;
extern s32 data_0070BB68;
extern s32 sFieldAreaInfoNum;
extern FieldAreaInfo* sFieldAreaInfos;
extern sead::IDisposer* sMapMgrDisposer;
extern sead::IDisposer* sMiniGameMgrDisposer;
extern sead::IDisposer* sPlayerObjectMgrDisposer;
extern SoundMgr* sSoundMgr;
extern SceneMgr* sSceneMgr;
extern sead::IDisposer* sMenuMgrDisposer;
extern s32 sIndexTable[256];
extern ShapeTriangles sShapeTriangles[13];
extern CollisionTriangle sPlaneTriangles[2];
extern CollisionTriangle sBoxTriangles[12];
extern sead::Vector3f sBoxCorners[8];
extern sead::Vector3f sBoxNormals[12];
extern sead::SafeString sSceneEnvScopeKeys[4];
