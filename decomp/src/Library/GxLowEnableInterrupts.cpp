#include "Library/GxLowEnableInterrupts.hpp"

#include "Library/OsConfigDsp.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "Types.hpp"

void nn::gxlow::CTR::enableInterrupts()
{
    sGspLock.leave();
}

u8 nn::gxlow::getAcquireRightFlag()
{
    return (s8)sAcquireRightFlag;
}
