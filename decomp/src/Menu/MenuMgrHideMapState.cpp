#include "Menu/LinkChecker.hpp"
#include "Menu/MenuMgr.hpp"

void MenuMgr::hideLinkCheckerMapState()
{
    LinkChecker* linkChecker = mLinkChecker;
    if (!linkChecker) return;
    linkChecker->hideMapState();
}
