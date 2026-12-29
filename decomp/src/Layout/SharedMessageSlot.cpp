#include "Layout/SharedMessageSlot.hpp"

#include "Layout/SharedWindowSlot.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/MessageWriter.hpp"
#include "Types.hpp"

MessageWindow* SharedMessageSlot::create(s16 index)
{
    ((SharedWindowSlot*)this)->SharedWindowSlot::create(index);
    if (mWindow != NULL) {
        MessageWriter* writer = mWindow->mText.mWriter;
        if (writer != NULL) {
            writer->mString = mString;
            for (s32 i = 0; i < 4; i++) writer->mNumbers[(u16)i] = mNumbers[i];
        }
    }
    return mWindow;
}
