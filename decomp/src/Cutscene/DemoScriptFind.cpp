#include "Cutscene/DemoScriptFind.hpp"

#include "Cutscene/DemoMgrRead6.hpp"
#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 DemoScript::findActor(const sead::SafeString& name)
{
    s32 index;
    if (isEqual(name, "Link")) {
        if (!isEqual(mActorNames[15], "Link")) return -1;
        index = 0xF;
    } else {
        s32 i = 0;
        if (mActorNum <= 0) return -1;
    L1F:;
        for (;;) {
            sead::FixedSafeString<16>* fixedSafeString = &mActorNames[i];
            while (!isEqual(name, *fixedSafeString)) {
                i++;
                if (mActorNum <= i) return -1;
                fixedSafeString = &mActorNames[0];
                if ((u32)i < 16) goto L1F;
            }
            index = i;
            return index;
        }
        index = i;
    }
    return index;
}

s32 DemoPaintingNames::find(const sead::SafeString& name)
{
    s32 index;
    if (isEqual(name, "Link")) {
        if (!isEqual(mNames[3], "Link")) return -1;
        index = 3;
    } else {
        s32 i = 0;
        if (mNum <= 0) return -1;
    L1F:;
        for (;;) {
            sead::FixedSafeString<16>* fixedSafeString = &mNames[i];
            while (!isEqual(name, *fixedSafeString)) {
                i++;
                if (mNum <= i) return -1;
                fixedSafeString = &mNames[0];
                if ((u32)i < 4) goto L1F;
            }
            index = i;
            return index;
        }
        index = i;
    }
    return index;
}

// For powf, which calculates with the bits of a float.
u32 floatBitsToUInt(s32 bits)
{
    return toUInt(flt(bits));
}
