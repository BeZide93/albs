#include "Layout/FileFormatLayoutMgr.hpp"
#include "Message/MessageWindowSystem.hpp"
#include "Types.hpp"

void FileFormatLayoutMgr::showSaveIcon()
{
    MessageWindowSystem* window = mWindow;
    if (window->isSaveIconShown()) return;
    MessageWindowSystem* window2 = mWindow;
    window2->startSaveIcon(0);
}

void FileFormatLayoutMgr::close()
{
    MessageWindowSystem* window = mWindow;
    if (window->isSaveIconShown()) {
        MessageWindowSystem* window2 = mWindow;
        window2->endSaveIcon();
    }
    MessageWindowSystem* window3 = mWindow;
    s8 state = window3->mState;
    if (state != 1 && (state != 3 || (u8)window3->mNextState != 3)) return;
    window3->requestOut();
}

void FileFormatLayoutMgr::hideSaveIcon()
{
    MessageWindowSystem* window = mWindow;
    if (!window->isSaveIconShown()) return;
    MessageWindowSystem* window2 = mWindow;
    window2->endSaveIcon();
}
