#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class CommandWriter;
class Drawable;
class Frustum;
class H3dBlendWeight;
class H3dBlendWeights;
class H3dMaterialState;
class H3dMaterialStates;
class H3dMesh;
class H3dModel;
class H3dSkeletonState;
class JointCallback;
class MaterialHook;
class ModelBounds;
class ModelCreateArg;
class ModelData;
class ModelGroundColors;
class ModelVisibleRuns;
class PartCuller;
struct S_0012F7EC_0;
struct S_0012F7EC_178;
struct S_0012F7EC_1E4;
struct S_0012F7EC_40;
struct S_0012F7EC_60;
struct S_0012F7EC_8C;
struct S_0012F7EC_8C_50;
struct S_0012F7EC_94;
struct S_0012F7EC_94_0;
struct S_0012F7EC_94_0_C8;
struct S_00133510_80;
struct S_0023328C;
struct S_00233370;
struct S_004CE68C_1C;
struct S_004CE68C_20;
struct S_004CEF4C;
struct S_00522F44;
struct S_005666D4;
struct S_005666D4_;
struct S_C_006EBEF0_1C;
struct S_C_006EBEF0_48;
struct S_C_006EBEF0_54;
class VisibleModel;
class WorldRenderer;
namespace sead { class Color4u8; }
namespace sead { class Heap; }

// 0x4 bytes, as far as is known
struct S_0012F7EC_178
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0012F7EC_1E4
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_004CE68C_20
{
    s32 unk0; // 0
    MaterialHook* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x5c1c bytes, as far as is known
struct S_0023328C
{
    u8 unk0[0x5c1c];
};

// 0x5c1c bytes, as far as is known
struct S_00233370
{
    u8 unk0[0x5c1c];
};

// 0x14 bytes, as far as is known
struct S_0012F7EC_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_0012F7EC_94
{
    S_0012F7EC_94_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_0012F7EC_94_0_C8
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x60 bytes, as far as is known
struct S_005666D4_
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x34];
    s32 unk4C; // 4C
    u8 unk50[0x4];
    s32 unk54; // 54
    u8 unk58[0x4];
    s32 unk5C; // 5C
};

// How much of the scale, rotation and translation of each bone the blended animations have given so far.
// 0x8 bytes, as far as is known
class H3dBlendWeights
{
public:
    void initialize(f32* values, s32 num); // 003FA4B8
    bool normalizeTransforms(H3dSkeletonState* skeleton); // 00678674

    H3dBlendWeight* mWeights; // 0
    s32 mValueNum; // 4
};

// 0xc bytes, as far as is known
struct S_0012F7EC_40
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// An entry of the renderer's list of visible models.
// 0x8 bytes, as far as is known
class VisibleModel
{
public:
    ActorModel* mModel; // 0
    bool mIsRemoved; // 4
    u8 unk5[0x3];
};

// 0xc bytes, as far as is known
struct S_0012F7EC_60
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x54 bytes, as far as is known
struct S_0012F7EC_8C
{
    u8 unk0[0x50];
    S_0012F7EC_8C_50* unk50; // 50
};

// 0xc4 bytes, as far as is known
struct S_0012F7EC_8C_50
{
    u8 unk0[0xb4];
    s32 unkB4; // B4
    s32 unkB8; // B8
    s32 unkBC; // BC
    s32 unkC0; // C0
};

// 0xc bytes, as far as is known
struct S_004CE68C_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xcc bytes, as far as is known
struct S_0012F7EC_94_0
{
    u8 unk0[0x7];
    u8 unk7; // 7
    u8 unk8[0xc0];
    S_0012F7EC_94_0_C8* unkC8; // C8
};

// 0xc bytes, as far as is known
class H3dBlendWeight
{
public:
    f32 mScale; // 0
    f32 mRotation; // 4
    f32 mTranslation; // 8
};

// 0x8 bytes, as far as is known
struct S_005666D4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00522F44
{
    const char* unk0; // 0
    S_00133510_80* unk4; // 4
    bool unk8; // 8
    u8 unk9[0x3];
};

// 0x178 bytes
class ActorModel : public sead::IDisposer
{
public:
    ActorModel(); // 004D08D4
    ~ActorModel(); // 004D0A60
    SEAD_RTTI_BASE(ActorModel);
    virtual void setPriority(u8 priority); // 004CF230 v10
    virtual Drawable* createDrawable(H3dMesh* mesh); // 004CE738 v14
    virtual void setDrawAlpha(s32 priorityOffset, f32 alpha); // 004CF514 v18
    virtual ActorModel* initialize(ModelData* model, H3dMaterialStates* materials, H3dSkeletonState* skeleton, ModelCreateArg* arg); // 004CE0BC v1C
    void setOnBottomScreen(s32 isOnBottom, s32 drawable); // 004CE4C8
    void setAfterBottomLayout(s32 isAfterLayout); // 004CF118
    void setAfterLayout(s32 isAfterLayout); // 004CF294
    void setRegistered(bool isRegistered, s32 mesh); // 004CF864
    void getBoundingSphere(sead::Vector3f* center, f32* radius); // 004CFF28
    void setGroundMaterial(s32 material); // 004D0194
    void setGroundKind(s32 kind); // 004D0268
    s32 findJoint(const sead::SafeString& name); // 00564A78
    s32 findMaterial(const sead::SafeString& name); // 00584CC8
    s32 findMesh(const sead::SafeString& name); // 00584C14
    void setMeshVisible(bool isVisible, s32 mesh); // 004CEA18
    void setVisible(bool isVisible); // 004CF478
    void updateMatrix(); // 004CEAF0
    void resetMaterial(s32 material); // 00566C10
    bool updateVisibility(s32 frame); // 004CEF4C
    void updateDrawables(sead::Matrix34f* view, sead::Matrix34f* inverseView, bool isUpdatingMatrix); // 004D033C
    void drawOffscreen(bool isOffscreen); // 004CE008
    void onReload(sead::Heap* heap); // 004D0804
    u32* getConstantColor(s32 material, s32 index); // 00584CA8
    const char* getMeshName(s32 mesh); // 00584BC4
    void setMaterialColor(s32 material, s32 index, sead::Color4u8* color); // 004D00E4
    void* setConstantColor(s32 material, s32 index, u32* color); // 004CF5DC
    void setTextureScaleU(f32 scale); // 002C1540
    void setTextureOffsetU(f32 offset); // 002C15CC
    void setMeshLayer(u8 layer); // 004D0134
    void setGlowFlag(bool isOn); // 004D02E8
    void resetLightSet(); // 004CF51C
    s32 getGroundMaterial(); // 00584E64
    s32 getGroundKind(); // 00584E70
    void writeTransitionColors(CommandWriter* writer, H3dMaterialState* state); // 004CF6E0
    void setLightSet(s32 index, bool isForAllMaterials, bool isForced); // 004CE804
    void setMaterialFlag400(s32 a1, s32 material); // 004D01E0
    f32 getTiltBackRate(); // 00584D14
    void setCullingOff(bool isOff); // 004CE768
    void excludeBones(Animator* animator, const sead::SafeString& jointName); // 00584D1C
    f32 getTiltFrontRate(); // 00584E00
    void setMaterialAlpha(s32 material, s32 color, s32 alpha); // 004CF5B0
    void setScale(f32 scale); // 004D08B8
    void cullParts(ModelBounds* bounds, ModelVisibleRuns* runs, sead::Matrix34f* matrix, PartCuller* culler); // 004CFA28
    s32 isInFrustum(sead::Matrix34f* matrix, Frustum* frustum); // 004CF600

    sead::ListNode unk10; // 10
    ActorModel* unk18; // 18
    S_C_006EBEF0_1C* unk1C; // 1C
    H3dMaterialStates* mMaterialStates; // 20
    H3dSkeletonState* mSkeletonState; // 24
    u8* mNodeVisibility; // 28
    u8 unk2C[0x4];
    bool mIsVisible; // 30
    u8 unk31[0x3];
    H3dBlendWeights mBlendWeights; // 34
    sead::ListNode unk3C; // 3C
    ActorModel* unk44; // 44
    S_C_006EBEF0_48* unk48; // 48
    VisibleModel* mVisibleModel; // 4C
    ModelData* mModelData; // 50
    S_C_006EBEF0_54* unk54; // 54
    S_004CEF4C* unk58; // 58
    sead::PtrArray<Drawable> mDrawables; // 5C
    sead::PtrArrayImpl mExtraDrawables; // 68
    sead::Vector3f mScale; // 74
    sead::Matrix34f mMatrix; // 80
    u8 unkB0[0x54];
    sead::Matrix34f mViewMatrix; // 104
    f32 mTiltBackRate; // 134
    f32 mTiltFrontRate; // 138
    s32 mCullingIndex; // 13C
    sead::Vector3f mBoundCenter; // 140
    f32 mBoundRadius; // 14C
    ModelGroundColors* mGroundColors; // 150
    f32 mDrawAlpha; // 154
    f32 mAlpha; // 158
    s32 mLightSetIndex; // 15C
    s32 unk160; // 160
    u32 mFlags; // 164
    u8 mVisibleFlags; // 168
    u8 mLastVisibleFlags; // 169
    u8 mPriority; // 16A
    bool mUsesBoneMatrix; // 16B
    JointCallback* mJointCallback; // 16C
    s32 unk170; // 170
    s32 unk174; // 174
};

void func_00130040(WorldRenderer* a0, Drawable* a1); // 00130040
void func_001302A8(WorldRenderer* a0, Drawable* a1); // 001302A8
s32 func_0023328C(S_0023328C* a0, ActorModel* a1); // 0023328C
void func_00233370(S_00233370* a0, s32 a1); // 00233370
void func_0048C428(sead::PtrArrayImpl* a0, s32 a1); // 0048C428
void attachMaterialHook(ActorModel* model, s32 material, MaterialHook* hook); // 004CE68C
void func_00522F44(ModelData* a0, S_00522F44* a1, sead::Heap* a2); // 00522F44
void func_005666D4(S_005666D4* a0, H3dModel* a1, S_00522F44* a2, s32 a3, s32 a4); // 005666D4
