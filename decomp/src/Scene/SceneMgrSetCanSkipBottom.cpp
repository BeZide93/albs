#include "Scene/SceneMgr.hpp"
#include "System/AppFramework.hpp"

void SceneMgr::setCanSkipBottom(bool canSkip)
{
    mFramework->mCanSkipBottom = canSkip;
}
