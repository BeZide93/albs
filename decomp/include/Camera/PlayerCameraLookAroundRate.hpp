#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class CameraFocus;
class CameraMgr;
class PlayerCamera;
class PlayerCameraInfo;
class PlayerCameraLookAroundRate;
class PlayerCameraOffset;
class PlayerCameraZoom;
class PlayerStateSword;
struct S_002E15CC;
struct S_0034D780_20;
struct S_0034E460;
struct S_0034F08C;
struct S_0034F510;
struct S_004AA9FC;
struct S_0053F400;
struct S_00541C38_410;
struct S_00541C38_424;
struct S_00547D48_410;
struct S_00553EC4_;
struct S_00553EC4__;
struct S_0055497C_90;
struct S_0055497C_94;
struct S_00554A2C_40C;
struct S_00554A2C_40C_18;
struct S_00559C64_;
struct S_00559C64_410;
struct S_00559C64__;
struct S_00589170;
class TowerCameraParam;
class VsGanonView;

// 0x24 bytes, as far as is known
struct S_0055497C_90
{
    u8 unk0[0x18];
    f32 unk18; // 18
    u8 unk1C[0x4];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_002E15CC
{
    f32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0034E460
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0034F08C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0034F510
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
class PlayerCameraLookAroundRate
{
public:
    PlayerCameraLookAroundRate(); // 002E12A0

    f32 mRate; // 0
    f32 mMinSpeed; // 4
    f32 mMaxSpeed; // 8
};

// How far the camera looks ahead of the player, plus the offsets of the area and of the tag in the room.
// 0x4c bytes, as far as is known
class PlayerCameraOffset
{
public:
    PlayerCameraOffset(); // 003704C8
    void reset(bool isJustReleased); // 0036FA1C
    void calc(PlayerCameraInfo* player, sead::Vector3f* at, bool hasNoFocus); // 0036FA58
    void applyLimit(); // 0036F590
    void stopAtWalls(sead::Vector3f* at, sead::Vector3f* playerPosition); // 0036F6C8
    bool keepPlayerInView(sead::Vector3f* at, sead::Vector3f* position, f32 height); // 0036F874
    void get(sead::Vector3f* outOffset, bool isLimited, u8* limitFlags); // 005581D4
    sead::Vector3f* getTagOffset(); // 005582E8
    F2 getViewLimit(f32* outSpeedFactor); // 00558370
    static f32 getAreaOffsetSpeed(); // 002E0458

    sead::Vector3f mOffset; // 0
    f32 mRate; // C
    u8 mPlayerKind; // 10
    bool mIsJustResumed; // 11
    bool mLooksFar; // 12
    bool mIsKind5; // 13
    bool mFollowsAt; // 14
    bool mIsJustReleased; // 15
    bool mHadNoFocus; // 16
    u8 mTagSearchNum; // 17
    s16 mRoom; // 18
    s16 mTagFrames; // 1A
    sead::Vector3f mTagOffset; // 1C
    sead::Vector3f mCurrentTagOffset; // 28
    sead::Vector3f mAreaOffset; // 34
    sead::Vector3f mLimit; // 40
};

// 0x10 bytes, as far as is known
struct S_004AA9FC
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
};

// 0x58 bytes, as far as is known
struct S_00541C38_410
{
    u8 unk0[0x34];
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    u8 unk4C[0xc];
};

// 0x4 bytes, as far as is known
struct S_00541C38_424
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00553EC4_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00553EC4__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_00554A2C_40C
{
    u8 unk0[0x18];
    S_00554A2C_40C_18* unk18; // 18
};

// 0x34 bytes, as far as is known
struct S_00554A2C_40C_18
{
    u8 unk0[0x34];
};

// Distance, field of view and height of the looked-at point, for normal play and for the wall, with the blend between the two.
// 0x20 bytes, as far as is known
class PlayerCameraZoom
{
public:
    void setMode(bool isWallMode, bool isAtOnce); // 0029F948
    void reset(); // 0029F9D0
    void calc(); // 0029FA1C
    f32 getAtHeight(PlayerCameraInfo* player); // 00542330
    f32 getModeAtHeight(bool isWallMode); // 00542350
    f32 getWallDistance(); // 00554D78

    bool mIsWallMode; // 0
    u8 unk1[0x3];
    f32 mTargetDistance; // 4
    f32 mDistance; // 8
    f32 mTargetFovy; // C
    f32 mFovy; // 10
    s32 mFrames; // 14
    s32 mDelay; // 18
    PlayerCamera* mCamera; // 1C
};

// 0x1c bytes, as far as is known
struct S_0055497C_94
{
    u8 unk0[0x18];
    f32 unk18; // 18
};

// 0x58 bytes, as far as is known
struct S_00559C64_410
{
    u8 unk0[0x34];
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    u8 unk4C[0xc];
};

// 0x4 bytes, as far as is known
struct S_00559C64_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00559C64__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00589170
{
    s32 unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_0034D780_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
};

// 0x5c bytes, as far as is known
struct S_0053F400
{
    u8 unk0[0x58];
    PlayerStateSword* unk58; // 58
};

// 0x4c bytes, as far as is known
struct S_00547D48_410
{
    u8 unk0[0x34];
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
};

// A box around the points that should be in the picture this frame; the camera moves toward its middle and backs off when the box is wide.
// 0x24 bytes, as far as is known
class CameraFocus
{
public:
    void add(sead::Vector3f* position, s32 priority); // 002E11A0
    void addInDistance(sead::Vector3f* position, s32 priority, f32 maxDistance); // 002E11AC
    bool keepPlayerInView(sead::Vector3f* outOffset, sead::Vector3f* at, sead::Vector3f* position, f32 height, PlayerCameraOffset* offset); // 002E12C0
    bool lookAround(sead::Vector3f* at); // 002E1424
    void clear(); // 002E1588
    void apply(sead::Vector3f* at, f32* distance, bool isRateUpdated, bool isCleared, bool isLookAround); // 002E15CC

    sead::Vector3f mMin; // 0
    sead::Vector3f mMax; // C
    f32 mRate; // 18
    s32 mPriority; // 1C
    f32 mMaxDistance; // 20
};

extern s32 cActorId_MapFloatRoom;
extern s32 cActorId_MapFloatFloor;
extern s32 cActorId_MapFloatAlways;
extern s32 cActorId_MapPartsMove;
extern u8 data_006F0FAC[];
extern u8 data_006F5D68[];
extern f32 sOffsetStartRate;
extern CameraMgr* sCameraMgr;
extern s32 sMaxWallAngleX;
extern s32 sMaxFieldWallAngleX;
extern s32 sWallAngleXStep;
extern s32 sFissureAngleX;
extern VsGanonView sVsGanonViews[1];
extern TowerCameraParam sTowerCameraParams[2];
extern sead::Vector2f sVector2Ones;
