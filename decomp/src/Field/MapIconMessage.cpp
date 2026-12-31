#include "Field/MapIconMessage.hpp"

#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/MapFieldParts.hpp"
#include "Library/CompareText.hpp"
#include "Menu/MapIcon.hpp"
#include "Menu/MapMgr.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// What stands before the slash in the icon's message; -1 if there is none.
s32 MapIcon::getMessageFile(sead::BufferedSafeString* out)
{
    if (out && mMessage) {
        s32 separator = findText(*mMessage, "/");
        if (separator != 0) {
            sead::BufferedSafeString* message = mMessage;
            const char* stringTop = out->mStringTop;
            s32 copyLength = separator;
            if (separator < 0) copyLength = message->calcLength();
            s32 bufferSize = out->mBufferSize;
            if (bufferSize <= copyLength) copyLength = bufferSize - 1;
            memcpy((void*)stringTop, (void*)message->cstr(), copyLength);
            ((char*)stringTop)[copyLength] = 0;
            return separator;
        }
    }
    return -1;
}

// What stands behind the slash in the icon's message; -1 if there is none.
s32 MapIcon::getMessageLabel(sead::BufferedSafeString* out)
{
    if (out && mMessage) {
        s32 separator = findText(*mMessage, "/");
        if (separator != 0) {
            s32 messageLength = mMessage->calcLength();
            s32 labelLength = messageLength - separator - 1;
            s32 copyLength = labelLength;
            const char* label = &mMessage->cstr()[separator + 1];
            const char* stringTop = out->mStringTop;
            if (labelLength < 0) copyLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(label))->calcLength();
            s32 bufferSize = out->mBufferSize;
            if (bufferSize <= copyLength) copyLength = bufferSize - 1;
            memcpy((void*)stringTop, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(label))->cstr(), copyLength);
            ((char*)stringTop)[copyLength] = 0;
            return labelLength;
        }
    }
    return -1;
}

bool MapIcon::isFlagOn(s32 index)
{
    return sMapMgr->isFlagOn(mFlagNums[index], mFlagKinds[index]);
}
