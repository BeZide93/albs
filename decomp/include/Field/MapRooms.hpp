#pragma once

#include "Field/MapEntrance.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRoomsContactDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class MassBlock;
class RailPoint;

// All rooms of the loaded map, 64 at most, and the one the player is in.
// 0x15b74 bytes
class MapRooms : public sead::IDisposer
{
public:
    MapRooms(); // 00277240
    ~MapRooms(); // 0027735C
    virtual bool onGroundContact(ContactInfo* contact); // 002771B4 v08
    s32 getRoomAt(sead::Vector3f* position); // 0053B588
    bool isShownWith(s32 room, s32 otherRoom); // 00276664
    bool showOldRooms(s32 room); // 00276D80
    bool findRoom(s32* room, sead::Vector3f* position); // 0053B3E8
    void enterRoom(s16 room, bool fadesIn); // 002769DC
    void loadStage(s32* room); // 002761A0
    void update(); // 002771F4
    ActorParam* addHolocaustLink(s32 checkerId, u16 placementId); // 00276890
    bool getEntrance(StageEntrance* outEntrance, s32 placementId); // 0053B6B0
    f32 getGroundHeight(sead::Vector3f* start, sead::Vector3f* end, s32 layerMask); // 00275FF4
    f32 getGroundHeightAt(sead::Vector3f* position, s32 layerMask); // 002760AC
    void linkRooms(); // 002766D0
    void addRoom(ActorParam* param); // 002767E8
    void setEntrance(s32 index, StageEntrance* entrance); // 00276950
    void addMassBlock(MassBlock* block); // 00276EAC
    void hideOldRooms(bool fadesOut); // 00276ED4
    RailPoint* getRailPoint(s32 rail, s32 point); // 0053B538

    sead::PtrArrayImpl mActorParams; // 10
    void* mActorParamBuffer[384]; // 1C
    s32 mExtraParamNum; // 61C
    s32 mExtraParamMax; // 620
    ActorParam** mExtraParams; // 624
    ActorParam* mFreeExtraParams; // 628
    ActorParam* mExtraParamBuffer; // 62C
    sead::PtrArray<MassBlock> mMassBlocks; // 630
    void* mMassBlockBuffer[512]; // 63C
    StageEntrance mEntrances[64]; // E3C
    MapRoom mRooms[64]; // 183C
    s32 mRoomNum; // 15B3C
    s16 mCurrentRoom; // 15B40
    s16 mPrevRoom; // 15B42
    s32 mLastSerial; // 15B44
    s32 mLastPlacementId; // 15B48
    sead::PtrArrayImpl mRails; // 15B4C
    MapRoomsContactDelegate mGroundDelegate; // 15B58
    sead::Vector3f mHighestGround; // 15B68
};
