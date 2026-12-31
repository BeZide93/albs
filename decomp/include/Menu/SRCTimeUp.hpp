#pragma once

#include "Menu/TimeUp.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0xa8 bytes
class SRCTimeUp : public TimeUp
{
public:
    SEAD_RTTI_OVERRIDE(SRCTimeUp, TimeUp);
    SRCTimeUp(); // 0047F02C
    virtual void updateWait(); // 0047EFA4 v28
    virtual s32 getFramesLeft(); // 0057A7C8 v4C
    virtual s32 getAnimMode(s32 index); // 0057A7C0 v50
    void show(s16 index); // 0047EFA8

};
