#pragma once

#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Types.hpp"

class PlayerObject;
class PlayerSaveData;

// What the player has. An item's level is 0 without it, 1 while it is rented and 2 or more once it is the player's own.
// 0x18c bytes, as far as is known
class PlayerItems
{
public:
    void leaveCourse(); // 00255070
    void useFairyBottle(); // 00255120
    s32 setBottleContent(ItemId item, BottleContent content); // 002551F0
    s32 addBottle(); // 0025520C
    bool emptyBottleWith(BottleContent content); // 002552B0
    void addBossKey(); // 0025535C
    bool loseShield(); // 00255370
    void save(PlayerSaveData* out); // 0025538C
    void setLevel(ItemId item, s32 level); // 00255494
    void load(PlayerSaveData* data); // 002554A0
    s32 addBee(); // 00255708
    s32 fillBottle(BottleContent content); // 00255710
    void enterCourse(bool isCrossBattle); // 002557A0
    void addSmallKey(); // 0025583C
    s32 addPotionRed(); // 00255850
    s32 addPotionBlue(); // 00255858
    s32 addMilk(); // 00255860
    s32 addFairy(); // 00255878
    void addHeart(); // 00255890
    s32 addPotionPurple(); // 00255898
    s32 addPotionYellow(); // 002558A0
    bool emptyBottle(ItemId item); // 002558A8
    s32 addMessageBottle(); // 002558DC
    s32 takeCountedRupees(); // 00255990
    bool addKinSta(); // 002559B4
    bool useKinSta(u32 num); // 002559E4
    void addAppleRed(); // 00255A10
    s32 changeMessageToMilk(); // 00255A18
    s32 addGoldenBee(); // 00255AAC
    bool addRupees(s32 num); // 00255AC4
    void startCountingRupees(); // 00255B98
    void addAppleGreen(); // 00255BC8
    bool addLiverBlue(); // 00255BE0
    bool useLiverBlue(s32 num); // 00255C24
    bool addLiverPurple(); // 00255C50
    bool addLiverYellow(); // 00255C94
    bool useLiverPurple(s32 num); // 00255CD8
    bool useLiverYellow(s32 num); // 00255D04
    bool addFairyRupees(s32 num); // 00255D30
    void initialize(PlayerObject* player); // 00255D48
    s32 getFairyNum(); // 00537AD4
    s32 getLevel(ItemId item); // 00537B18
    bool hasEmptyBottle(); // 00537B90
    BottleContent getBottleContent(ItemId item); // 00537C14
    bool hasBottle(); // 00537C60
    s32 getSwordKind(); // 00537B48

    PlayerObject* mPlayer; // 0
    BottleContent mSavedBottleContents[5]; // 4
    s32 mSavedStopFruitLevel; // 18
    s8 mStopFruitButton; // 1C
    u8 unk1D[0x3];
    bool mIsCrossBattle; // 20
    u8 unk21; // 21
    u8 unk22[0x2];
    u8 mSmallKeyNum; // 24
    u8 mBossKeyNum; // 25
    u8 unk26[0x2];
    s32 mLevels[45]; // 28
    BottleContent mBottleContents[5]; // DC
    u16 mRupeeNum; // F0
    u8 unkF2[0x2];
    s32 mCountedRupees; // F4
    bool mIsCountingRupees; // F8
    u8 mLiverBlueNum; // F9
    u8 mLiverPurpleNum; // FA
    u8 mLiverYellowNum; // FB
    u8 mKinStaTotal; // FC
    u8 mKinStaNum; // FD
    u8 unkFE[0x4];
    u16 mFairyRupeeNum; // 102
    s32 mGameOverNum; // 104
    s32 mRupeeTotal; // 108
    u8 mCourseSmallKeyNums[64]; // 10C
    u8 mCourseBossKeyNums[64]; // 14C
};
