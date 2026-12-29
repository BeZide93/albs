#include "Net/CrossMgr.hpp"
#include "Net/ShadowLinkMgr.hpp"

bool ShadowLinkMgr::isRegistered()
{
    return mCrossMgr->isRegistered();
}
