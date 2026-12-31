#include "Menu/GameOverButtonText.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/GameOverButton.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void GameOverButton::setText(const sead::SafeString& label)
{
    MessageInfo message;
    if (mText) {
        message.mIndex = -1;
        message.mText = NULL;
        message.mFile = NULL;
        message.mSize = 0;
        if (sMessageMgr->getMessage(&message, sGameOverLayoutName, label)) {
            sead::WFixedSafeString<32> buffer;
            s32 length = (u16)message.copyText(&buffer);
            GameTextBox* text = mText;
            const char16* string = buffer.cstr();
            text->setString(string, 0, length);
        }
    }
}
