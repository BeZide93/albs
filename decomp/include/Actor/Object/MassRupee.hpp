#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassRupeeState.hpp"
#include "Actor/Object/MassRupeeUnitDelegate.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Gfx/H3dAnimType.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class ActorProfile;
class AnimData;
class CollisionShape;
class ConstantColorHook;
class ContactInfo;
class H3dAnimation;
class H3dBone;
class H3dMaterialStates;
class H3dSkeletonState;
class HitInfo;
class MassBlock;
class MassRupee;
class MassRupeeUnit;
class ModelCreateArg;
class ModelData;
struct S_00133510_80;
struct S_00133510_8C;
struct S_0014DE98_30;
struct S_00506F38_8;
struct S_MassRupee_664;
class Shadow;
class TextureBinding;
namespace sead { class Heap; }

// An animation as its bch file has it.
// 0x20 bytes, as far as is known
class H3dAnimation
{
public:
    const char* mName; // 0
    u8 mFlags; // 4
    H3dAnimType mType; // 5
    u16 mCurveNum; // 6
    f32 mFrameNum; // 8
    H3dAnimElement** mElements; // C
    s32 mElementNum; // 10
    u8 unk14[0x4];
    const char**mTextureNames; // 18
    s32 mTextureNum; // 1C
};

// 0x3c bytes, as far as is known
class ModelCreateArg
{
public:
    ModelCreateArg() {}
    ModelCreateArg(ModelData* modelData); // 002C2C9C

    sead::SafeString mPath; // 0
    sead::SafeString mName; // 8
    ModelData* mModelData; // 10
    ActorModel* mSource; // 14
    s32 mFlags; // 18
    u8 mModelKind; // 1C
    u8 unk1D; // 1D
    u8 unk1E[0x2];
    sead::Heap* mMaterialHeap; // 20
    sead::Heap* mCommandHeap; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    H3dSkeletonState* mSkeletonState; // 30
    H3dMaterialStates* mMaterialStates; // 34
    bool mSharesMaterials; // 38
    u8 unk39; // 39
    u8 unk3A[0x2];
};

// 0x10 bytes, as far as is known
struct S_0014DE98_30
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x64 bytes, as far as is known
class H3dBone
{
public:
    u32 mFlags; // 0
    s16 mParent; // 4
    u8 unk6[0x2];
    sead::Vector3f mScale; // 8
    sead::Vector3f mRotation; // 14
    sead::Vector3f mTranslation; // 20
    sead::Matrix34f mInverseBindMatrix; // 2C
    u8 unk5C[0x8];
};

// One of the rupees that a MassRupee looks after.
// 0x30 bytes, as far as is known
class MassRupeeUnit
{
public:
    MassRupeeUnit(); // 00506FE4
    bool onHit(ContactInfo* contact); // 00506FC8

    MassRupeeState mState; // 0
    u8 unk1[0x3];
    ActorModel* mModel; // 4
    ConstantColorHook* mColorHook; // 8
    CollisionShape* mShape; // C
    HitInfo* mHitInfo; // 10
    MassRupeeUnitDelegate mHitDelegate; // 14
    Shadow* mShadow; // 24
    u16 mAmount; // 28
    u16 mColorFrame; // 2A
    u8 mKind; // 2C
    bool mIsUnlit; // 2D
    u8 unk2E[0x2];
};

// 0x4 bytes, as far as is known
struct S_MassRupee_664
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_00133510_80
{
    u8 unk0[0x8];
};

// 0x18 bytes, as far as is known
struct S_00133510_8C
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x58 bytes, as far as is known
struct S_00506F38_8
{
    u8 unk0[0x56];
    u8 unk56; // 56
    u8 unk57[0x1];
};

// Rupees that lie or float in a room, all of them in one actor. In a dark room only those that light falls on can be seen.
// 0x66c bytes
class MassRupee : public MassBase
{
public:
    SEAD_RTTI_OVERRIDE(MassRupee, MassBase);
    MassRupee(ActorParam* param); // 0050761C
    ~MassRupee(); // 00507AB8
    virtual void calc(); // 00507034 v1C
    virtual ActorModel* createBlockModel(MassBlock* block, s32 type, s32 resourceKind, s32 index); // 00506E2C v54
    bool isLit(s32 index, MassRupeeUnit* units); // 00506798
    void createColorStates(); // 005068F8
    void createUnits(); // 00506B68
    void updateAlpha(s32 index, MassRupeeUnit* units); // 00506F38

    sead::Buffer<MassRupeeUnit> mUnits; // 61C
    H3dMaterialStates* mColorStates[8]; // 624
    AnimData* mTwinkleAnim; // 644
    ModelData* mModelData; // 648
    AnimKeyCaches mTwinkleCaches; // 64C
    f32 mTwinkleFrame; // 654
    f32 mTwinklePrevFrame; // 658
    f32 mTwinkleSpeed; // 65C
    f32 mTwinkleEndFrame; // 660
    s32 mTwinkleLoopNum; // 664
    bool mIsTwinkleLoop; // 668
    u8 unk669[0x3];
};

ActorModel* createActorModel(ActorProfile* profile, ModelCreateArg* arg); // 0014DE98
void applyMaterialAnim(H3dMaterialStates* materials, AnimData* anim, AnimKeyCaches* caches, f32 frame); // 001699A0
void applyMaterialAnim(H3dAnimation* animation, H3dMaterialStates* materials, AnimBinding* binding, TextureBinding* textures, f32 frame, f32 defaultValue); // 0069021C
