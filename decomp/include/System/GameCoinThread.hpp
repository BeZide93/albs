#pragma once

#include "System/BackgroundThread.hpp"
#include "Types.hpp"

namespace sead { class Heap; }

// Reads and spends the Play Coins of the console, which takes too long for the main thread.
// 0xb8 bytes
class GameCoinThread : public BackgroundThread
{
public:
    GameCoinThread(sead::Heap* heap); // 0034B2BC
    ~GameCoinThread(); // 0034B33C
    virtual bool start(); // 0034B278 v14
    virtual void wakeUp(); // 0034B28C v44
    virtual void execute(); // 0034B1DC v48
    void requestRead(); // 0034B258
    void requestUse(u16 num); // 0034B268

    bool mIsCoinNumRead; // B0
    bool mIsUseRequested; // B1
    u16 mCoinNum; // B2
    u16 mUseNum; // B4
    u8 unkB6[0x2];
};
