#include "Library/FindText.hpp"

#include "Actor/Object/MapLoruleCastle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Where the part occurs last, or -1.
s32 rfindText(const sead::SafeString& text, const sead::SafeString& part)
{
    s32 rest[2];
    s32 result;
    s32 i;
    s32 isSame;
    s32 textLength = text.calcLength();
    s32 partLength = part.calcLength();
    s32 start = textLength - partLength;
    if (start >= 0) {
        do {
            new (((sead::SafeString*)rest)) sead::SafeString(&text.mStringTop[start]);
            s32 limit = partLength;
            ((void (*)(s32))data_006F5990)((s32)((sead::SafeString*)rest));
            const char* restText = ((sead::SafeString*)rest)->cstr();
            const char* partText = part.cstr();
            if (restText != partText) {
                if (limit > 0x40000) {
                    limit = 0x40000;
                    i = 0;
                } else {
                    i = 0;
                    if (limit <= 0) goto L56;
                }
                const char* stringTop = ((sead::SafeString*)rest)->mStringTop;
                for (;;) {
                    s32 restLetter = (s8)stringTop[i];
                    if (restLetter == 0 && partText[i] == 0) goto L56;
                    if (restLetter == 0) break;
                    s32 partLetter = (s8)partText[i];
                    if (partLetter == 0 || restLetter != partLetter) break;
                    i++;
                    if (i >= limit) goto L56;
                }
                isSame = 0;
                goto L59;
            }
        L56:;
            isSame = 1;
        L59:;
            if (isSame != 0) break;
            start--;
        } while (start >= 0);
        result = start;
    } else {
        result = -1;
    }
    return result;
}
