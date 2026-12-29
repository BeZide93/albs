#include "Library/CompareText.hpp"

#include "Actor/Object/MapLoruleCastle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool containsText(const sead::SafeString& text, const sead::SafeString& part)
{
    s32 rest[3];
    s32 k;
    s32 isSame;
    s32 isFound;
    const char* p = text.cstr();
    s32 partLength = 0;
    s32 textLength = partLength;
    for (;;) {
        if (p[textLength] != 0) {
            textLength++;
            if (textLength <= 0x40000) continue;
            break;
        }
        if (textLength > 0x40000) break;
    L15:;
        const char* p2 = part.cstr();
        for (s32 i = 0; i <= 0x40000; i++) {
            if (p2[i] == 0) {
                if (i > 0x40000) break;
                partLength = i;
                break;
            }
        }
        s32 lastStart = textLength - partLength;
        s32 j = 0;
        if (lastStart >= 0) {
            for (;;) {
                new (((sead::SafeString*)rest)) sead::SafeString(&text.mStringTop[j]);
                s32 limit = partLength;
                ((void (*)(s32))data_006F5990)((s32)((sead::SafeString*)rest));
                const char* restText = ((sead::SafeString*)rest)->cstr();
                const char* partText = part.cstr();
                if (restText != partText) {
                    if (limit > 0x40000) {
                        limit = 0x40000;
                        k = 0;
                    } else {
                        k = 0;
                        if (limit <= 0) goto L55;
                    }
                    const char* stringTop = ((sead::SafeString*)rest)->mStringTop;
                    for (;;) {
                        s32 restLetter = (s8)stringTop[k];
                        if (restLetter == 0 && partText[k] == 0) goto L55;
                        if (restLetter == 0) break;
                        s32 partLetter = (s8)partText[k];
                        if (partLetter == 0 || restLetter != partLetter) break;
                        k++;
                        if (k >= limit) goto L55;
                    }
                    isSame = 0;
                    goto L58;
                }
            L55:;
                isSame = 1;
            L58:;
                if (isSame != 0) break;
                j++;
                if (lastStart < j) goto L61;
            }
            if (j != -1) {
                isFound = 1;
                return isFound;
            }
        }
    L61:;
        isFound = 0;
        return isFound;
    }
    textLength = partLength;
    goto L15;
}

bool isEqual(const sead::SafeString& a, const sead::SafeString& b)
{
    if (a.isEqual(b)) return true;
    return false;
}

// Compares no more than so many characters.
s32 compareText(const sead::SafeString& a, const sead::SafeString& b, s32 length)
{
    s32 i;
    s32 limit = length;
    vcall<void>(&a, 0x8);
    const char* textA = a.cstr();
    const char* textB = b.cstr();
    if (textA != textB) {
        if (limit > 0x40000) {
            limit = 0x40000;
            i = 0;
        } else {
            i = 0;
            if (limit <= 0) return 0;
        }
        const char* stringTop = a.mStringTop;
        for (;;) {
            s32 letterA = (s8)stringTop[i];
            if (letterA == 0 && textB[i] == 0) return 0;
            if (letterA == 0) break;
            s32 letterB = (s8)textB[i];
            if (letterB != 0) {
                if (letterA < letterB) break;
                if (letterA <= letterB) {
                    i++;
                    if (limit > i) continue;
                    return 0;
                }
            }
            return 1;
        }
        return -1;
    }
    return 0;
}

// Where the part occurs first, or -1.
s32 findText(const sead::SafeString& text, const sead::SafeString& part)
{
    s32 rest[3];
    s32 j;
    s32 isSame;
    s32 textLength = text.calcLength();
    s32 partLength = part.calcLength();
    s32 i = 0;
    if (textLength - partLength >= 0) {
        for (;;) {
            new (((sead::SafeString*)rest)) sead::SafeString(&text.mStringTop[i]);
            s32 limit = partLength;
            ((void (*)(s32))data_006F5990)((s32)((sead::SafeString*)rest));
            const char* restText = ((sead::SafeString*)rest)->cstr();
            const char* partText = part.cstr();
            if (restText != partText) {
                if (limit > 0x40000) {
                    limit = 0x40000;
                    j = 0;
                } else {
                    j = 0;
                    if (limit <= 0) goto L56;
                }
                const char* stringTop = ((sead::SafeString*)rest)->mStringTop;
                for (;;) {
                    s32 restLetter = (s8)stringTop[j];
                    if (restLetter == 0 && partText[j] == 0) goto L56;
                    if (restLetter == 0) break;
                    s32 partLetter = (s8)partText[j];
                    if (partLetter == 0 || restLetter != partLetter) break;
                    j++;
                    if (j >= limit) goto L56;
                }
                isSame = 0;
                goto L59;
            }
        L56:;
            isSame = 1;
        L59:;
            if (isSame != 0) break;
            i++;
            if (textLength - partLength < i) return -1;
        }
        return i;
    }
    return -1;
}
