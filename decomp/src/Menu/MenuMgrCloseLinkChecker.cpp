#include "Menu/LinkChecker.hpp"
#include "Menu/MenuMgr.hpp"

void MenuMgr::requestCloseLinkChecker()
{
    LinkChecker* linkChecker = mLinkChecker;
    if (!linkChecker) return;
    linkChecker->requestClose();
}
