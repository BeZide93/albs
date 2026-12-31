#pragma once

#include "Gfx/H3dCurveFormat.hpp"
#include "Gfx/H3dCurveInterpolation.hpp"
#include "Gfx/H3dCurveRepeat.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class AnimBinding;
class AnimKeyCache;
class AnimKeyCaches;
class CullingIterator;
class H3dAnimElement;
class H3dAnimFrame;
class H3dAnimation;
class H3dBuildResult;
class H3dCullingNode;
class H3dCurve;
class H3dIndexRun;
class H3dMaterialStates;
class H3dMeshCulling;
class H3dModel;
class H3dModelBufferSizes;
class ModelBounds;
class ModelVisibleRuns;
class PartBounds;
class PartCuller;
struct S_00567588_C;
struct S_00567588__4;
class TextureBinding;
namespace sead { class BoundBox3f; }

// 0x14 bytes, as far as is known
struct S_00567588__4
{
    u8 unk0[0x11];
    u8 unk11; // 11
    u8 unk12[0x2];
};

// 0x4 bytes, as far as is known
struct S_00567588_C
{
    H3dAnimElement* unk0; // 0
};

// The bounds of one part of a model, as they are in the frame: a box for each node of the part's tree.
// 0x8 bytes, as far as is known
class PartBounds
{
public:
    sead::BoundBox3f* mBoxes; // 0
    s32 mBoxNum; // 4
};

// A tree of boxes: each node has the numbers of its two children, of the next node to look at when it is out of view, and of its index runs.
// 0x1c bytes, as far as is known
class H3dMeshCulling
{
public:
    bool findNext(CullingIterator* iterator, PartBounds* bounds, PartCuller* culler); // 00567198

    H3dCullingNode* mNodes; // 0
    s32 mNodeNum; // 4
    sead::BoundBox3f* mNodeBounds; // 8
    u8 unkC[0x4];
    H3dIndexRun* mRuns; // 10
    u8 unk14[0x4];
    u16 mShaderBools; // 18
    u16 mMatrixIndex; // 1A
};

// 0x20 bytes, as far as is known
class H3dCurve
{
public:
    f32 wrapFrame(f32 frame); // 00566F70
    f32 evaluate(f32 frame); // 005670A0
    F2 evaluateCached(AnimKeyCache* caches, f32 frame); // 005670D8
    void evaluateBakedQuat(sead::Quatf* out, f32 frame); // 0068FC18
    void evaluateBakedVector3(sead::Vector3f* out, f32 frame); // 0068FD18

    f32 mStartFrame; // 0
    f32 mEndFrame; // 4
    H3dCurveRepeat mPreRepeat; // 8
    H3dCurveRepeat mPostRepeat; // 9
    u16 mIndex; // A
    H3dCurveInterpolation mInterpolation; // C
    H3dCurveFormat mFormat; // D
    u16 mKeyNum; // E
    f32 mValueScale; // 10
    f32 mValueOffset; // 14
    f32 mFrameScale; // 18
    f32 mInvDuration; // 1C
};

// 0x6 bytes, as far as is known
class CullingIterator
{
public:
    s16 mNode; // 0
    u8 mRun; // 2
    u8 mRunNum; // 3
    u8 mIndexShift; // 4
    u8 unk5[0x1];
};

// 0x8 bytes, as far as is known
class H3dIndexRun
{
public:
    u32 mIndexBuffer; // 0
    s32 mCount; // 4
};

// Where an animation is to be evaluated, and the caches that make it faster.
// 0x8 bytes, as far as is known
class H3dAnimFrame
{
public:
    f32 mFrame; // 0
    AnimKeyCache* mCaches; // 4
};

// 0x8 bytes, as far as is known
class H3dBuildResult
{
public:
    s32 mPosition; // 0
    s32 mResult; // 4
};

void initModelBounds(H3dBuildResult* out, H3dModel* model, ModelBounds* bounds, s32 buffer, H3dModelBufferSizes* sizes); // 00566D08
void initModelVisibleRuns(H3dBuildResult* out, H3dModel* model, ModelVisibleRuns* runs, s32 buffer, H3dModelBufferSizes* sizes); // 00566E28
void applyMaterialAnim(H3dAnimation* animation, H3dMaterialStates* materials, AnimBinding* binding, TextureBinding* textures, f32 frame, f32 defaultValue, AnimKeyCaches* caches); // 00567588
void markAnimatedMaterials(H3dAnimation* animation, H3dMaterialStates* materials, AnimBinding* binding); // 005675BC
