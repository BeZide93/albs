#include "Layout/FileFormatLayoutMgrMessages.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/FileFormatLayoutMgr.hpp"
#include "Message/MessageWindowSystem.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void FileFormatLayoutMgr::showFormatting()
{
    MessageInfo message;
    message.mSize = 0;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    if (sMessageMgr->getMessage(&message, "Common", sFileFormatFormattingLabel)) mWindow->setNextMessage(&message);
}

void FileFormatLayoutMgr::showPreparing()
{
    MessageInfo message;
    message.mSize = 0;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    if (sMessageMgr->getMessage(&message, "Common", sFileFormatPreparingLabel)) mWindow->setMessage(&message);
    mWindow->requestIn();
}

void FileFormatLayoutMgr::showPrepared()
{
    MessageInfo message;
    message.mSize = 0;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    if (sMessageMgr->getMessage(&message, "Common", sFileFormatPreparedLabel)) mWindow->setNextMessage(&message);
}
