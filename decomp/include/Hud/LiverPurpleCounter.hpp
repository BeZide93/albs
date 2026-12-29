#pragma once

#include "Hud/LiverNumberCounter.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// 0x64 bytes, as far as is known
class LiverPurpleCounter : public LiverNumberCounter
{
public:
    LiverPurpleCounter() {}
    virtual sead::SafeString* getPaneName(); // 00570340 v08
    virtual s32 getNumber(); // 00570314 v0C
    virtual sead::SafeString* getOwnPaneName(); // 00570334 v1C

};

extern sead::SafeString sLiverPurpleNumberPaneName;
extern sead::SafeString sLiverPurplePaneName;
