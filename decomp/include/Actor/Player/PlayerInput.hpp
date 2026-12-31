#pragma once

#include "Actor/Item/ItemId.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class PlayerObject;
class PlayerWallInfo;
namespace sead { class ControllerBase; }

// 0x38 bytes
class PlayerInput : public sead::IDisposer
{
public:
    PlayerInput(PlayerObject* player); // 0031E4DC
    ~PlayerInput(); // 0031E548
    void reset(); // 0031E2D0
    s32 getItemButtonMask(ItemId item); // 0054CE64
    bool isSandRodReleased(); // 0054CC2C
    bool isTornadeRodReleased(); // 0054CEC0
    bool isSandRodPressed(); // 0054CC78
    bool isTornadeRodPressed(); // 0054CCA4
    s32 getStickAngle(s32 defaultAngle); // 0054C998
    void update(PlayerWallInfo* wallInfo); // 0031E324
    void readStick(sead::Vector2f* stick, f32* outPower, s32* outAngle, s32* outStickAngle); // 0054D04C
    bool isHookShotReleased(); // 0054CDD4
    bool isHookShotPressed(); // 0054CE38
    bool isHammerReleased(); // 0054CD88
    bool isHammerHeld(); // 0054CFF4
    s32 checkCut(s32* outAngle, s32 angle, PlayerWallInfo* wallInfo); // 0054CB00
    bool isDashPressed(); // 0054C984
    bool isShieldHeld(); // 0054C9CC
    bool isAnyItemPressed(); // 0054C9F0
    bool isShieldPressed(); // 0054CA0C
    bool isBowPressed(); // 0054CA88
    bool isEscapeFruitPressed(); // 0054CB5C
    bool isHammerPressed(); // 0054CB88
    bool isIceRodPressed(); // 0054CC00
    bool isBottlePressed(s32 index); // 0054CCD0
    bool isBombPressed(); // 0054CD04
    bool isFireRodPressed(); // 0054CD30
    bool isStopFruitPressed(); // 0054CD5C
    bool isBoomerangPressed(); // 0054CE94
    bool isBowLightPressed(); // 0054CF70
    bool isInsectNetPressed(); // 0054CF9C
    bool isKandelaarPressed(); // 0054CFC8
    bool isHintGlassesPressed(); // 0054D020
    bool isItem2Pressed(); // 0054D108
    bool isItem1Pressed(); // 0054D11C
    bool isBowLightReleased(); // 0054CF24
    bool isBowReleased(); // 0054CA3C
    bool isDashHeld(); // 0054C970
    void lockStick(); // 0031E30C
    bool isIceRodReleased(); // 0054CBB4
    bool isFireRodReleased(); // 0054CAB4

    PlayerObject* mPlayer; // 10
    sead::ControllerBase* mPad; // 14
    s32 mStickLockTimer; // 18
    s32 mStickReturnTimer; // 1C
    s32 mStickReturnFrames; // 20
    f32 mStickPower; // 24
    f32 mWallMove; // 28
    s32 mStickAngle; // 2C
    sead::Vector2f mAddedStick; // 30
};
