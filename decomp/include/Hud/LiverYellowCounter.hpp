#pragma once

#include "Hud/LiverNumberCounter.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// 0x64 bytes, as far as is known
class LiverYellowCounter : public LiverNumberCounter
{
public:
    LiverYellowCounter() {}
    virtual sead::SafeString* getPaneName(); // 00570378 v08
    virtual s32 getNumber(); // 0057034C v0C
    virtual sead::SafeString* getOwnPaneName(); // 0057036C v1C

};

extern sead::SafeString sLiverYellowNumberPaneName;
extern sead::SafeString sLiverYellowPaneName;
