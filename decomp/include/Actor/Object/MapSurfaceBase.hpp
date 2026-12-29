#pragma once

#include "Actor/Object/MapSurfaceKind.hpp"
#include "Actor/WaterSurface.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class MapSurfaceBase;
class MapSurfaceMeshes;

// Indices of a surface's meshes: one for each water level, another three for the levels once a flag is on, and the water's edge.
// 0x7 bytes, as far as is known
class MapSurfaceMeshes
{
public:
    MapSurfaceMeshes(); // 0058FB14

    u8 mLevels[6]; // 0
    u8 mEdge; // 6
};

// A water surface of a dungeon: water switches move it along a rail from one level to the next.
// 0x4bc bytes
class MapSurfaceBase : public WaterSurface
{
public:
    MapSurfaceBase(ActorParam* param); // 00279840
    ~MapSurfaceBase(); // 00279B84
    virtual void calc(); // 0027980C v1C
    void updateOnce(); // 002773B4
    void updateLevels(); // 00277648
    void updateOnOff(); // 002779D8
    void createOnce(); // 00277CE8
    void createLevels(); // 00278130
    void createOnOff(); // 00278BE0
    void createMain(); // 00278FF0

    s16 mWaterLevel; // 490
    u16 mWaterGroup; // 492
    ActorModel* mWaveModel; // 494
    Animator* mAnimator; // 498
    Animator* mSwitchAnimator; // 49C
    Animator* mWaveAnimator; // 4A0
    Animator* mStampAnimator; // 4A4
    bool mIsMoving; // 4A8
    bool mIsOn; // 4A9
    bool mIsMini; // 4AA
    MapSurfaceKind mSurfaceKind; // 4AB
    MapSurfaceMeshes mMeshes; // 4AC
    u8 mMeshOffset; // 4B3
    s16 mPrevWaterLevel; // 4B4
    s16 mMeshTimer; // 4B6
    s16 mWaveTimer; // 4B8
    s16 mStampTimer; // 4BA
};

inline MapSurfaceBase::~MapSurfaceBase()
{

}
