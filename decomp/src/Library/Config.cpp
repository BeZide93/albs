#include "Library/Config.hpp"

#include "Library/OsConfigDsp.hpp"
#include "Library/ServiceManager.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern const char* data_006B477C;

s32 nn::cfg::initializeUser()
{
    s32 result;
    if (sCfgUserCount == 0) {
        const char* serviceName = data_006B477C;
        s32 srvResult = nn::srv::initialize();
        if ((s32)((u32)srvResult >> 0x1F) != 0) nndbgPanic();
        if (sCfgSession != 0) {
            result = (s32)(s32)0xD8A103F9;
        } else {
            result = nn::srv::getServiceHandle(&sCfgSession, serviceName, getStringLength(serviceName), 0);
            if ((result & (s32)0x80000000) < 0) result = (s32)(s32)0xD92103FB;
        }
        if ((result & (s32)0x80000000) >= 0) {
            sIsCfgUserOpen = true;
        } else if (result == (s32)(s32)0xD92103FB) {
            return result;
        }
    }
    sCfgUserCount++;
    result = 0;
    return result;
}

void nn::cfg::finalizeService(s32 kind, const char* a1, s32 a2)
{
    s32 v2;
    if (kind == 0) {
        s32 sCfgUserCount2 = sCfgUserCount;
        if (sCfgUserCount2 > 0) {
            sCfgUserCount2--;
            sCfgUserCount = sCfgUserCount2;
        }
        if (sCfgUserCount2 == 0 && sIsCfgUserOpen) {
            sIsCfgUserOpen = false;
            s32 sCfgSession2 = sCfgSession;
            if (sCfgSession2 != 0) {
                s32 v = ::svc<0x23, 0x1>(v2, sCfgSession2);
                if ((s32)((u32)v >> 0x1F) != 0) nndbgPanic();
                sCfgSession = data_006B4778;
            }
        }
    } else {
        if (kind == 1) {
            nn::cfg::finalizeSystemService(kind, a1, a2);
            return;
        }
        if (kind == 2) nn::cfg::finalizeInitService(kind, a1, a2);
    }
}

// Kind 0 is cfg:u, 1 cfg:s, 2 cfg:i.
s32 nn::cfg::initializeService(u8* kind)
{
    s32 result;
    s32 userResult = 0;
    if ((nn::cfg::initializeUser() & (s32)0x80000000) >= 0) {
        *kind = userResult;
    } else {
        if ((nn::cfg::initializeSystemService() & (s32)0x80000000) < 0) {
            if ((nn::cfg::initializeInitService() & (s32)0x80000000) >= 0) {
                *kind = 2;
                result = 0;
            } else {
                result = (s32)(s32)0xD90103EA;
            }
            return result;
        }
        *kind = 1;
        userResult = 0;
    }
    return userResult;
}
