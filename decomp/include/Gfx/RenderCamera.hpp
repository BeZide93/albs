#pragma once

#include "Camera/DirectCamera.hpp"
#include "Gfx/DirectProjection.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class Camera; }
namespace sead { class Projection; }

// A camera and its projection, each either calculated or given as a matrix (flags 1 and 2), and the fog that is seen through it.
// 0x528 bytes
class RenderCamera : public sead::IDisposer
{
public:
    RenderCamera(); // 0026ED38
    ~RenderCamera(); // 0026EEA8
    SEAD_RTTI_BASE(RenderCamera);
    virtual void updateMatrices(); // 0049224C v10
    virtual void copyFrom(RenderCamera* other); // 0053AB8C v14
    virtual sead::Camera* getCamera(bool isLeftEye); // 0053AB78 v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual sead::Projection* getProjection(bool isLeftEye); // 0053AB64 v20
    virtual sead::Projection* getCenterProjection(); // 0026EC68 v24
    virtual void setDefaultProjection(); // 0026EBF8 v28
    void setDefault(); // 0026EC7C

    sead::LookAtCamera mLookAtCamera; // 10
    sead::PerspectiveProjection mPerspectiveProjection; // 68
    sead::Matrix34f mInverseViewMatrix; // 120
    sead::Matrix44f mInverseProjectionMatrix; // 150
    sead::DirectCamera mDirectCamera; // 190
    sead::DirectProjection mDirectProjection; // 1F4
    u32 mFlags; // 2C8
    bool mIsFogEnabled; // 2CC
    bool mIsFogZFlipped; // 2CD
    u8 mFogColor[3]; // 2CE
    u8 unk2D1[0x3];
    u32 mFogTableCommands[132]; // 2D4
    s32 unk4E4; // 4E4
    s32 unk4E8; // 4E8
    s32 unk4EC; // 4EC
    s32 unk4F0; // 4F0
    s32 unk4F4; // 4F4
    s32 unk4F8; // 4F8
    s32 unk4FC; // 4FC
    s32 unk500; // 500
    s32 unk504; // 504
    s32 unk508; // 508
    s32 unk50C; // 50C
    s32 unk510; // 510
    s32 unk514; // 514
    s32 unk518; // 518
    s32 unk51C; // 51C
    s32 unk520; // 520
    bool mIsFogDirty; // 524
    u8 unk525[0x3];
};

inline RenderCamera::~RenderCamera()
{

}
