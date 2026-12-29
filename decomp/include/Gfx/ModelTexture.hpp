#pragma once

#include "Gfx/LookAtCamera.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/RenderStateCommands.hpp"
#include "Library/ThreadStart.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class ActorModel;
class CommandWriter;
class RenderViewport;
namespace sead { class FrameBuffer; }
namespace sead { class Heap; }

// Models are drawn into this texture before the screen is drawn; the painting on the wall comes from it.
// 0x18c bytes
class ModelTexture : public sead::IDisposer
{
public:
    ModelTexture(); // 0030022C
    ~ModelTexture(); // 00300548
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void clear(bool isByCpu); // 002FF4C0 v10
    virtual void draw(CommandWriter* writer); // 002FF5D0 v14
    void removeModel(ActorModel* model); // 002FF7D0
    void clearModels(); // 002FF73C
    void addModel(ActorModel* model, bool isMain); // 002FF74C
    void create(s32 width, s32 height, s32 maxModels, bool hasAlpha, sead::Heap* heap, s32 depthAddress); // 002FF8A4
    void requestDraw(); // 002FF5BC
    void cancelDraw(); // 00300218

    sead::ListNode mNode; // 10
    ModelTexture* mNodeOwner; // 18
    sead::ListImpl* mList; // 1C
    CommandBuffer mTextureCommands; // 20
    CommandBuffer mBindCommands; // 2C
    sead::FrameBuffer* mFrameBuffer; // 38
    sead::RenderBuffer mRenderBuffer; // 3C
    s32 mColorSize; // 84
    f32 mClearColor[4]; // 88
    RenderViewport* mViewport; // 98
    u8 unk9C[0x30];
    sead::LookAtCamera mCamera; // CC
    sead::Matrix44f mProjection; // 124
    f32 mScale; // 164
    s32 unk168; // 168
    sead::Vector3f mCenter; // 16C
    sead::PtrArrayImpl mModels; // 178
    ActorModel* mMainModel; // 184
    u32 mFlags; // 188
};
