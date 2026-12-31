#include "Net/ShadowLinkMgrDisposer.hpp"

#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

ShadowLinkMgrDisposer::~ShadowLinkMgrDisposer()
{
    if (this == sShadowLinkMgrDisposer) {
        sShadowLinkMgrDisposer = NULL;
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        sShadowLinkMgr2->finalize();
        sShadowLinkMgr = NULL;
    }
}
