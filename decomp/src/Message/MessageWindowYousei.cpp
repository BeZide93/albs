#include "Message/MessageWindowYousei.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Library/LayoutPane.hpp"
#include "Message/TalkWindowTypes.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

MessageWindowYousei::MessageWindowYousei()
    : TalkWindow(7)
{
    MessageInfo message;
    message.mSize = 0;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    if (!sMessageMgr->getMessage(&message, "ExtraName", "FairyBig")) {
        nw::lyt::Pane* namePane = mNamePane;
        if (namePane) {
            u8 flags = namePane->mFlags;
            if ((flags & 1) != 0) namePane->mFlags = flags & 0xFE;
            mText.setPlaysSound(false);
        }
    } else {
        TalkWindow::setName((s32)&message);
    }
}
