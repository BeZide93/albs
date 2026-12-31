#pragma once

#include "Cutscene/DemoLinkSetLook.hpp"
#include "Effect/EffectErrorCallback.hpp"
#include "Gfx/DefaultShaderDrawList.hpp"
#include "Gfx/DefaultShaderDrawable0.hpp"
#include "Gfx/DefaultShaderDrawable1.hpp"
#include "Gfx/FogType.hpp"
#include "Gfx/H3dCurveEvaluate.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/ModelColorTransition.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "Gfx/S_001150CC.hpp"
#include "Gfx/S_0048AEB8.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Layout/LayoutResourceFactory.hpp"
#include "Layout/LoadedLayoutAccessor.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/FrameBufferAccess.hpp"
#include "Library/Gfx/Shader.hpp"
#include "Library/LinkListErase.hpp"
#include "Library/NngxRequests.hpp"
#include "Math/Vector.hpp"
#include "Menu/CursorEdge.hpp"
#include "Raw.hpp"
#include "Resource/CtpkResourceFactory.hpp"
#include "Resource/ModelResourceFactory.hpp"
#include "Scene/AreaSceneEnv.hpp"
#include "Scene/ColorSet.hpp"
#include "Scene/SceneEnvScope.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorProfile;
class AppFramework;
class CullingBuffer;
class CullingMgr;
class DefaultShaderMgr;
class EffectCreateArg;
class EffectMgr;
class EffectNameTable;
class EffectSystem;
class EventPlayerHost;
class FaderMgr;
class Fog;
class FogData;
class FogMgr;
class FontMgr;
class Frustum;
class GameResource;
class GameResourceMgr;
class GridCursor;
class H3dResource;
class H3dShader;
class H3dSkeletonState;
class LMS_Project;
class LayoutArchiveMgr;
class LayoutMgr;
class Light;
class LightMgr;
class LightSet;
class MessageProject;
class ModelBounds;
class ModelCuller;
class ModelCullingEntry;
class ModelData;
class ModelGroundColors;
class ModelLoadArg;
class ModelResource;
class ModelResourceMgr;
class ModelVisibleRuns;
class OffscreenMgr;
class PartBounds;
class PartCuller;
class PartCullingEntry;
class PauseMenu;
class PauseMenuMgr;
class Plane;
class PlayerStateMgr;
class Ray;
class RenderEnvironment;
class RenderViewport;
struct S_00115108;
struct S_0012E7EC_14;
struct S_0012E7EC_320;
struct S_0012E7EC_32C;
struct S_0012E7EC_33C;
struct S_0012E7EC_460;
struct S_0012E7EC_464;
struct S_0012E7EC_C;
struct S_001309A4_0;
struct S_00130B74_10;
struct S_00131244;
struct S_0013B020_14;
struct S_0014A168_50;
struct S_00166488_1C;
struct S_00166488_28;
struct S_001B7D64_1614;
struct S_001B8EDC_138;
struct S_001B8EDC_138_20;
struct S_001B8EDC_138_20_0;
struct S_001B8EDC_13C;
struct S_001B8EDC_13C_20;
struct S_001B8EDC_13C_20_0;
struct S_0026EEE0_4;
struct S_0026F78C_0;
struct S_0026F78C_4;
struct S_0026F78C_4_8;
struct S_0026F910_4;
struct S_0026F910_4_8;
struct S_0026F910_4_8_0;
struct S_0026F910_58;
struct S_0026F910_C;
struct S_0026FB60__0;
struct S_0026FB60__64;
struct S_0026FB60__64_0;
struct S_0026FB60__8;
struct S_0026FCE8_18;
struct S_0026FCE8_24;
struct S_0026FCE8_28;
struct S_0026FCE8_2C;
struct S_00270A78_;
struct S_00270A78_8;
struct S_00270B6C_;
struct S_00270B6C_0;
struct S_00270B6C_8;
struct S_00270C14_8;
struct S_00270D04_8;
struct S_002C30E8_14;
struct S_002C30E8_14_8;
struct S_002C30E8_14_8_0;
struct S_002C329C_14;
struct S_002E361C;
struct S_002E361C_0;
struct S_002E361C_0_D8;
struct S_002E361C_0_DC;
struct S_002E39E8;
struct S_002FEB78_;
struct S_002FEB78_8;
struct S_002FF068;
struct S_002FFDE8;
struct S_002FFDE8_184;
struct S_002FFDE8_98;
struct S_002FFDE8_CC;
struct S_00352034;
struct S_003524B0_28;
struct S_003524B0_2C;
struct S_003524B0_2C_14;
struct S_003CB2E0;
struct S_003CBA0C;
struct S_003CBA44;
struct S_003CBF44;
struct S_003CC288;
struct S_003CC288_;
struct S_003EF0F8;
struct S_003EF0F8_;
struct S_003F8470;
struct S_003F8470_27C;
struct S_003F9B70__60;
struct S_003FA4EC;
struct S_003FD6D8_0;
struct S_00404350_0;
struct S_004212DC;
struct S_00490724_14;
struct S_00490724_1C;
struct S_00490724_C;
struct S_004916EC;
struct S_004916EC_;
struct S_004A25E4_4;
struct S_004A3BF8;
struct S_004A6C60_4;
struct S_004ADEDC_20;
struct S_004ADEDC_30;
struct S_004ADEDC_44;
struct S_004AF2A0;
struct S_004CEF4C;
struct S_00503CA4_0;
struct S_00503E54_144;
struct S_00503F50_5C;
struct S_00503F50_60;
struct S_00503F50_658;
struct S_00503F50_658_4;
struct S_0050419C;
struct S_00504804_7C;
struct S_00504AEC_4;
struct S_00504CC0_B0;
struct S_00504CC0_B4;
struct S_0051E918;
struct S_0053FF30;
struct S_00561F74_;
struct S_00561F74_4;
struct S_00561FF0;
struct S_00562430;
struct S_00567734_0;
struct S_00584150;
class SceneEnv;
class SceneEnvMgr;
class ShaderEntry;
class ShadowMgr;
class StageLocation;
class StereoRenderCamera;
class TaskRender;
class VisibleRuns;
class WorldRenderer;
namespace nn { namespace gr { class AlphaTest; } }
namespace nn { namespace gr { class CullingTest; } }
namespace nn { namespace gr { class LogicOp; } }
namespace nn { namespace ulcd { class CameraAxes; } }
namespace nn { namespace ulcd { class StereoCamera; } }
namespace nw { namespace eft { class EmitterSet; } }
namespace nw { namespace eft { class Resource; } }
namespace nw { namespace font { class RectDrawer; } }
namespace nw { namespace font { class ResFont; } }
namespace nw { namespace os { class IAllocator; } }
namespace sead { class Color4u8; }
namespace sead { class ControllerBase; }
namespace sead { class FrameBuffer; }
namespace sead { class Graphics; }
namespace sead { class Heap; }
namespace sead { class Matrix33f; }
namespace sead { class PrimitiveRenderer; }
namespace sead { class TaskClassId; }
namespace xlink { class SystemELink; }
namespace xlink { class SystemSLink; }

// 0x44 bytes, as far as is known
struct S_00115108
{
    f32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
};

// 0x30 bytes, as far as is known
class nw::font::RectDrawer
{
public:
    RectDrawer(); // 003FE044
    ~RectDrawer(); // 003FE070
    void initialize(void* shader, void* a2); // 003FDFF4
    void makeCommands(void* buffer, void* shader); // 004205A4
    void initializeWithBuffer(void* buffer, void* shader); // 00420574
    void finalize(); // 00420C9C
    static s32 getBufferSize(void* shader); // 0041F33C

    void* mBuffer; // 0
    nw::font::CommandBuffer mSetupCommands; // 4
    nw::font::CommandBuffer mFinishCommands; // 14
    void* mIndices; // 24
    bool mIsInitialized; // 28
    bool mIsBufferOwned; // 29
    u8 unk2A[0x2];
    bool mIsOwnBuffer; // 2C
    u8 unk2D[0x3];
};

// 0x170 bytes, as far as is known
class LayoutArchiveMgr
{
public:
    LayoutArchiveMgr(); // 00503E54
    static void createInstance(sead::Heap* heap); // 00503BE4
    void initialize(); // 00503A8C
    void load(s32 index, sead::Heap* a2); // 00503CA4
    void unload(s32 archive); // 00503970

    u8 unk0[0x10];
    GameResource* mArchives[17]; // 10
    LoadedLayoutAccessor mLoadedAccessor; // 54
    nw::font::RectDrawer mRectDrawer; // F0
    LayoutResourceFactory mFactory; // 120
    LayoutAllocator mAllocator; // 16C
};

// 0x30 bytes, as far as is known
struct S_003EF0F8_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x40 bytes, as far as is known
struct S_003EF0F8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x24 bytes, as far as is known
struct S_001309A4_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x4];
    s32 unk20; // 20
};

// 0x718 bytes, as far as is known
class FogMgr
{
public:
    FogMgr(); // 00504698
    void calc(); // 00503F50
    bool load(u8 index, const sead::SafeString& name); // 0050419C
    void clear(); // 005044B8
    static void createInstance(sead::Heap* heap); // 0050450C
    void fadeOut(); // 0050462C
    void fadeIn(); // 005045C4

    u8 unk0[0x10];
    RenderEnvironment* mEnvironment; // 10
    sead::Matrix44f mLastInverseProjection; // 14
    sead::PtrArrayImpl mFogs; // 54
    Fog* mFreeFogs; // 60
    u8 unk64[0x5f4];
    Fog* mLastLoaded; // 658
    sead::PerspectiveProjection mProjection; // 65C
    bool unk714; // 714
    u8 unk715[0x3];
};

// Creates the effects of the game by their names.
// 0x29c bytes, as far as is known
class EffectMgr
{
public:
    void create(EffectCreateArg* arg); // 004C8AFC
    void beginFrame(); // 004A7528
    void initialize(sead::Heap* heap); // 004C870C
    static void createInstance(sead::Heap* heap); // 004C8E10
    void calc(); // 004C8F04
    void enable(bool isReporting); // 004C8DE8
    void disable(); // 004C90CC
    void loadLinks(); // 004C8C3C
    void unloadLinks(); // 004C90A4

    s32 unk0; // 0
    u8 unk4[0xc];
    xlink::SystemELink* mEffectLink; // 10
    EffectNameTable* mGroupNames; // 14
    EffectNameTable* mMaterialNames; // 18
    EffectNameTable* mOptionNames; // 1C
    EffectNameTable* mEnvironmentNames; // 20
    s32* unk24; // 24
    EffectErrorCallback mErrorCallback; // 28
    EventPlayerHost* mCommonPlayer; // 2C
    xlink::SystemSLink* mSoundLink; // 30
    EffectNameTable* mSoundMaterialNames; // 34
    EffectNameTable* mSoundOptionNames; // 38
    sead::ListImpl mEventPlayers; // 3C
    LitEmitterSet* mLitEmitterSets; // 48
    s32 mLitEmitterSetMax; // 4C
    s32 mLitEmitterSetHead; // 50
    s32 mLitEmitterSetNum; // 54
    LitEmitterSet mLitEmitterSetBuffer[24]; // 58
    bool mIsEnabled; // 298
    u8 unk299[0x3];
};

// 0x4 bytes, as far as is known
struct S_00166488_1C
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_00166488_28
{
    u8 unk0; // 0
    u8 unk1[0x3e];
    u8 unk3F; // 3F
};

// The chosen place in a grid of buttons.
// 0x10 bytes, as far as is known
class GridCursor
{
public:
    bool move(sead::ControllerBase* pad); // 001684B8

    u8 mColumnNum; // 0
    CursorEdge mEdgeX; // 1
    u8 mRowNum; // 2
    CursorEdge mEdgeY; // 3
    s16 mFirstColumn; // 4
    s16 mFirstRow; // 6
    s16 mColumn; // 8
    s16 mRow; // A
    u8 mFlags; // C
    u8 unkD[0x3];
};

// 0x24 bytes, as far as is known
struct S_001B8EDC_138
{
    u8 unk0[0x20];
    S_001B8EDC_138_20* unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_001B8EDC_138_20
{
    S_001B8EDC_138_20_0* unk0; // 0
};

// 0x54 bytes, as far as is known
struct S_001B8EDC_138_20_0
{
    u8 unk0[0x50];
    s32 unk50; // 50
};

// 0x24 bytes, as far as is known
struct S_001B8EDC_13C
{
    u8 unk0[0x20];
    S_001B8EDC_13C_20* unk20; // 20
};

// 0x54 bytes, as far as is known
struct S_001B8EDC_13C_20_0
{
    u8 unk0[0x50];
    s32 unk50; // 50
};

// 0x18 bytes, as far as is known
class FontMgr
{
public:
    void load(sead::Heap* heap); // 0013B020
    static FontMgr* createInstance(sead::Heap* heap); // 0013B418

    u8 unk0[0x10];
    nw::font::ResFont* mFonts[2]; // 10
};

// 0x38 bytes, as far as is known
struct S_001B7D64_1614
{
    u8 unk0[0x30];
    ActorModel* unk30; // 30
    u8 unk34; // 34
    u8 unk35; // 35
    u8 unk36; // 36
    u8 unk37[0x1];
};

// 0x10 bytes, as far as is known
class Plane
{
public:
    void set(sead::Vector3f* a, sead::Vector3f* b, sead::Vector3f* c); // 00421398

    sead::Vector3f mNormal; // 0
    f32 mDistance; // C
};

// What both eyes can see: planes that face inward and the box around them.
// 0x7c bytes, as far as is known
class Frustum
{
public:
    Frustum() : mHasBox(false), mPlaneNum(0) {}
    void set(sead::Matrix44f* leftProjection, sead::Matrix44f* rightProjection, sead::Matrix34f* leftInverseView, f32 near, f32 far, sead::Matrix34f* rightInverseView); // 003FB1D0
    void setBox(sead::Vector3f* points, s32 num); // 004212DC

    sead::Vector3f mMin; // 0
    sead::Vector3f mMax; // C
    Plane mPlanes[6]; // 18
    bool mHasBox; // 78
    u8 mPlaneNum; // 79
    u8 unk7A[0x2];
};

// For models that are seen as a whole or not at all.
// 0x468c bytes, as far as is known
class ModelCuller
{
public:
    void submit(ActorModel* model, s32 index); // 003A4060

    Frustum mFrustum; // 0
    bool mIsDone; // 7C
    bool mIsRequested; // 7D
    u8 unk7E[0x2];
    s32 mNum; // 80
    s32 mMax; // 84
    ModelCullingEntry* mEntries; // 88
    u8 unk8C[0x4600];
};

// For models of which each part is looked at by itself.
// 0x158c bytes, as far as is known
class PartCuller
{
public:
    void cull(ActorModel* model, s32 index); // 001B7D64
    void submit(ActorModel* model, s32 index); // 001B8048
    void cullAll(sead::CriticalSection* lock); // 001B7E40
    void findVisibleRuns(s32 index); // 001B7F54

    Frustum mFrustum; // 0
    bool mIsDone; // 7C
    bool mIsRequested; // 7D
    u8 unk7E[0x2];
    s32 mNum; // 80
    s32 mMax; // 84
    PartCullingEntry* mEntries; // 88
    u8 unk8C[0x1500];
};

// 0x5c1c bytes, as far as is known
class CullingBuffer
{
public:
    CullingBuffer(); // 002334E0
    ~CullingBuffer(); // 002335B8

    PartCuller mParts; // 0
    ModelCuller mModels; // 158C
    u32 mFrame; // 5C18
};

// 0x8 bytes, as far as is known
class ModelVisibleRuns
{
public:
    VisibleRuns* mParts; // 0
    s32 mPartNum; // 4
};

// 0x110 bytes, as far as is known
class ModelResourceMgr
{
public:
    ModelResourceMgr(); // 0050547C
    static void createInstance(sead::Heap* heap); // 00504C5C
    ModelResource* find(const sead::SafeString& name, s32 a2); // 00504CC0
    ModelResource* load(ModelLoadArg* arg); // 00504D48
    static void copyToVram(void* source, void* address, s32 size); // 00504ED0
    void loadShaders(); // 00505094
    ShaderEntry* createShaderEntry(s32 index, H3dShader* shader, sead::Heap* heap); // 0050525C
    ShaderEntry* findShaderEntry(H3dShader* shader); // 0058BAF0

    u8 unk0[0x10];
    s32 mShaderEntryNum; // 10
    void* mShaderEntries; // 14
    ModelResourceFactory mModelFactory; // 18
    CtpkResourceFactory mTextureFactory; // 64
    ModelResource* mShaderResource; // B0
    ModelResource* mSecondResource; // B4
    nngx::Cmdlist mCopyCommands; // B8
    sead::CriticalSection mCopyLock; // FC
};

// 0xc8 bytes, as far as is known
struct S_00504CC0_B0
{
    u8 unk0[0xc4];
    s32 unkC4; // C4
};

// 0xc8 bytes, as far as is known
struct S_00504CC0_B4
{
    u8 unk0[0xc4];
    H3dResource* unkC4; // C4
};

// The colors that the ground lends to a model, by its material and by its kind; they change slowly.
// 0x28 bytes, as far as is known
class ModelGroundColors
{
public:
    ModelGroundColors(); // 0026F124
    bool update(bool isAtOnce); // 0026EEE0

    ModelColorTransition mColors[2]; // 0
};

// 0x4 bytes, as far as is known
struct S_0026F78C_4_8
{
    S_002FF068* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026F910_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0026F910_58
{
    sead::Vector3f* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026F910_4_8
{
    S_0026F910_4_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002FEB78_8
{
    Light* unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_0026FCE8_18
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x28 bytes, as far as is known
struct S_0026FCE8_24
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_00270A78_8
{
    Light* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00270A78_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00270B6C_8
{
    S_00270B6C_* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00270B6C_0
{
    u8 unk0[0x4];
};

// 0x70 bytes, as far as is known
struct S_00270B6C_
{
    u8 unk0[0x29];
    u8 unk29; // 29
    u8 unk2A[0x42];
    const char* unk6C; // 6C
};

// 0x4 bytes, as far as is known
struct S_00270D04_8
{
    Light* unk0; // 0
};

// Lights, fog, colors and filters of each place, from Byaml/SceneEnv.byaml.
// 0x7cdc bytes, as far as is known
class SceneEnvMgr
{
public:
    SceneEnvMgr(); // 002738F4
    static void createInstance(sead::Heap* heap); // 00272570
    void loadCommon(); // 0027139C
    void prepareStage(StageLocation* location); // 0027170C
    void exitStage(bool keepsLights); // 002738C0
    void prepareCourse(StageLocation* location); // 002722F8
    void exitCourse(); // 00271360
    void enterRoom(s16 placementId, s16 room); // 002724E0
    void loadEnvs(SceneEnvScope scope, const sead::SafeString& name); // 00271968
    void applyLights(); // 00271AB8
    void applyFilter(); // 00271D94
    AreaSceneEnv* findOrAddEnv(const sead::SafeString& name, AreaSceneEnv* like); // 00272128
    void loadLightSets(s32 areaEnvIndex); // 00270E38
    void addSwitchedEnvs(); // 002725D8
    void loadAreaEnvs(const sead::SafeString& name); // 002714A4
    void loadScopeEnv(SceneEnvScope scope, const sead::SafeString& name); // 002715F8
    static void loadCommonLights(); // 00271494
    static void disableLights(); // 002738B0
    void applyEffectLightParams(); // 00272C20
    void updateSwitches(bool appliesChange); // 00273210
    void chooseAreaEnv(); // 00272FA4
    void assignRoomEnvs(); // 00272E30
    void applyLightFollowers(); // 0027355C
    sead::Color4u8* getDarkColor(s32 level); // 0053AD7C

    u8 unk0[0x10];
    SceneEnv* mScopeEnvs[3]; // 10
    s32 mAreaEnvNum; // 1C
    s32 mAreaEnvNumMax; // 20
    AreaSceneEnv* mAreaEnvs; // 24
    AreaSceneEnv mAreaEnvBuffer[10]; // 28
    SceneEnv* mActiveEnvs[3]; // 3D68
    s32 mSwitchedEnvNum; // 3D74
    s32 mSwitchedEnvNumMax; // 3D78
    AreaSceneEnv* mSwitchedEnvs; // 3D7C
    AreaSceneEnv mSwitchedEnvBuffer[10]; // 3D80
    ColorSet mColorSet; // 7AC0
    GameResource* mByaml; // 7CA8
    s32 mAreaEnvIndex; // 7CAC
    s16 mAreaId; // 7CB0
    s16 mRoom; // 7CB2
    s32 mChangeFrameNum; // 7CB4
    s32 mOrderNum; // 7CB8
    s32 mOrderNumMax; // 7CBC
    s16* mOrder; // 7CC0
    s16 mOrderBuffer[10]; // 7CC4
    AreaSceneEnv* mDarkEnv; // 7CD8
};

// Shader/gr_default_shader.shbin: three programs for what the game draws without a model, and commands that select them.
// 0x37ca0 bytes, as far as is known
class DefaultShaderMgr
{
public:
    DefaultShaderMgr(); // 002C2610
    static void createInstance(sead::Heap* heap); // 002C2574

    u8 unk0[0x10];
    void* mBinary; // 10
    nn::gr::Shader mShaders[3]; // 14
    s32 mScreen[4]; // 37ACC
    nn::gr::BindSymbol mUserSymbol; // 37ADC
    nn::gr::BindSymbol mProjSymbol; // 37AE4
    nn::gr::BindSymbol mViewSymbol; // 37AEC
    DefaultShaderDrawList mDrawLists[3]; // 37AF4
    u32* mStateCommands; // 37B48
    s32 mStateCommandNum; // 37B4C
    CommandBlock mProgramCommands[3]; // 37B50
    DefaultShaderDrawable0 mDrawable0; // 37B68
    DefaultShaderDrawable1 mDrawable1; // 37BF8
    u8 mIsUsedInPass[18]; // 37C88
    u8 unk37C9A[0x6];
};

// 0x14 bytes, as far as is known
struct S_002C30E8_14_8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_002C30E8_14
{
    u8 unk0[0x4];
    S_002C30E8_14* unk4; // 4
    S_002C30E8_14_8* unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_002E361C
{
    S_002E361C_0* unk0; // 0
    s32 unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_002E361C_0_D8
{
    u8 unk0[0x14];
    f32 unk14; // 14
};

// 0xc bytes, as far as is known
struct S_002E39E8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002FEB78_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_002FFDE8_CC
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_00352034
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_003524B0_2C_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_003CBA0C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x30 bytes, as far as is known
struct S_003CBA44
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x20 bytes, as far as is known
struct S_003CBF44
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x10];
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_0012E7EC_C
{
    nw::eft::Resource* unk0; // 0
};

// 0x2b0 bytes, as far as is known
struct S_0012E7EC_320
{
    u8 unk0[0xd4];
    s32 unkD4; // D4
    u8 unkD8[0x1d8];
};

// 0x158 bytes, as far as is known
struct S_0012E7EC_32C
{
    u8 unk0[0x138];
    s32 unk138; // 138
    u8 unk13C[0x1c];
};

// 0x5880 bytes, as far as is known
struct S_0012E7EC_33C
{
    u8 unk0[0x5814];
    s32 unk5814; // 5814
    u8 unk5818[0x68];
};

// 0x8 bytes, as far as is known
struct S_0012E7EC_14
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0012E7EC_460
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0012E7EC_464
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_003F9B70__60
{
    u8 unk0[0xc];
};

// 0x10 bytes, as far as is known
struct S_00404350_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_003FD6D8_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_004212DC
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_00503CA4_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x60 bytes, as far as is known
class nn::ulcd::StereoCamera
{
public:
    StereoCamera(); // 003E2E74
    sead::Matrix34f* calculateMatricesBase(sead::Matrix44f* leftProjection, sead::Matrix34f* leftView, sead::Matrix44f* rightProjection, f32 levelDistance, f32 factor, sead::Matrix34f* rightView, sead::Matrix44f* projection, sead::Matrix34f* view, bool isReal); // 003E23F4
    void initialize(); // 003E22D4
    void finalize(); // 003E2E70
    void setBaseCamera(sead::Matrix34f* view); // 003E23A4
    static void getCameraInfo(sead::Matrix34f* view, sead::Vector3f* position, nn::ulcd::CameraAxes* axes); // 003E2E88
    void calculateMatrices(sead::Matrix44f* leftProjection, sead::Matrix34f* leftView, sead::Matrix44f* rightProjection, f32 levelDistance, f32 factor, sead::Matrix34f* rightView, s32 pivot); // 003E27CC
    void calculateMatricesReal(sead::Matrix44f* leftProjection, sead::Matrix34f* leftView, sead::Matrix44f* rightProjection, f32 levelDistance, f32 factor, sead::Matrix34f* rightView, s32 pivot); // 003E2B04
    f32 getMaxParallax(); // 00564688

    f32 mLeft; // 0
    f32 mRight; // 4
    f32 mBottom; // 8
    f32 mTop; // C
    f32 mNear; // 10
    f32 mFar; // 14
    sead::Vector3f mPosition; // 18
    sead::Vector3f mRightDirection; // 24
    sead::Vector3f mUpDirection; // 30
    sead::Vector3f mTargetDirection; // 3C
    f32 mLimitParallax; // 48
    f32 mLevelWidth; // 4C
    f32 mLevelDistance; // 50
    f32 mNearDistance; // 54
    f32 mFarDistance; // 58
    f32 mEyeOffset; // 5C
};

// 0x20 bytes, as far as is known
struct S_00490724_C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x24 bytes, as far as is known
struct S_004916EC_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
};

// 0x24 bytes, as far as is known
struct S_004916EC
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
};

// 0x18 bytes, as far as is known
class Ray
{
public:
    sead::Vector3f mOrigin; // 0
    sead::Vector3f mDirection; // C
};

// 0x4 bytes, as far as is known
struct S_004A25E4_4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004A6C60_4
{
    u8 unk0[0x4];
};

// A menu of the developers; it also updates the pads and the windows of each frame.
// 0x14 bytes, as far as is known
class PauseMenuMgr
{
public:
    static PauseMenuMgr* createInstance(sead::Heap* heap); // 004AB4D0
    void calc(); // 004AB57C
    void drawRight(); // 004AB5F0
    void draw(); // 00330388

    s32 unk0; // 0
    u8 unk4[0xc];
    PauseMenu* mMenu; // 10
};

// CTRJack.msbp: what the control codes in the texts mean, and the colors.
// 0x24 bytes, as far as is known
class MessageProject
{
public:
    bool load(void* data, sead::Heap* heap); // 00490724

    s32 unk0; // 0
    LMS_Project* unk4; // 4
    s32 mColorNum; // 8
    void* mColors; // C
    s32 unk10; // 10
    S_00490724_14* unk14; // 14
    s32 unk18; // 18
    S_00490724_1C* unk1C; // 1C
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_004ADEDC_44
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004ADEDC_30
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_004AF2A0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x30 bytes, as far as is known
struct S_00503F50_658_4
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x20 bytes, as far as is known
struct S_00503E54_144
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

// 0x219 bytes, as far as is known
struct S_0026FB60__8
{
    u8 unk0; // 0
    u8 unk1[0x217];
    u8 unk218; // 218
};

// 0x4 bytes, as far as is known
struct S_00503F50_5C
{
    Fog* unk0; // 0
};

// 0x3c bytes, as far as is known
class FogData
{
public:
    void apply(RenderEnvironment* environment, s32 index, sead::Matrix44f* inverseProjection); // 00564B90

    u8 unk0[0x28];
    FogType mType; // 28
    u8 mFlags; // 29
    u8 unk2A[0x2];
    u8 mColor[3]; // 2C
    u8 unk2F[0x1];
    f32 mNear; // 30
    f32 mFar; // 34
    f32 mDensity; // 38
};

// 0x8 bytes, as far as is known
struct S_0050419C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class ModelBounds
{
public:
    PartBounds* mParts; // 0
    s32 mPartNum; // 4
};

// 0x18 bytes, as far as is known
struct S_0053FF30
{
    u8 unk0[0x14];
    PlayerStateMgr* unk14; // 14
};

// 0x80 bytes, as far as is known
struct S_00561F74_4
{
    u8 unk0[0x7c];
    nn::gr::FrameBufferAccess unk7C; // 7C
};

// 0x18 bytes, as far as is known
struct S_00561FF0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x38 bytes, as far as is known
struct S_00562430
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_0048AEB8 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_003CC288_
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
    u8 unk4; // 4
    u8 unk5[0x3];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x278 bytes, as far as is known
struct S_00567734_0
{
    u8 unk0[0x278];
};

// 0x278 bytes, as far as is known
struct S_0026FB60__0
{
    u8 unk0[0x278];
};

// 0x20 bytes, as far as is known
struct S_0026FB60__64_0
{
    u8 unk0[0x1d];
    u8 unk1D; // 1D
    u8 unk1E[0x2];
};

// 0x8 bytes, as far as is known
struct S_00584150
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00130B74_10
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_003FA4EC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001B8EDC_13C_20
{
    S_001B8EDC_13C_20_0* unk0; // 0
};

// 0x50 bytes, as far as is known
struct S_0013B020_14
{
    u8 unk0[0x48];
    sead::SafeString unk48; // 48
};

// 0x4 bytes, as far as is known
struct S_0026EEE0_4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00270C14_8
{
    LightSet* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0026F78C_4
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_0026F78C_4_8* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0026F78C_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0026F910_4
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_0026F910_4_8* unk8; // 8
};

// 0x5c bytes, as far as is known
struct S_0026F910_4_8_0
{
    u8 unk0[0x54];
    f32 unk54; // 54
    f32 unk58; // 58
};

// 0x28 bytes, as far as is known
struct S_0026FCE8_2C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
};

// 0x28 bytes, as far as is known
struct S_0026FCE8_28
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_002C30E8_14_8
{
    S_002C30E8_14_8_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_002C329C_14
{
    u8 unk0[0x4];
    S_002C329C_14* unk4; // 4
    S_002FFDE8* unk8; // 8
};

// 0xe0 bytes, as far as is known
struct S_002E361C_0
{
    u8 unk0[0xd8];
    S_002E361C_0_D8* unkD8; // D8
    S_002E361C_0_DC* unkDC; // DC
};

// 0x144 bytes, as far as is known
struct S_002E361C_0_DC
{
    u8 unk0[0x2c];
    sead::Vector3f unk2C; // 2C
    u8 unk38[0x108];
    S_002E361C_0_DC* unk140; // 140
};

// 0x90 bytes, as far as is known
struct S_00131244
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_00115108 unk8; // 8
    u8 unk4C[0x4];
    s32 unk50; // 50
    s32 unk54; // 54
    S_001150CC unk58; // 58
    u8 unk8C[0x4];
};

// 0x134 bytes, as far as is known
struct S_002FFDE8_184
{
    u8 unk0[0x104];
    sead::Matrix34f unk104; // 104
};

// 0x14 bytes, as far as is known
struct S_002FFDE8_98
{
    u8 unk0[0x4];
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_003524B0_2C
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    S_003524B0_2C_14* unk14; // 14
};

// 0x169 bytes, as far as is known
struct S_003524B0_28
{
    u8 unk0[0x30];
    u8 unk30; // 30
    u8 unk31[0x137];
    u8 unk168; // 168
};

// 0x280 bytes, as far as is known
struct S_003F8470
{
    u8 unk0[0x27c];
    S_003F8470_27C* unk27C; // 27C
};

// 0x27c bytes, as far as is known
struct S_003F8470_27C
{
    u8 unk0[0x278];
    S_003F8470* unk278; // 278
};

// 0x10 bytes, as far as is known
struct S_003CB2E0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_00490724_14
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC[0x4];
};

// 0x8 bytes, as far as is known
struct S_00490724_1C
{
    u8 unk0; // 0
    u8 unk1[0x7];
};

// 0x3c8 bytes, as far as is known
struct S_004A3BF8
{
    u8 unk0[0x3c0];
    s32 unk3C0; // 3C0
    s32 unk3C4; // 3C4
};

// 0x8 bytes, as far as is known
struct S_004ADEDC_20
{
    sead::SafeString* unk0; // 0
    u8 unk4; // 4
    u8 unk5[0x3];
};

// 0x8c bytes, as far as is known
struct S_00503F50_658
{
    u8 unk0[0x4];
    S_00503F50_658_4* unk4; // 4
    u8 unk8[0x80];
    u8 unk88; // 88
    u8 unk89; // 89
    u8 unk8A[0x2];
};

// 0x4 bytes, as far as is known
struct S_004CEF4C
{
    u8 unk0[0x4];
};

// Changes its strength slowly. Where a height is given, the distances follow the camera so that the fog stays on the ground.
// 0x94 bytes, as far as is known
class Fog
{
public:
    Fog(); // 00504AEC
    void updateDistances(); // 00504804

    ModelResource* mResource; // 0
    FogData* mData; // 4
    f32 mNear; // 8
    f32 mFar; // C
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x58];
    u8 mIndex; // 70
    u8 unk71[0x3];
    f32 mDensity; // 74
    f32 mTargetDensity; // 78
    s32 mFrame; // 7C
    s32 mFrameNum; // 80
    f32 mRate; // 84
    bool mIsEnabled; // 88
    bool mIsColorDirty; // 89
    bool mIsTableDirty; // 8A
    u8 unk8B[0x1];
    f32 mNearHeight; // 8C
    f32 mFarHeight; // 90
};

// 0x4 bytes, as far as is known
struct S_00504804_7C
{
    u8 unk0[0x4];
};

// 0x3c bytes, as far as is known
struct S_00504AEC_4
{
    u8 unk0[0x30];
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
};

// 0x4 bytes, as far as is known
struct S_00503F50_60
{
    Fog* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0026FB60__64
{
    S_0026FB60__64_0* unk0; // 0
};

// 0xcc bytes, as far as is known
struct S_002FFDE8
{
    u8 unk0[0x98];
    S_002FFDE8_98* unk98; // 98
    sead::Matrix34f unk9C; // 9C
};

// 0x28 bytes, as far as is known
struct S_00561F74_
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_003CBF44 unk8; // 8
};

// 0x200 bytes, as far as is known
struct S_003CC288
{
    f32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x1f4];
    f32 unk1FC; // 1FC
};

// 0x40 bytes, as far as is known
struct S_0051E918
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
};

// 0x10 bytes, as far as is known
struct S_0014A168_50
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

namespace nn { namespace math { void MTX34Mult(sead::Matrix34f* out, sead::Matrix34f* a, sead::Matrix34f* b); } } // 00114E74
namespace nn { namespace math { void VEC3Transform(sead::Vector3f* out, sead::Matrix34f* matrix, sead::Vector3f* vector); } } // 00115074
void writeMatrixUniform(u32* commands, sead::Matrix34f* matrix, u32 header); // 001150CC
void writeMatrixUniform(u32* commands, sead::Matrix44f* matrix, u32 header); // 00115108
void requestTouchReset(void* windowFocusMgr, s32 padIndex); // 00166488
void* createWindowFocusMgr(sead::Heap* heap); // 001664CC
void updateWindowFocus(void* windowFocusMgr); // 00166720
void loadModelsOfProfiles(s32 kind); // 002610A0
u32* writeCameraFog(StereoRenderCamera* camera, u32* commands); // 0026EB74
s32 wrapParticlesOnScreen(S_002E361C* arg); // 002E361C
void updateOffscreenCamera(S_002FFDE8* renderer); // 002FFDE8
s32 getCaptureHeapSize(); // 003239BC
void setEmitterLightColor(s32 a0, nw::eft::EmitterSet* emitterSet, S_00352034* color); // 00352034
void setup2DDraw(RenderViewport* viewport); // 003A10E0
u32* writeDefaultShaderPrologue(u32* commands); // 003CB2E0
u32* writeStencilOff(u32* commands, bool isFlushing); // 003CBA0C
u32* writeDefaultPixelState(u32* commands, bool isFlushing); // 003CBA44
u32* writeDefaultState(u32* commands); // 003CBF44
void packFogTable(S_003CC288_* commands, S_003CC288* table, f32 lastDifference); // 003CC288
namespace nn { namespace math { void SinCosFIdx(f32* sin, f32* cos, f32 angle); } } // 003E183C
namespace nn { namespace math { sead::Matrix44f* MTX44FrustumPivot(sead::Matrix44f* out, s32 posture, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far); } } // 003E18CC
void updateBillboards(H3dSkeletonState* skeleton, sead::Matrix34f* view, sead::Matrix34f* inverseView); // 003FA428
void makeBillboardMatrix(s32 kind, sead::Matrix34f* out, sead::Matrix34f* view, sead::Matrix34f* world, void* bone); // 003FBA70
f32 makeFogTable(S_003CC288* table, s32 type, sead::Matrix44f* inverseProjection, f32 near, f32 far, f32 density, f32 cameraNear, f32 cameraFar); // 003FBEE8
namespace nw { namespace lyt { void initialize(nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator); } } // 003FD6D8
namespace nw { namespace lyt { void setAllocator(nw::os::IAllocator* allocator); } } // 00404350
namespace nw { namespace lyt { void* allocateDeviceMemory(s32 size, s32 alignment); } } // 00404478
void multiplyMatrix(sead::Matrix33f* out, sead::Matrix34f* a, sead::Matrix33f* b); // 004916EC
void multiplyMatrix(sead::Matrix44f* out, sead::Matrix44f* a, sead::Matrix34f* b); // 00492604
bool intersectRayPlaneForward(Ray* ray, Plane* plane, f32* distance); // 0049EE1C
void func_004A3B14(xlink::SystemELink* a0); // 004A3B14
void func_004A3BF8(S_004A3BF8* a0); // 004A3BF8
bool loadMessageFile(void* file, const sead::SafeString& name, s8 a2, sead::Heap* heap); // 004AF2A0
void initMessageFile(void* file); // 004AF390
void* destroyMessageFile(void* file); // 004AF3B0
void createPartArrays(ModelData* model, ModelBounds* bounds, ModelVisibleRuns* runs, sead::Heap* heap, sead::Heap* secondHeap); // 00522FA4
u32* writeRenderTarget(AppFramework* graphics, u32* commands, s32 screen); // 0054D264
u32* writeCullMode(nn::gr::CullingTest* state, u32* commands, bool isWritingAccess); // 00561F74
u32* writeLogicOp(nn::gr::LogicOp* state, u32* commands, bool isWritingAccess); // 00561FF0
u32* writeAlphaTest(nn::gr::AlphaTest* state, u32* commands, bool isWritingAccess); // 00562430
void nngxAdd3DCommandNoCacheFlush(void* address, s32 size); // 005FEF5C
void nngxAddB2LTransferCommand(void* source, s32 sourceWidth, s32 sourceHeight, s32 sourceFormat, void* destination, s32 width, s32 height, s32 format, s32 antiAliasing, bool isFlipped, s32 blockSize); // 005FF018
void nngxAddBlockImageCopyCommand(void* source, s32 sourceWidth, s32 sourceInterval, void* destination, s32 width, s32 interval, s32 size); // 005FF064
void nngxAddJumpCommand(void* address, s32 size); // 005FF104
namespace nngx { bool isRunning(); } // 00600624
namespace nngx { bool isRunning(nngx::Cmdlist* cmdlist); } // 00600634
void heapSort(void* array, s32 compare, s32 first, s32 last); // 00689C8C

extern u8 data_006C57E0[];
extern u8 data_006F4F48[];
extern u8 data_006F5988[];
extern u8 data_006F6AD8[];
extern EffectMgr* sEffectMgr;
extern sead::IDisposer* sEffectMgrDisposer;
extern EffectSystem* sEffectSystem;
extern sead::IDisposer* sEffectSystemDisposer;
extern u32 sEffectDebugFlags;
extern LayoutMgr* sLayoutMgr;
extern sead::IDisposer* sLayoutMgrDisposer;
extern f32 sLayoutCameraFovy;
extern sead::IDisposer* sWindowFocusMgrDisposer;
extern LayoutArchiveMgr* sLayoutArchiveMgr;
extern sead::IDisposer* sLayoutArchiveMgrDisposer;
extern CullingMgr* sCullingMgr;
extern sead::IDisposer* sCullingMgrDisposer;
extern WorldRenderer* sWorldRenderer;
extern sead::IDisposer* sWorldRendererDisposer;
extern sead::IDisposer* sFogMgrDisposer;
extern f32 sFogNoDistance;
extern sead::IDisposer* sDefaultShaderMgrDisposer;
extern LightMgr* sLightMgr;
extern sead::IDisposer* sLightMgrDisposer;
extern sead::IDisposer* sFilterMgrDisposer;
extern OffscreenMgr* sOffscreenMgr;
extern sead::IDisposer* sOffscreenMgrDisposer;
extern ModelResourceMgr* sModelResourceMgr;
extern sead::IDisposer* sModelResourceMgrDisposer;
extern SceneEnvMgr* sSceneEnvMgr;
extern sead::IDisposer* sSceneEnvMgrDisposer;
extern ShadowMgr* sShadowMgr;
extern sead::IDisposer* sShadowMgrDisposer;
extern PauseMenuMgr* sPauseMenuMgr;
extern sead::IDisposer* sPauseMenuMgrDisposer;
extern FontMgr* sFontMgr;
extern sead::IDisposer* sFontMgrDisposer;
extern sead::IDisposer* sMessageMgrDisposer;
extern FaderMgr* sFaderMgr;
extern sead::IDisposer* sFaderMgrDisposer;
extern GameResourceMgr* sGameResourceMgr;
extern TaskRender* sTaskRender;
extern nw::os::IAllocator* sLayoutDeviceAllocator;
extern sead::FrameBuffer* sCurrentFrameBuffer;
extern sead::Graphics* sGraphics;
extern sead::PrimitiveRenderer* sPrimitiveRenderer;
extern sead::Heap* sMessageProjectHeap;
extern s32 sIdentityMtx34Guard;
extern ActorProfile* sActorProfiles[640];
extern sead::TaskClassId sFaderClassIds[15];
extern f32 data_0079D140;
extern sead::Vector3f* data_007A9240;
extern sead::Vector3f* data_007A9244;
extern sead::Matrix34f sIdentityMatrix;
extern sead::Matrix34f sIdentityMtx34;
