#pragma once

#include "Camera/DirectCamera.hpp"
#include "Gfx/DirectProjection.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0048E924_0;
struct S_0055A478_0;
namespace nn { namespace ulcd { class CameraAxes; } }
namespace sead { class Camera; }
namespace sead { class Matrix44f; }
namespace sead { class Projection; }
namespace sead { class StereoCamera; }

// 0x1c bytes, as far as is known
struct S_0055A478_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x24 bytes, as far as is known
class nn::ulcd::CameraAxes
{
public:
    sead::Vector3f mRight; // 0
    sead::Vector3f mUp; // C
    sead::Vector3f mTarget; // 18
};

// 0x14 bytes, as far as is known
struct S_0048E924_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x2d0 bytes, as far as is known
class sead::StereoCamera
{
public:
    StereoCamera(); // 004956E0
    ~StereoCamera(); // 004940D0
    void initialize(); // 003E22CC
    void finalize(); // 003E2E68
    void calculateMatrices(sead::Projection* projection, sead::Camera* camera, f32 levelDistance, f32 factor); // 00495670
    void calculateMatricesReal(sead::Projection* projection, sead::Camera* camera, f32 levelDistance, f32 factor); // 004956A8

    sead::DirectProjection mLeftProjection; // 0
    sead::DirectProjection mRightProjection; // D4
    sead::DirectCamera mLeftCamera; // 1A8
    sead::DirectCamera mRightCamera; // 20C
    nn::ulcd::StereoCamera mStereoCamera; // 270
};

void getFrustumFromMatrix(f32* top, f32* bottom, f32* left, f32* right, f32* near, f32* far, sead::Matrix44f* matrix); // 0048A2C4
void calculateStereoMatrices(nn::ulcd::StereoCamera* stereoCamera, sead::DirectProjection* leftProjection, sead::DirectCamera* leftCamera, sead::DirectProjection* rightProjection, f32 levelDistance, f32 factor, sead::DirectCamera* rightCamera, sead::Projection* projection, sead::Camera* camera, s32 isReal); // 0048E924

extern f32 data_0079D148;
