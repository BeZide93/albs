#include "Layout/FileSelectLayoutMgr.hpp"
#include "Menu/SelectFrame.hpp"
#include "Types.hpp"

void FileSelectLayoutMgr::closeCursor()
{
    SelectFrame* cursor = mCursor;
    s8 state = cursor->mState;
    if (state != 1 && (state != 3 || (u8)cursor->mNextState != 3)) return;
    cursor->requestOut();
}
