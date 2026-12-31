#include "Message/MessageWindowShadowLink.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Library/LayoutPane.hpp"
#include "Message/TalkWindowTypes.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

MessageWindowShadowLink::MessageWindowShadowLink()
    : TalkWindow(5)
{
    MessageInfo message;
    message.mSize = 0;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    if (!sMessageMgr->getMessage(&message, "ExtraName", "ShadowLink")) {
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
