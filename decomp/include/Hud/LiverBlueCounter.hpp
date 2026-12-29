#pragma once

#include "Hud/LiverNumberCounter.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class LiverBlueCounter;
struct S_C_006F0D94_0;

// 0x18 bytes, as far as is known
struct S_C_006F0D94_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x64 bytes, as far as is known
class LiverBlueCounter : public LiverNumberCounter
{
public:
    LiverBlueCounter() {}
    virtual sead::SafeString* getPaneName(); // 00570308 v08
    virtual s32 getNumber(); // 005702DC v0C
    virtual sead::SafeString* getOwnPaneName(); // 005702FC v1C

};

extern sead::SafeString sLiverBlueNumberPaneName;
extern sead::SafeString sLiverBluePaneName;
