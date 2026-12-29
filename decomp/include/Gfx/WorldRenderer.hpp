#pragma once

#include "Actor/ActorModel.hpp"
#include "Gfx/ActorModelNode.hpp"
#include "Gfx/FrustumProjection.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Gfx/WorldRendererCmdlistDelegate.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "Types.hpp"

class CommandList;
class CullingThread;
class Drawable;
class RenderCamera;
class StereoCameraParam;
class StereoRenderCamera;
class UraTexture;
namespace sead { class Camera; }
namespace sead { class DirectProjection; }
namespace sead { class Heap; }
namespace sead { class LookAtCamera; }
namespace sead { class Matrix44f; }
namespace sead { class PerspectiveProjection; }
namespace sead { class Projection; }

// Culls and draws the world's models. There are three lists for the top screen, each with cameras of its own: the world, what is drawn after the first effects, and what is drawn above the layouts.
// 0x2c34 bytes
class WorldRenderer
{
public:
    WorldRenderer(); // 00132A20
    virtual ~WorldRenderer(); // 00133410 v00
    void copyLightCommands(s32 a1); // 0012FDB4
    static void createInstance(sead::Heap* heap); // 0012F77C
    void addBottomDrawable(Drawable* drawable); // 0012F7EC
    void addDrawable(Drawable* drawable, bool isLocked); // 0012F880
    bool createUraTextures(); // 0012F914
    void selectCamera(s32 screen, s32 list); // 0012FC20
    void drawDrawables(u32** commands, s32 pass); // 00130160
    void selectList(s32 list); // 00130334
    void drawCurrentList(u32** commands, s32 pass, bool isAll); // 001304F0
    void recordWorld(); // 0013066C
    void drawPass(u32** commands, StereoRenderCamera* camera, s32 pass); // 001309A4
    void recordAfterEffects(); // 00130AA0
    void registerDrawable(Drawable* drawable, bool isLocked); // 00130B74
    void writeCamera(sead::Matrix34f* view, sead::Matrix44f* projection, u32** commands); // 00130C1C
    void unregisterDrawable(Drawable* drawable, bool isLocked); // 001310F4
    void recordAfterLayouts(); // 0013117C
    u32* writeCameraUniforms(u32* commands, sead::Matrix34f* view, sead::Matrix44f* projection); // 00131244
    void calc(bool isCovered); // 001312BC
    void drawWorld(s32 screen); // 001321B8
    void createModels(); // 00132384
    void drawAfterEffects(s32 screen); // 001326D8
    void drawAfterLayouts(s32 screen); // 00132784
    StereoRenderCamera* getCamera(); // 001329B4
    sead::Camera* getViewCamera(); // 0051E5B8
    sead::Matrix34f* getViewMatrix(); // 0051E6AC
    sead::Matrix44f* getInverseProjectionMatrix(); // 0051E918
    sead::Matrix34f* getInverseViewMatrix(); // 0051E92C
    sead::DirectProjection* getMainProjection(); // 0051E5D8
    void setNear(f32 near); // 0012F75C
    void setFar(f32 far); // 0012F60C
    void setProjection(sead::PerspectiveProjection* projection); // 0013080C
    void setLookAtCamera(sead::LookAtCamera* camera); // 0012FD38
    StereoCameraParam* getStereoParam(); // 0013031C
    void updateTilt(sead::LookAtCamera* camera); // 0012FDD0
    sead::Matrix33f* makeTiltMatrix(sead::Matrix33f* out, sead::Vector3f* front, f32 backRate, f32 frontRate); // 0051E5F8
    s32 getTiltAngle(sead::Vector3f* front, f32 backRate, f32 frontRate); // 0051E84C
    f32 getTiltRate(sead::Vector3f* front, f32 backRate, f32 frontRate); // 0051E8AC
    void destroyUraTextures(); // 0012F62C
    void addOffscreenDrawable(Drawable* drawable); // 0012F8E8
    void addModel(ActorModel* model); // 001329C4
    void drawRoomOffscreen(s32 room); // 001303C8
    void resetActorLightSets(); // 00130134
    void addAfterLayoutDrawable(Drawable* drawable); // 00130778
    void removeAfterLayoutDrawable(Drawable* drawable); // 00130930
    void addBottomAfterLayoutDrawable(Drawable* drawable); // 001306E4
    void removeBottomAfterLayoutDrawable(Drawable* drawable); // 001308BC
    void removeBottomDrawable(Drawable* drawable); // 0012FBAC
    VisibleModel* addVisibleModel(ActorModel* model); // 001300D4

    u8 unk4[0x10];
    RenderContext mRenderContext; // 14
    WorldRendererCmdlistDelegate mCmdlistDelegate; // 30
    CommandList* mCommandLists[3]; // 40
    CommandList* mCurrentCommandList; // 4C
    ActorModelNode mActorModels; // 50
    sead::PtrArray<VisibleModel> mModels; // 5C
    VisibleModel* mFreeModels; // 68
    VisibleModel* mModelMemory; // 6C
    VisibleModel mModelPlaces[512]; // 70
    VisibleModel* mModelBuffer[512]; // 1070
    sead::PtrArray<Drawable> mDrawables; // 1870
    Drawable* mDrawableBuffer[512]; // 187C
    sead::PtrArray<Drawable> mOffscreenDrawables; // 207C
    Drawable* mOffscreenDrawableBuffer[512]; // 2088
    sead::PtrArrayImpl* mCurrentDrawables; // 2888
    sead::ListImpl mRegisteredDrawables; // 288C
    sead::ListImpl mBottomDrawables; // 2898
    sead::ListImpl mAfterEffectDrawables; // 28A4
    sead::ListImpl mAfterLayoutDrawables; // 28B0
    sead::ListImpl mBottomAfterLayoutDrawables; // 28BC
    sead::ListImpl* mCurrentList; // 28C8
    s32 mFrame; // 28CC
    StereoRenderCamera* mCameras[3]; // 28D0
    RenderCamera* mBottomCameras[3]; // 28DC
    StereoRenderCamera* mCurrentCamera; // 28E8
    CullingThread* mCullingThread; // 28EC
    Frustum mFrustum; // 28F0
    Frustum mCullingFrustum; // 296C
    sead::Vector3f mLastLookPosition; // 29E8
    f32 mCullingMargin; // 29F4
    sead::Camera* mViewCamera; // 29F8
    sead::Projection* mProjection; // 29FC
    sead::FrustumProjection mEyeProjection; // 2A00
    sead::OrthoProjection mOrthoProjection; // 2AAC
    nn::gr::BindSymbol mViewSymbol; // 2B58
    nn::gr::BindSymbol mProjectionSymbol; // 2B60
    sead::Vector3f mTiltAxis; // 2B68
    sead::Vector3f mTiltFront; // 2B74
    s32 mTiltAngle; // 2B80
    sead::Matrix33f mTiltMatrix; // 2B84
    s32 unk2BA8; // 2BA8
    sead::CriticalSection mDrawableLock; // 2BAC
    u8 unk2BC0[0x8];
    sead::CriticalSection mModelLock; // 2BC8
    u8 unk2BDC[0x8];
    ActorModel* mWorldModel; // 2BE4
    u32* mBlendCommands; // 2BE8
    s32 mBlendCommandNum; // 2BEC
    u32* mDepthCommands; // 2BF0
    s32 mDepthCommandNum; // 2BF4
    u32* mBlendColorCommand; // 2BF8
    u32* mStateCommands; // 2BFC
    s32 mStateCommandNum; // 2C00
    u32* mVertexResetCommands; // 2C04
    s32 mVertexResetCommandNum; // 2C08
    u8 unk2C0C[0x4];
    f32 mNear; // 2C10
    f32 mFar; // 2C14
    bool mIsTilted; // 2C18
    bool unk2C19; // 2C19
    bool mIsCullingEnabled; // 2C1A
    bool mCanUseCullingThread; // 2C1B
    bool mIsWorldHidden; // 2C1C
    bool mIsPaused; // 2C1D
    u8 mListSkipFlags; // 2C1E
    u8 mFlags; // 2C1F
    UraTexture* mUraTextures[2]; // 2C20
    sead::Heap* mUraHeap; // 2C28
    ActorModel* mStencilSphere; // 2C2C
    ActorModel* mStencilPlane; // 2C30
};
