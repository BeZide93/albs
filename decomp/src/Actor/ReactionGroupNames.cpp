#include "Actor/ReactionGroupNames.hpp"

#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays12.hpp"
#include "Types.hpp"

extern s32 sReactionDamageAttrNamesGuard;
extern u8 data_0073073C[];
extern u8 data_00730744[];
extern u8 data_0073074C[];
extern u8 data_00730754[];

s32 getReactionGroupIndex(const sead::SafeString& name)
{
    s32 groupName[2];
    s32 isFound;
    s32 i = 0;
    s32 isNotFound = i;
    for (;;) {
        getReactionGroupName(((sead::SafeString*)groupName), i);
        if (((sead::SafeString*)groupName)->isEqual(name)) {
            isFound = 1;
        } else {
            isFound = isNotFound;
        }
        if (isFound != 0) break;
        i++;
        if (i >= 0xF) return 0;
    }
    return (u8)i;
}

s32 getReactionDamageAttrIndex(const sead::SafeString& name)
{
    const char* attrName;
    s32 isFound;
    s32 i = 0;
    s32 isNotFound = i;
    do {
        if (i == -1) {
            attrName = "Unknown";
        } else {
            if ((sReactionDamageAttrNamesGuard & 1) == 0 && __cxa_guard_acquire(&sReactionDamageAttrNamesGuard) != 0) {
                new ((void*)sReactionDamageAttrNames) sead::SafeString("Normal");
                new ((void*)data_0073073C) sead::SafeString("Fire");
                new ((void*)data_00730744) sead::SafeString("Sand");
                new ((void*)data_0073074C) sead::SafeString("Ice");
                new ((void*)data_00730754) sead::SafeString("Max");
            }
            attrName = sReactionDamageAttrNames[i].mStringTop;
        }
        if (((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(attrName))->isEqual(name)) {
            isFound = 1;
        } else {
            isFound = isNotFound;
        }
        if (isFound != 0) return (s8)i;
        i++;
    } while (i < 4);
    return -1;
}
