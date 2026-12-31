#pragma once

#include "Camera/CameraBase.hpp"
#include "Camera/CameraRequest.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class CameraMgr;
class CameraParam;
class PlayerCameraInfo;
class SceneCameraParam;
class TagTowerCamera;

// The camera of the top screen: hands its projection and view to WorldRenderer and changes the depth of the 3D image step by step.
// 0x1f8 bytes
class MainCamera : public CameraBase
{
public:
    MainCamera(CameraMgr* a1); // 001222A0
    ~MainCamera(); // 001223BC
    bool isShaking(); // 0051D514
    void shake(s32 kind); // 00351BF0
    void start(PlayerCameraInfo* player, s32 a2, SceneCameraParam* sceneParam); // 00121DF8
    void startShortBlend(); // 0012159C
    void requestSceneParam(bool isWallMode); // 0012217C
    void addFocus(sead::Vector3f* position, s32 priority); // 001E8440
    void addFocusInDistance(sead::Vector3f* position, s32 priority, f32 maxDistance); // 001E8500
    void hold(); // 001E85D0
    void release(); // 001E8618
    void toggleWallMode(); // 001E8A70
    void setVsGanon(s16 index, sead::Vector3f* center, bool keepsWallView); // 001E8C2C
    void startRoomScroll(sead::Vector3f* outAt, s32* outAngleY); // 001E8C44
    void setVsGanonAddDistance(f32 distance); // 001E8C5C
    void setGanonPosition(sead::Vector3f* position); // 001E8C74
    void setTowerCamera(TagTowerCamera* towerCamera); // 001E8BDC
    void calc(PlayerCameraInfo* player); // 0012219C
    void resetFollowRate(); // 001E8B20
    void getParam(CameraParam* out); // 0051D530
    void updateMove(CameraRequest* request, sead::Vector3f* at, CameraParam* param); // 001E8268
    void updateTopMove(sead::Vector3f* target, CameraParam* param); // 001E8348
    f32 getDistance(); // 00530844

    SceneCameraParam* mSceneParam; // 1D8
    f32 mTargetLevelDistance; // 1DC
    s32 mLevelDistanceFrames; // 1E0
    u8 unk1E4[0x10];
    s32 mSceneParamRequest; // 1F4
};
