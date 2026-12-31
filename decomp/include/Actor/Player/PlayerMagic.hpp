#pragma once

#include "Math/Spring.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class PlayerWallInfo;

// The energy gauge that items and merging use up.
// 0x3c bytes
class PlayerMagic : public sead::IDisposer
{
public:
    PlayerMagic(); // 002D40FC
    ~PlayerMagic(); // 002D4184
    void useSandRod(); // 002D3C14
    void useTornadeRod(); // 002D3B94
    f32 getRate(); // 00546264
    bool update(PlayerWallInfo* wallInfo, bool canRunOut, bool isInEvent); // 002D3CD4
    void setExtended(bool isExtended); // 002D3B28
    void refill(); // 002D4088
    void useHammer(); // 002D3B54
    void reset(); // 002D3C74
    void useBoomerang(); // 002D3C54
    bool canUseBomb(); // 005462AC
    bool canUseHammer(); // 005462CC
    bool canMerge(); // 005462EC
    bool canUseBow(); // 0054630C
    bool canUseTornadeRod(); // 0054632C
    bool canUseFireRod(); // 0054634C
    bool canUseIceRod(); // 0054638C
    bool canUseSandRod(); // 005463AC
    bool canUseHookShot(); // 005463CC
    bool canUseBoomerang(); // 005463EC
    bool canUseBowLight(); // 0054640C
    void fillUp(); // 002D4054
    void useBow(); // 002D3B74
    void useBomb(); // 002D3B08
    void useFireRod(); // 002D3BB4
    void useKandelaar(); // 002D3BD4
    void useIceRod(); // 002D3BF4
    void useHookShot(); // 002D3C34
    bool canUseKandelaar(); // 0054636C

    f32 mAmount; // 10
    f32 mUseRate; // 14
    s32 mWarningTimer; // 18
    s32 mRecoverDelay; // 1C
    s32 mRefillTimer; // 20
    f32 mRefillSpeed; // 24
    f32 mRefillAmount; // 28
    f32 mRefilledAmount; // 2C
    Spring unk30; // 30
    bool mIsExtended; // 38
    bool mIsInUse; // 39
    u8 unk3A[0x2];
};
