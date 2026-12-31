#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;

// What a save file's button shows: the player's name and the hearts.
// 0x15c bytes
class FileStateOne : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(FileStateOne, LayoutWidget);
    FileStateOne(AnimLayout* parent, const sead::SafeString& name); // 0047FE9C
    void setName(sead::WSafeString* name); // 0047FD30
    void setNewFile(); // 0047FE10
    void setFile(s32 file, s32 a2, s32 a3); // 0047F9CC

    LayoutAnim mHardModeAnim; // 20
    LayoutAnim mChangeAnim; // 2C
    LayoutAnim mStateAnim; // 38
    LayoutAnim mNumberAnim; // 44
    LayoutAnim mWaitAnim; // 50
    LayoutAnim mWaitInOutAnim; // 5C
    LayoutAnim mHeartAnims[20]; // 68
    bool mIsHardMode; // 158
    u8 unk159[0x3];
};
