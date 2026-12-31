#pragma once

#include "Camera/CameraControllerBuffer.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/CameraStackPush.hpp"
#include "Camera/CameraStackView.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class CameraController;
class CameraParam;
class PlayerCameraInfo;
class TagTowerCamera;

// The cameras that are asked for at the same time: the player's at the bottom, requested ones on top of it. The last one is shown; each remembers the view from before it.
// 0xf0c bytes
class CameraStack : public sead::IDisposer
{
public:
    CameraStack(); // 001E8DA8
    ~CameraStack(); // 001E8E48
    void clear(); // 001E89AC
    void start(CameraView* view, s32 angleY, PlayerCameraInfo* player); // 001E81A8
    void addFocus(sead::Vector3f* position, s32 priority); // 001E8448
    void addFocusInDistance(sead::Vector3f* position, s32 priority, f32 maxDistance); // 001E8508
    void hold(); // 001E85D8
    void release(); // 001E8620
    void toggleWallMode(); // 001E8A78
    void setVsGanon(s16 index, sead::Vector3f* center, bool keepsWallView); // 001E8C34
    void startRoomScroll(sead::Vector3f* outAt, s32* outAngleY); // 001E8C4C
    void setVsGanonAddDistance(f32 distance); // 001E8C64
    void setGanonPosition(sead::Vector3f* position); // 001E8C7C
    void calc(CameraView* outView, StereoCameraParam* outStereoParam, PlayerCameraInfo* player); // 001E8C8C
    void resetFollowRate(); // 001E8B28
    bool updateMove(CameraRequest* request, sead::Vector3f* at, CameraParam* param); // 001E8270
    bool push(CameraRequest* request, CameraView* view, sead::Vector3f* target, f32 distance, f32 addDistance, CameraParam* param, StereoCameraParam* stereoParam, f32* levelDistance, s32 addAngleX); // 001E804C
    bool updateTopMove(sead::Vector3f* target, CameraParam* param); // 001E8350
    bool remove(bool* outWasTop, CameraRequest* request); // 001E8660
    void setTowerCamera(TagTowerCamera* towerCamera); // 001E8BE4
    bool getPrevView(CameraView* outView, StereoCameraParam* outStereoParam); // 00530780
    f32 getDistance(); // 0053084C

    s32 mNextId; // 10
    CameraControllerBuffer mControllerBuffer[5]; // 14
    CameraControllerBuffer* mControllers; // E24
    s32 mNumMax; // E28
    s32 mFirst; // E2C
    s32 mNum; // E30
    CameraController* mTop; // E34
    CameraView mViewBuffer[4]; // E38
    CameraView* mViews; // EA8
    s32 mViewNumMax; // EAC
    s32 mFirstView; // EB0
    s32 mViewNum; // EB4
    StereoCameraParam mStereoParamBuffer[4]; // EB8
    StereoCameraParam* mStereoParams; // EE8
    s32 mStereoParamNumMax; // EEC
    s32 mFirstStereoParam; // EF0
    s32 mStereoParamNum; // EF4
    bool mIsBattleStart; // EF8
    u8 unkEF9[0x3];
    s32 mBlendFrames; // EFC
    sead::Vector3f mBlendAt; // F00
};
