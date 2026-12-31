#include "Actor/ReactionNames.hpp"

#include "Collision/KclTriangle.hpp"
#include "Library/CompareText.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays5.hpp"
#include "Types.hpp"

extern s32 sReactionDamageNamesGuard;
extern u8 data_007306E4[];
extern u8 data_007306EC[];
extern u8 data_007306F4[];
extern u8 data_007306FC[];
extern u8 data_00730704[];
extern u8 data_0073070C[];
extern u8 data_00730714[];
extern u8 data_0073071C[];
extern u8 data_00730724[];
extern u8 data_0073072C[];

s32 getReactionDamageIndex(const sead::SafeString& name)
{
    const char* damageName;
    s32 isFound;
    s32 i = 0;
    s32 isNotFound = i;
    for (;;) {
        if (i == -1) {
            damageName = "None";
        } else {
            if ((sReactionDamageNamesGuard & 1) == 0 && __cxa_guard_acquire(&sReactionDamageNamesGuard) != 0) {
                new ((void*)sReactionDamageNames) sead::SafeString("Normal");
                new ((void*)data_007306E4) sead::SafeString("Middle");
                new ((void*)data_007306EC) sead::SafeString("Big");
                new ((void*)data_007306F4) sead::SafeString("Boyoyon");
                new ((void*)data_007306FC) sead::SafeString("Boyoyon2");
                new ((void*)data_00730704) sead::SafeString("Piyori");
                new ((void*)data_0073070C) sead::SafeString("BiriBiri");
                new ((void*)data_00730714) sead::SafeString("FireDamage");
                new ((void*)data_0073071C) sead::SafeString("FireDamageBig");
                new ((void*)data_00730724) sead::SafeString("IceDamage");
                new ((void*)data_0073072C) sead::SafeString("Max");
            }
            damageName = sReactionDamageNames[i].mStringTop;
        }
        if (((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(damageName))->isEqual(name)) {
            isFound = 1;
        } else {
            isFound = isNotFound;
        }
        if (isFound != 0) break;
        i++;
        if (i >= 0xA) return -1;
    }
    return (s8)i;
}

// 0x1F for "None", -1 for a name that no weapon has.
s32 getReactionWeaponIndex(const sead::SafeString& name)
{
    s32 weaponName[2];
    s32 isNone;
    s32 index;
    s32 isFound;
    if (name.isEqual("None")) {
        isNone = 1;
    } else {
        isNone = 0;
    }
    if (isNone != 0) {
        index = 0x1F;
    } else {
        s32 i = 0;
        for (;;) {
            getReactionWeaponName(((sead::SafeString*)weaponName), i);
            if (((sead::SafeString*)weaponName)->isEqual(name)) {
                isFound = 1;
            } else {
                isFound = 0;
            }
            if (isFound != 0) break;
            i++;
            if (i >= 0x12) return -1;
        }
        index = (s8)i;
    }
    return index;
}

void KclTriangle::set(KclData* data, KclPrism* prism)
{
    mData = data;
    mPrism = prism;
    mPrismIndex = (s32)((u8*)prism + -(s32)data->mPrisms) >> 4;
    u16 positionIndex = prism->mPositionIndex;
    sead::Vector3f* prismPosition = &data->mPositions[positionIndex];
    mPosition.x = prismPosition->x;
    mPosition.y = prismPosition->y;
    mPosition.z = prismPosition->z;
    mThickness = mData->mThickness;
}
