#pragma once

#include "Camera/CameraRequest.hpp"
#include "Camera/CameraStackView.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class CameraParam;
class MainCamera;
class SceneCameraParam;
class TagTowerCamera;
namespace sead { class Heap; }

// 0x100 bytes, as far as is known
class CameraMgr
{
public:
    CameraMgr(); // 004ED898
    s32 startTrail(s32 rail); // 004ED18C
    void onStageStart(); // 004ED2F4
    void onStageSwitch(); // 004ED4B0
    void prepareCourse(); // 004ED394
    void update(); // 004ED740
    bool isInViewFrom(sead::Vector2f* outRate, sead::Vector3f* at, sead::Vector3f* position, f32 limitX, f32 limitY, f32 speedFactor, sead::Vector3f* target, sead::Vector3f* velocity); // 00588CFC
    bool isInScreen(sead::Vector3f* position, f32 limit); // 00588EEC
    sead::Vector3f* getAt(); // 00588F08
    sead::Vector3f* getPosition(); // 00588F14
    s32 getOutsideFlags(sead::Vector3f* position, f32 limit); // 00588F20
    s32 getOutsideFlagsXY(sead::Vector3f* position, f32 limitX, f32 limitY); // 00588F28
    bool getAreaOffset(sead::Vector3f* outOffset, sead::Vector3f* position); // 00589050
    s32 findFissure(sead::Vector3f* position, s32 angle, s32* wallAngle, f32 maxDistanceSq, bool isReversed); // 00589170
    void setTowerCamera(TagTowerCamera* towerCamera); // 004ED474
    void setVsGanon(s16 index, sead::Vector3f* center, bool keepsWallView); // 004ED4D4
    void addOffsetArea(s32 actorId); // 004ED4DC
    bool removeOffsetArea(s32 actorId); // 004ED550
    void setAddAngleX(s32 angleX); // 004ED534
    void setAddDistance(f32 distance); // 004ED600
    void ignoreFixedHeight(); // 004ED5E4
    void addFissure(s32 actorId); // 004ED620
    bool removeFissure(s32 actorId); // 004ED680
    void setVsGanonAddDistance(f32 distance); // 004ED678
    void setGanonPosition(sead::Vector3f* position); // 004ED714
    static void setNear(f32 near); // 00122C50
    s32 requestStairs(CameraRequest* request, bool isUp, bool isArrival); // 00121E74
    void getCurrentParam(CameraParam* param); // 00588FD4
    static void createInstance(sead::Heap* heap); // 004ED408
    void shake(s32 kind); // 004ED46C
    bool isShaking(); // 0051D50C
    bool isTrail(s32 actorId); // 00589030
    bool hasDistance(); // 0058959C

    u8 unk0[0x10];
    SceneCameraParam* mSceneParam; // 10
    u8 unk14[0x4];
    MainCamera* mCamera; // 18
    sead::Matrix34f mInverseView; // 1C
    u8 unk4C[0x30];
    s32 mTrailId; // 7C
    f32 mAddDistance; // 80
    f32 mLastAddDistance; // 84
    bool mIsAddDistanceChanged; // 88
    u8 unk89[0x3];
    s32 mAddAngleX; // 8C
    s32 mLastAddAngleX; // 90
    bool mIsAddAngleXChanged; // 94
    bool mIgnoresFixedHeight; // 95
    bool mLastIgnoresFixedHeight; // 96
    bool mIsFixedHeightChanged; // 97
    bool mIsZoomResetRequested; // 98
    bool mHasResumeAngleY; // 99
    u8 unk9A[0x2];
    s32 mResumeAngleY; // 9C
    s32 mFissureIds[8]; // A0
    s32 mOffsetAreaIds[8]; // C0
    u8 unkE0[0x1];
    bool mIsNextFocusWaiting; // E1
    u8 unkE2[0x2];
    CameraView mView; // E4
};

extern f32 sMainCameraFovy;
extern s32 sVector3iZero[3];
