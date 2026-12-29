#include "Math/Vector.hpp"
#include "Menu/LinkChecker.hpp"
#include "Menu/MenuMgr.hpp"

void MenuMgr::setLinkCheckerPlace(sead::Vector3f* position)
{
    LinkChecker* linkChecker = mLinkChecker;
    if (!linkChecker) return;
    linkChecker->setPlace(position);
}
