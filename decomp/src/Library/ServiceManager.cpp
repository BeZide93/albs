#include "Library/ServiceManager.hpp"

#include "Library/Applet.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

void nn::ndm::overrideDefaultDaemons(s32 mask)
{
    nn::ndm::cmdOverrideDefaultDaemons(mask);
}

s32 nn::ndm::cmdOverrideDefaultDaemons(s32 mask)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x140040;
    field<s32>(tls(), 0x84) = mask;
    s32 result = ::svc<0x32, 0x1>(v2, sNdmSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::srv::initialize()
{
    sSrvLock.enter();
    s32 sSrvUserCount2 = sSrvUserCount;
    if (sSrvUserCount2 <= 0) {
        s32 result = nn::srv::connect((s32)"srv:");
        sSrvLock.leave();
        return result;
    }
    sSrvUserCount = sSrvUserCount2 + 1;
    sSrvLock.leave();
    return 0x82067F9;
}

s32 nn::srv::getServiceHandle(s32* session, const char* name, s32 nameLength, s32 flags)
{
    s32 result;
    if (sSrvUserCount <= 0) {
        result = (s32)(s32)0xD8A067F8;
    } else {
        if (nameLength <= 8) return nn::srv::cmdGetServiceHandle(session, name, nameLength, flags);
        result = (s32)(s32)0xD9006405;
    }
    return result;
}

s32 nn::srv::cmdRegisterClient()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x10002;
    field<s32>(tls(), 0x84) = 32;
    s32 result = ::svc<0x32, 0x1>(v2, sSrvSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::srv::cmdReceiveNotification(s32* message)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xB0000;
    s32 result = ::svc<0x32, 0x1>(v2, sSrvSession);
    if ((result & (s32)0x80000000) >= 0) {
        *message = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}
