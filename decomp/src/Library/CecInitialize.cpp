#include "Library/CecInitialize.hpp"

#include "Library/Applet.hpp"
#include "Net/BoxName.hpp"
#include "Net/CrossMessageParam.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

s32 nn::cec::initialize()
{
    s32 result;
    s32 ndmResult = 0;
    if (!sIsCecInitialized) {
        result = nn::cec::connect();
        if ((s32)((u32)result >> 0x1F) != 0) return result;
        nn::cec::waitForConnection();
        result = nn::ndm::initialize();
        ndmResult = result;
        if ((result & (s32)0x80000000) < 0) return result;
        sIsCecNdmInitialized = true;
        nn::cfg::initialize();
        bool isDebugMode = nn::cfg::isDebugMode();
        sIsCecDebugMode = isDebugMode;
        nn::cfg::finalize(isDebugMode);
        sIsCecInitialized = true;
    }
    result = ndmResult;
    return result;
}
