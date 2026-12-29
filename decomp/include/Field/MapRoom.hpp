#pragma once

#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionMgrCheckLists.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class CameraLimitArea;

// One room (area) of a map. Its states: Sleep, FadeIn, Active, FadeOut, Destroy.
// 0x50c bytes, as far as is known
class MapRoom
{
public:
    enum State {
        cState_Sleep = 0,
        cState_FadeIn = 1,
        cState_Active = 2,
        cState_FadeOut = 3,
        cState_Destroy = 4,
    };

    MapRoom(); // 0016ECBC
    virtual ~MapRoom(); // 0016F13C v00
    void executeSleep(); // 0016E7A4
    void enterSleep(); // 0016E898
    bool limitCamera(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition); // 005230BC
    bool limitLookAround(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition, sead::Vector3f* baseCameraPosition); // 005230E0
    void markVisited(); // 0016E8A8
    void startCameraLimit(); // 0016E87C
    void setCameraLimitArea(CameraLimitArea* area); // 0016E9D4
    void enterFadeIn(); // 0016E930
    void executeFadeIn(); // 0016E7AC
    void enterActive(); // 0016E8F8
    void executeActive(); // 0016E7A8
    void enterFadeOut(); // 0016E9D0
    void executeFadeOut(); // 0016E834
    void enterDestroy(); // 0016E95C
    void executeDestroy(); // 0016E820
    void setParam(ActorParam* param); // 0016EA5C
    void calc(); // 0016EC48

    f32 mMinX; // 4
    f32 mFloorHeight; // 8
    f32 mMinZ; // C
    sead::Vector3f mMax; // 10
    ActorParam mParam; // 1C
    StateMachine<MapRoom> mStateMachine; // 2E0
    sead::PtrArrayImpl mShownRooms; // 304
    void* mShownRoomBuffer[4]; // 310
    sead::PtrArrayImpl mLinkedRooms; // 320
    void* mLinkedRoomBuffer[4]; // 32C
    s16 mEntrances[64]; // 33C
    s32 mEntranceNum; // 3BC
    s32 mIndex; // 3C0
    sead::Vector3f mCenter; // 3C4
    CameraLimitArea* mCameraLimitArea; // 3D0
    s32 mRails[8]; // 3D4
    s32 mRailNum; // 3F4
    f32 mFade; // 3F8
    s8 mSceneEnvIndex; // 3FC
    u8 mFadePriority; // 3FD
    bool mHasActors; // 3FE
    bool mKeepsCameraOut; // 3FF
    CollisionLists mCollisionLists; // 400
};
