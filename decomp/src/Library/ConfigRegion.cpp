#include "Library/ConfigRegion.hpp"

#include "Library/ConfigCmdGetRegion.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The console's region: 0 Japan, 1 America, 2 Europe and so on.
s32 nn::cfg::getRegion()
{
    s32 region[1];
    field<u8>(region, 0x0) = 0;
    nn::cfg::cmdGetRegion((u8*)region);
    return field<u8>(region, 0x0);
}

void nn::dbg::breakAsPanic()
{
    nn::dbg::breakProcess(0);
}
