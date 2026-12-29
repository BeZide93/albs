#include "Layout/FileFormatLayoutMgrConfirm.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/FileFormatLayoutMgr.hpp"
#include "Message/MessageWindowSystem.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void FileFormatLayoutMgr::showConfirm()
{
    MessageInfo message;
    message.mSize = 0;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    if (sMessageMgr->getMessage(&message, "Common", sFileFormatConfirmLabel)) mWindow->setNextMessage(&message);
}

void FileFormatLayoutMgr::showFormatted()
{
    MessageInfo message;
    message.mSize = 0;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    if (sMessageMgr->getMessage(&message, "Common", sFileFormatFormattedLabel)) mWindow->setNextMessage(&message);
}
