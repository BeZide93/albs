#pragma once

#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class AreaChangeScene;
class AreaWallList;
class ColliderAttr;
class ModelData;
class ObjPendantDelegate;
class PlayerCameraInfo;
class PlayerMgr;
class PlayerMover;
class PlayerObject;
class PlayerStateMgr;
class PlayerTalker;
class PlayerWallInfo;
class PullSwitchBase;
class RoomExit;
struct S_005401E8_10;
class StageLocation;
namespace sead { class Heap; }

// 0x30 bytes, as far as is known
class PlayerMgr
{
public:
    s32 getItemLevel(s32 item); // 0055696C
    s32 getButtonItem(s32 button); // 00556AA8
    bool setButtonItem(s32 button, s32 item); // 003616D4
    bool isPlayerFacing(sead::Vector3f* position); // 0052EB98
    bool keepsHeldButtons(); // 0053FF30
    bool isWalkingOnRail(); // 0028F1C0
    void walkOnRail(u8 rail, u8 isReversed, f32 speed); // 00290240
    void startTelepathy(bool holdsSword); // 00292738
    void endTelepathy(bool holdsSword); // 00292460
    s32 addRupees(s32 num); // 00255AB4
    s32 getRupeeNum(); // 005568D4
    void setItemLevel(s32 item, s32 level); // 00255484
    s32 getBottleContent(s32 bottle); // 00537C00
    bool isPlayerState(s32 state); // 00556E7C
    bool isPlayerScaled(); // 00556E64
    void getCameraInfo(PlayerCameraInfo* outInfo); // 0052E94C
    sead::Vector3f* getWallPosition(); // 0052E440
    void lockStick(); // 0031E300
    s32 getStateAngle(); // 0053F400
    s32 getGroundActorId(); // 00556A90
    void getMove(sead::Vector3f* outMove); // 005569A4
    void useSmallKey(); // 00361554
    s32 getSmallKeyNum(); // 005569F8
    s32 getPlayerId(); // 005568E8
    sead::Vector3f* getSafePosition(); // 005568BC
    void addCarryMove(sead::Vector3f* move, s32* turn); // 003413DC
    void getHandsPosition(sead::Vector3f* out); // 0052E32C
    bool startSwordRecoil(sead::Vector3f* position, bool spins, f32 speed); // 002917A4
    bool startGetDemo(GetItem item, ObjPendantDelegate* onEnd); // 0036174C
    bool startPullSword(bool holdsSword); // 002923F0
    void startWait(); // 00292508
    bool startCatchInsect(BottleContent content, s32 insectId); // 002925A0
    void setDemoPosition(sead::Vector3f* position, s32 angle); // 002926D4
    bool startWarpSagesOut(StageLocation* location); // 002903E0
    void requestRoomChangeEvent(); // 00292528
    void startWinded(sead::Vector3f* velocity, bool isFallKept); // 00291A68
    bool addLife(s32 num, s32 a2); // 001DD484
    void setPlayer(PlayerObject* player, PlayerStateMgr* stateMgr); // 003613F0
    static PlayerMgr* createInstance(sead::Heap* heap); // 003614CC
    bool isCutting(); // 0053F480
    bool isInvincible(); // 0053F7A8
    bool isUsingHintGlasses(); // 0053F9B8
    void setLightSets(s32 modelSet, s32 frescoSet, u8 frescoBowSet); // 001DD0C0
    void disableSafePoint(); // 003615D8
    void emptyBottleWith(BottleContent content); // 002552A0
    bool hasEmptyBottle(); // 00537B80
    bool hasBottle(); // 00537C50
    s32 takeCountedRupees(); // 00255980
    void useKinSta(u32 num); // 002559D4
    void addFairy(); // 00255868
    void addHeart(); // 00255880
    void addAppleRed(); // 00255A00
    void addAppleGreen(); // 00255BB8
    void addBee(); // 003614BC
    void startCountingRupees(); // 00255B88
    bool addLiverBlue(); // 00255BD0
    void useLiverBlue(s32 num); // 00255C14
    bool addLiverPurple(); // 00255C40
    bool addLiverYellow(); // 00255C84
    void useLiverPurple(s32 num); // 00255CC8
    void useLiverYellow(s32 num); // 00255CF4
    void addFairyRupees(s32 num); // 00255D20
    void useBossKey(); // 00361458
    void addGameOver(); // 00361494
    u8 getBossKeyNum(); // 00556984
    u8 getKinStaTotal(); // 00556A2C
    u8 getKinStaNum(); // 00556A9C
    u8 getLiverBlueNum(); // 00556A38
    u8 getLiverPurpleNum(); // 00556AE0
    u8 getLiverYellowNum(); // 00556AEC
    s32 getFairyRupeeNum(); // 00556C94
    void startResultState(s32 result); // 00291F58
    s32 getLife(); // 005568B0
    bool hasFairyLeft(); // 0053F090
    s32 getHeartPieceNum(); // 00556B70
    s32 getSwordLevel(); // 00537B38
    void onBattleEnd(); // 001DBD54
    void setFightStance(bool isOn); // 001DDCC4
    s32 getLifeMax(); // 005568A4
    bool canLeave(); // 0053FD24
    bool walkToExit(RoomExit* exit, sead::Vector3f* direction, f32 distance); // 002923B0
    void finishRoomChangeEvent(); // 002FD10C
    void startAreaChange(AreaChangeScene* area); // 00361708
    bool showsFissure(); // 0053FEE8
    bool isGuarded(sead::Vector3f* attackDirection, sead::Vector3f* hitPosition, s32 flags, ColliderAttr* attr); // 005569D4
    bool isBlinking(); // 00556990
    bool isFallingIntoHole(); // 00556B3C
    bool requestWallOut(bool isForced); // 0028FE00
    bool isDashing(); // 00556914
    void onHookShotEnd(sead::Vector3f* tip, s32 material, s32 code); // 0028F268
    void moveByHookShot(sead::Vector3f* move); // 0028FBF0
    bool isUsingHookShot(); // 0053F930
    void startHookShotPull(PullSwitchBase* pullSwitch); // 0029205C
    void setLowLifeSoundOff(bool isOff); // 00361574
    void startRSWait(); // 002916C8
    void setRefillsLifeOnEnter(bool refills); // 0036164C
    void requestLookAt(sead::Vector3f* position, s32 kind, f32 rate); // 001DDDE8
    bool isChangingRoom(); // 00556D48
    bool isChangingRoomNext(); // 00556DC0
    bool isChangingRoomFloor(); // 00556D04
    bool isChangingRoomNextStage(); // 00556D7C
    bool isOnGround(); // 005568F4
    s32 getHeldActorId(); // 0053F294
    void startDieRental(); // 002903C0
    bool startRentalGetDemo(GetItem item, ObjPendantDelegate* onEnd); // 00361790
    bool clearItemSlots(); // 0036167C
    void setRentItemBack(bool isBack); // 00361604
    bool isRentItemBack(); // 00556B2C
    PlayerTalker* getPlayerTalker(); // 00361640
    bool isPushing(); // 0053F260
    void setHeldItemRaised(bool isRaised); // 00290294
    sead::Vector3f* getPrevCarryMove(); // 00556A80
    bool startBigHammerJump(s32 angle); // 00290774
    bool startHammerJump(s32 angle); // 0036166C
    bool isLettingGoOfHookShot(); // 0053FA18
    bool isHookShotPullDone(); // 00540198
    bool startWarpHoleOut(StageLocation* location, s32 warpHoleId); // 00291948
    PlayerActionKind getActionKind(); // 00556A74
    f32 getMagicRate(); // 00546258
    bool startWarpFloorOut(StageLocation* location, s32 warpFloorId); // 00291C28
    bool startHammerRecoil(f32 speed); // 00291A04
    bool startHammerRecoil(sead::Vector3f* position, f32 speed); // 00291A38
    bool startNetRecoil(sead::Vector3f* position, f32 power); // 00291FE0
    s32 getPlayerState(); // 005568C8
    bool isBracingSword(); // 00556B54
    bool isEnteringWall(); // 005569BC
    bool startSwimFlowing(sead::Vector3f* velocity); // 002915B8
    bool isGetDemoRunning(); // 00556B94
    bool isGameOverRunning(); // 00556AF8
    bool isCameraEventRunning(); // 00556C48
    bool canRingBell(); // 00556898
    bool startBell(s32 a1, s32 a2, s32 a3); // 00290468
    bool isSwimming(); // 0053FB24
    void startBroomRide(s32 mapleId); // 0028F218
    void startBroomTransferIn(s32 mapleId); // 0028FBC8
    void startBroomLand(); // 00361434
    bool startSwordRecoil(bool spins, f32 speed); // 002917D4
    void stopPullAnim(); // 001DBDD4
    void setPositionWithoutUpdate(sead::Vector3f* position, s32 angle); // 001DBE44
    bool fillBottle(s32 kind); // 001DDCD4
    bool eatApple(s32 life, bool isRed); // 001DE128
    void setPosition(sead::Vector3f* position, s32 angle); // 001DE370
    bool hasDashedInto(s32* actorId); // 0053F1CC
    f32 getSwordReach(); // 00556CA8
    void setSwordReach(f32 reach); // 003616C4
    void clearHeldItem(); // 002904E4
    void startSwordReplace(bool holdsSword); // 002924D0
    bool startWalkToTarget(sead::Vector3f* target, s32 angle); // 00292010
    bool hasReachedTarget(); // 0053FA48
    void setWallInSide(u8 side); // 0028F7B8
    bool forceOutOfWall(s32 damage); // 00292084
    void setWaitingItem(u8 item); // 00361598
    void startRingBell(); // 00291598
    sead::Matrix34f* getLeftHandMatrix(); // 0053ED30
    void slowDown(); // 00341220
    void startSwordCompete(); // 00291910
    bool isSwordReachUnlimited(); // 00556E00
    bool isPreparingWallOut(); // 00556A04
    bool startBoyoyon(s32 angle, f32 speed); // 00291518
    void lieDown(); // 0028F7E4
    void setPlayerVisible(bool isVisible); // 003613E4
    bool isPullStarting(); // 0053F224
    void setPlayerShown(bool isShown); // 0036158C
    void damageWithIce(s32 damage); // 00290320
    void swimAtHeight(f32 height); // 0029081C
    void refillMagic(); // 003615E8
    bool pullRaft(); // 0028F240
    bool isOnRaft(); // 0028F2A8
    bool hasFallenIntoLava(); // 00556BC8
    sead::Vector3f* getPrevPosition(); // 00556E94
    bool grabByLikeLike(sead::Matrix34f* matrix, bool struggles, s32 damage); // 0028F81C
    void turnBack(); // 0028F924
    bool belchByLikeLike(); // 0028FCC8
    bool isSwimming_00556AC4(); // 00556AC4
    bool startResurge(); // 0028FD00
    s32 getModelTiltAngle(); // 00556BD4
    void startLikeLikeChew(); // 002901D0
    void startKinStaAbsorb(); // 00290208
    void requestStageChange(); // 00290614
    void damageWithFire(bool isFromBehind, s32 angle, s32 damage, f32 speed); // 002906A4
    void setGrabMatrix(sead::Matrix34f* matrix); // 00291708
    void damageWithDizziness(s32 damage); // 0029180C
    void loseShield(); // 002918D8
    void keepItemOut(); // 00291CC4
    void setNextRoom(RoomExit* exit, sead::Vector3f* position); // 00291CF0
    void damageWithElectricity(s32 damage); // 00291E20
    bool startDamageGrab(); // 00291EB8
    void onPickupItemTouch(); // 00291F20
    void damageWithPotion(s32 damage); // 002920E0
    void startWaitAnim(); // 0029237C
    void startSkyward(); // 00292428
    void startWaitTriForce(); // 00292498
    bool isTurningBack(); // 0053FAD4
    bool isHardMode(); // 0052E410
    bool isSwordRolling(); // 00556B7C
    void clearPlayerActiveInEvents(); // 003615F0
    void setPlayerActiveInEvents(); // 00361658
    void setWallInDisabled(bool isDisabled); // 00361634
    void startItemGetB(); // 00292568
    void disableWallIn(); // 00361774
    void setAreaWalls(AreaWallList* walls); // 0036161C
    ModelData* getPlayerObjectModel(s32 index); // 00361478
    void stopPlayer(); // 0036143C
    void setItemsDisabled(bool isDisabled); // 00361580
    void setEscapeDisabled(bool isDisabled); // 00361610
    void setMoveBlocked(bool isBlocked); // 00361784
    bool hasItemOnButton(ItemId item); // 00556A44
    bool isWarpingByMenu(); // 00556E20
    void getCenterPosition(sead::Vector3f* out); // 0055693C
    bool isDiving(); // 00556A5C
    bool isPlayerPushingToward(sead::Vector3f* position); // 0052ED28
    bool canBeEaten(); // 005401E0
    u8* getGroundMaterial(); // 005569EC
    bool isOnGroundCode4(); // 00556EA0

    s32 unk0; // 0
    u8 unk4[0xc];
    PlayerObject* mPlayer; // 10
    PlayerStateMgr* mStateMgr; // 14
    PlayerMover* mMover; // 18
    sead::Vector3f* mPlayerPosition; // 1C
    sead::Vector3f* mPlayerVelocity; // 20
    s32* mPlayerAngle; // 24
    PlayerWallInfo* mWallInfo; // 28
    s32* mCarriedId; // 2C
};

// 0x5b4 bytes, as far as is known
struct S_005401E8_10
{
    u8 unk0[0x5b0];
    s32 unk5B0; // 5B0
};
