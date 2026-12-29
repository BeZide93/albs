#pragma once

#include "Field/Course.hpp"
#include "Field/CourseInfoKinStaFound.hpp"
#include "Field/MapAnim.hpp"
#include "Field/MapEntrance.hpp"
#include "Field/StageInfo.hpp"
#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class AnimData;
class DungeonMapMask;
class FieldAreaInfo;
class MapMgr;
class MapPlacement;
class MapRoom;
class MapRooms;
class MassRemovedFlags;
class ModelResource;
class RailPoint;
struct S_002BEE80_14;
struct S_004655A8_1C;
struct S_004655A8_1C_C;
struct S_00466BF8_1C;
struct S_00466BF8_1C_C;
struct S_004673C8_114;
struct S_00467448_11C;
struct S_00467448_120;
struct S_004675E0_114;
struct S_0046982C_0;
struct S_00581E5C_5B70;
class StageLocation;
class StageRemovedFlags;
namespace sead { class Heap; }

// The loaded map with its rooms and the flags that belong to it.
// 0x7ac0 bytes, as far as is known
class MapMgr
{
public:
    MapMgr(); // 004ADB44
    void load(); // 004ABA98
    bool isFlagOn(s32 num, s32 kind); // 005822A0
    void setFlag(s32 num, s32 kind, bool isOn); // 004AD9E8
    bool isRoomActive(s32 room); // 00581C9C
    bool isRemoved(s32 serial); // 00581AD8
    f32 getRoomHeightDiff(s32 room, s32 otherRoom); // 00581B58
    StageInfo* getStageInfo(s32 course, s32 stage); // 00582260
    void exitStage(); // 004AD918
    void prepareCourse(); // 004AC000
    void exitCourse(); // 004AB5F8
    void update(); // 004AD81C
    MapRoom* getCurrentMapRoom(); // 00581C5C
    bool isCameraLimitSmooth(); // 00581DAC
    bool limitCamera(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition); // 00581DF8
    bool limitLookAround(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition, sead::Vector3f* baseCameraPosition); // 005820C8
    f32 getFloorHeight(); // 00581F68
    void addRecentStage(StageLocation* location); // 004AC884
    void forgetStage(s32 stage); // 004ACBA0
    void clearMapFlags(); // 004ACDF4
    MapAnim* addAnim(AnimData* anim); // 004AD670
    s32 getRoomAt(sead::Vector3f* position); // 00581D48
    s32 getCurrentRoom(); // 00581D60
    bool hasRails(); // 00581B9C
    void addMassFlags(MassRemovedFlags* flags); // 004AD590
    void setRemoved(s32 serial, bool isRemoved); // 004AB6A8
    void clearRemoved(); // 004AB708
    void loadStageInfos(); // 004AB7F0
    void setReturnPosition(s32 angle, sead::Vector3f* position); // 004ACC90
    static void createInstance(sead::Heap* heap); // 004AC7EC
    void loadMapIcons(); // 004ACE20
    sead::PtrArrayImpl* getRails(); // 00582250
    void setFieldArea(FieldAreaInfo* area); // 004AD554
    bool isOtherFieldArea(FieldAreaInfo* area); // 005821DC
    bool isRoomShown(s32 room); // 00581BC0
    void setKinStaFound(s32 kinSta); // 001BACF8
    bool isKinStaFound(s32 kinSta); // 0052A01C
    MapRoom* getMapRoom(s32 room); // 00581B24
    s32 getOtherWorldIcons(sead::PtrArrayImpl* outIcons); // 00582224
    s32 getIcons(sead::PtrArrayImpl* outIcons, s32 floor); // 0058208C
    bool getEntrance(StageEntrance* outEntrance, s32 placementId); // 00581F54
    MapRoom* findCurrentRoom(); // 004ACC38
    f32 getGroundHeight(sead::Vector3f* start, sead::Vector3f* end, s32 layerMask); // 00275FEC
    f32 getGroundHeightAt(sead::Vector3f* position, s32 layerMask); // 002760A4
    s32 getFloorNum(); // 00581FB4
    s32 getShownClips(sead::PtrArrayImpl* outClips, s32 floor); // 00582178
    MapPlacement* getPlacement(); // 00581E5C
    void updateModelAlpha(s32 room, ActorModel* model); // 00582014
    RailPoint* getRailPoint(s32 rail, s32 point); // 0053B530
    MapRoom* getRoom(s32 room); // 005821B4
    s32 getKinStaRestNum(s32 area); // 00582130
    void updateRecentStages(s32 stage, bool isForgotten); // 004AD1F4
    void loadCourseFlags(); // 004AD758
    void saveCourseFlags(); // 004AD77C

    s32 unk0; // 0
    u8 unk4[0xc];
    StageEntrance mEntrance; // 10
    MapRooms* mRooms; // 38
    s32 unk3C; // 3C
    CourseInfo* mCourseInfo; // 40
    CourseInfo mCourseInfos[64]; // 44
    sead::Vector3f mStageOffset; // 5B44
    s32 mStage; // 5B50
    StageInfo mStageInfo; // 5B54
    u8 unk5B74[0x1b10];
    s32* mRecentStages; // 7684
    s32 mRecentStageNumMax; // 7688
    s32 mFirstRecentStage; // 768C
    s32 mRecentStageNum; // 7690
    u8 unk7694[0x8];
    s32 mRemovedFlagsNum; // 769C
    StageRemovedFlags* mRemovedFlags; // 76A0
    u32 mMapFlags[2]; // 76A4
    s32 mMassFlagsNum; // 76AC
    s32 mMassFlagsNumMax; // 76B0
    MassRemovedFlags** mMassFlags; // 76B4
    u8 unk76B8[0x4c];
    FieldAreaInfo* mFieldArea; // 7704
    FieldAreaInfo* mPreviousFieldArea; // 7708
    sead::Vector3f mReturnPosition; // 770C
    s32 mReturnAngle; // 7718
    s32 mReturnRoom; // 771C
    s32 mReturnStage; // 7720
    Course mReturnCourse; // 7724
    u8 unk7725[0x3];
    ModelResource* mSharedResource; // 7728
    u8 unk772C[0x4];
    s32 mAnimNum; // 7730
    s32 mAnimNumMax; // 7734
    MapAnim* mAnims; // 7738
    MapAnim mAnimBuffer[32]; // 773C
    bool mIsCameraLimited; // 7ABC
    bool mHasReturnPosition; // 7ABD
    bool mHasVr; // 7ABE
    u8 unk7ABF[0x1];
};

// 0xc bytes, as far as is known
struct S_0046982C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x38 bytes, as far as is known
struct S_004655A8_1C_C
{
    u8 unk0[0x35];
    u8 unk35; // 35
    u8 unk36[0x2];
};

// A picture of 256x256 dots at 4 bits, put together from the masks of the parts of a floor.
// 0x110 bytes, as far as is known
class DungeonMapMask
{
public:
    DungeonMapMask(); // 00465FE0

    void* mImage; // 0
    s32 mClipNum; // 4
    s32 mClipNumMax; // 8
    void** mClipImages; // C
    void* mClipImageBuffer[64]; // 10
};

// 0x38 bytes, as far as is known
struct S_00466BF8_1C_C
{
    u8 unk0[0x35];
    u8 unk35; // 35
    u8 unk36[0x2];
};

// 0x18 bytes, as far as is known
struct S_002BEE80_14
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x10 bytes, as far as is known
struct S_004655A8_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_004655A8_1C_C* unkC; // C
};

// 0x10 bytes, as far as is known
struct S_00466BF8_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_00466BF8_1C_C* unkC; // C
};

// 0x1c bytes, as far as is known
struct S_004673C8_114
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x90 bytes, as far as is known
struct S_00467448_120
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x68];
    LayoutAnim unk84; // 84
};

// 0x90 bytes, as far as is known
struct S_00467448_11C
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x68];
    LayoutAnim unk84; // 84
};

// 0x1c bytes, as far as is known
struct S_004675E0_114
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x18 bytes, as far as is known
struct S_00581E5C_5B70
{
    u8 unk0[0x4];
    S_00581E5C_5B70* unk4; // 4
    S_00581E5C_5B70* unk8; // 8
    u8 unkC[0x4];
    sead::SafeString unk10; // 10
};

extern u8 data_006A85F4[];
