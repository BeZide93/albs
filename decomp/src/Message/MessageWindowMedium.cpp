#include "Message/MessageWindowMedium.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Message/MessageTag.hpp"
#include "Message/MessageWriter.hpp"
#include "Message/TalkWindowTypes.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

MessageWindowMedium::MessageWindowMedium()
    : TalkWindow(3)
{
    MessageInfo message;
    message.mText = NULL;
    message.mFile = NULL;
    message.mSize = 0;
    message.mIndex = -1;
    if (!sMessageMgr->getMessage(&message, "NPCName", "npc_name_darkganon")) {
        hideName();
    } else {
        setName((s32)&message);
    }
    mText.mWriter->mTagProcessor->mUsesSecondColor = true;
}
