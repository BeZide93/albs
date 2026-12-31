#include "Menu/SRCSignBoardParts.hpp"
#include "Raw.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The name the player gave the file.
void SaveMgr::getPlayerName(sead::WBufferedSafeString* out)
{
    s32 name[2];
    if (!out) return;
    SaveFile* file = mFile;
    if (file && file->mPlayerInfo.mName[0] != 0) {
        ((sead::SafeString*)name)->mStringTop = (const char*)&file->mPlayerInfo;
        field<s32>(((sead::SafeString*)name), 0x0) = (s32)data_006F599C;
        const char16* stringTop = out->mStringTop;
        const char* nameText = ((sead::SafeString*)name)->cstr();
        s32 i = 0;
        s32 v = i;
        for (;;) {
            if (field<u16>(nameText, i * 2) != 0) {
                i++;
                if (i <= 0x40000) continue;
                break;
            }
            if (i > 0x40000) break;
        L23:;
            s32 bufferSize = out->mBufferSize;
            if (bufferSize <= i) i = bufferSize - 1;
            memcpy((void*)stringTop, (void*)((sead::SafeString*)name)->cstr(), i << 1);
            ((char16*)stringTop)[i] = v;
            return;
        }
        i = v;
        goto L23;
    }
}
