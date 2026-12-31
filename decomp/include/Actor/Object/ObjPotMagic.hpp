#pragma once

#include "Actor/Actor.hpp"
#include "Actor/AnimRequestTrack.hpp"
#include "Gfx/H3dAnimPrimitive.hpp"
#include "Gfx/H3dAnimTarget.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class AnimBinding;
class AnimKeyCache;
class AnimKeyCaches;
class AnimRequest;
class Animator;
class CollisionBody;
class CollisionShape;
class H3dAnimElement;
class H3dAnimFrame;
class H3dAnimation;
class H3dBlendWeights;
class H3dBoneTransform;
class H3dCurve;
class H3dModel;
class H3dSkeletonState;
class H3dTransform;
class ModelResource;
class ObjPotMagic;
struct S_0016898C_0;
struct S_0016898C_1C;
struct S_0016898C_8;
struct S_003E1DC8;
struct S_00522F44;
struct S_ObjPotMagic_40C;
struct S_ObjPotMagic_418;
struct S_ObjPotMagic_418_0;
struct S_ObjPotMagic_424;
struct S_ObjPotMagic_42C;

// 0x40 bytes, as far as is known
class H3dBoneTransform
{
public:
    bool normalize(f32 scaleWeight, f32 rotationWeight, f32 translationWeight); // 006784F8

    u32 mFlags; // 0
    sead::Vector3f mScale; // 4
    sead::Matrix34f mMatrix; // 10
};

// 0x4 bytes, as far as is known
struct S_ObjPotMagic_40C
{
    u8 unk0[0x4];
};

// What an animator plays next, and over how many frames it blends into it.
// 0x5c bytes, as far as is known
class AnimRequest
{
public:
    AnimRequest() {}
    AnimRequest(s32 anim, s32 blendFrames, bool keepsPrevMoving); // 002C11E8

    s32 mTrackNum; // 0
    s32 mTrackNumMax; // 4
    AnimRequestTrack* mTracks; // 8
    AnimRequestTrack mTrackBuffer[3]; // C
    s32 mBlendFrames; // 54
    bool mKeepsPrevMoving; // 58
    u8 unk59[0x3];
};

// 0xc bytes, as far as is known
struct S_ObjPotMagic_418_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// What an animation does with one bone, material or mesh. mFlags has two bits for each of its curves: the lower for a constant instead of a curve, the one 8 bits up for a component that isn't animated.
// 0x30 bytes, as far as is known
class H3dAnimElement
{
public:
    void evaluateTransform(H3dTransform* out, f32 frame); // 00690C88
    s32 evaluateFloat(f32* out, f32 frame); // 006911F4
    s32 evaluateVector3(sead::Vector3f* out, f32 frame); // 00691234
    void evaluateBoneTransform(H3dBoneTransform* out, f32 frame); // 00690E0C
    void evaluateBakedBoneTransform(H3dBoneTransform* out, f32 frame); // 005680A0
    void evaluateBoneTransformCached(H3dBoneTransform* out, H3dAnimFrame* frame); // 00690ADC
    void blendBoneTransform(H3dBoneTransform* out, H3dAnimFrame* frame, f32 weight); // 00690F94
    void blendBakedBoneTransform(H3dBoneTransform* out, f32 frame, f32 weight); // 006912A8

    const char* mName; // 0
    H3dAnimTarget mTarget; // 4
    H3dAnimPrimitive mPrimitive; // 6
    u32 mFlags; // 8
    H3dCurve* mCurves[9]; // C
};

// For each part of an animation the number of the bone, material or mesh that it moves.
// 0x8 bytes, as far as is known
class AnimBinding
{
public:
    s32 bindMaterials(H3dAnimation* animation, H3dModel* model); // 003FA0B0
    s32 bindBones(H3dAnimation* animation, H3dModel* model); // 003FA1C8
    s32 bindMeshes(H3dAnimation* animation, H3dModel* model); // 003FA2E0
    void initialize(u16* indices, s32 num); // 003FA3F4

    u16* mIndices; // 0
    s32 mNum; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjPotMagic_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjPotMagic_418
{
    S_ObjPotMagic_418_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjPotMagic_424
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0016898C_0
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0016898C_8
{
    Animator* unk0; // 0
    u8 unk4[0x4];
};

// 0xc bytes, as far as is known
struct S_0016898C_1C
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_003E1DC8
{
    sead::Vector3f unk0; // 0
    f32 unkC; // C
};

// Remembers the last pair of keys of every curve of an animation, so that it need not be looked for each time.
// 0x8 bytes, as far as is known
class AnimKeyCaches
{
public:
    void initialize(AnimKeyCache* caches, s32 num); // 003FAF74
    void clear(); // 003FAEF8

    AnimKeyCache* mCaches; // 0
    s32 mNum; // 4
};

// The witch's pot; its brew stops moving once an event flag is set.
// 0x448 bytes
class ObjPotMagic : public Actor
{
public:
    enum State {
        cState_Wait = 0,
    };

    SEAD_RTTI_OVERRIDE(ObjPotMagic, Actor);
    ObjPotMagic(ActorParam* param); // 001940B4
    ~ObjPotMagic(); // 00194630
    virtual void calc(); // 00168E00 v1C
    void enterWait(); // 00194038
    void executeWait(); // 0019403C

    StateMachine<ObjPotMagic> mStateMachine; // 40C
    ModelResource* mModelResource; // 430
    ActorModel* mModel; // 434
    Animator* mAnimator; // 438
    CollisionShape* mShape; // 43C
    CollisionBody* mBody; // 440
    bool mHasMixStopped; // 444
    u8 unk445[0x3];
};

namespace nn { namespace math { void MatrixToQuaternion(sead::Quatf* out, sead::Matrix34f* matrix); } } // 003E1C24
namespace nn { namespace math { void QuaternionToMatrix(sead::Matrix34f* out, sead::Quatf* quat, bool clearsTranslation); } } // 003E1DC8
void applyVisibilityAnim(H3dAnimation* animation, S_00522F44* visibility, AnimBinding* binding, f32 frame); // 00567F30
void applySkeletalAnim(H3dAnimation* animation, H3dSkeletonState* skeleton, AnimBinding* binding, H3dAnimFrame* frame); // 006905DC
void blendSkeletalAnim(H3dAnimation* animation, H3dSkeletonState* skeleton, H3dBlendWeights* weights, AnimBinding* binding, f32 weight, H3dAnimFrame* frame); // 0069077C
