#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class NumberWidget;
struct S_C_006E327C_28;
struct S_C_006E327C_28_0;
struct S_C_006E327C_38;
struct S_C_006E327C_54;

// 0x4 bytes, as far as is known
struct S_C_006E327C_28
{
    S_C_006E327C_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006E327C_54
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006E327C_38
{
    f32 unk0; // 0
};

// 0xa0 bytes, as far as is known
struct S_C_006E327C_28_0
{
    u8 unk0[0x74];
    s32 unk74; // 74
    u8 unk78[0x4];
    s32 unk7C; // 7C
    u8 unk80[0x1e];
    u8 unk9E; // 9E
    u8 unk9F[0x1];
};

// A number made of pictures (P_Num_00 is the ones), whose texture is moved to the digit.
// 0x5c bytes
class NumberWidget : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(NumberWidget, LayoutWidget);
    NumberWidget(s32 digitNum); // 0034C698
    NumberWidget(s32 digitNum, s32 maxNumber); // 0034C74C
    void createBuffers(); // 0034B980
    void setSounds(const sead::SafeString& name); // 0034C200
    void setNumber(s32 number); // 0034C57C
    void setDigit(s32 index, s32 digit, f32 rate); // 0034C4C0
    void initialize(AnimLayout* parent, const sead::SafeString& name); // 0034BA3C
    bool updateCount(); // 0034BB9C
    void startCount(s32 from, s32 to, s32 frames); // 0034C0E4
    void setMaxColor(bool isMax); // 0034C47C

    sead::PtrArrayImpl mMaterials; // 20
    s32 mDigitNum; // 2C
    s32 mMaxNumber; // 30
    s32 mShownDigitNum; // 34
    f32* mShownDigits; // 38
    s32 mDigitModeNum; // 3C
    u8* mDigitModes; // 40
    s32 mTargetNumber; // 44
    f32 mShownNumber; // 48
    s32 mFramesLeft; // 4C
    s32 mSoundIdNum; // 50
    s32* mSoundIds; // 54
    bool mPlaysSounds; // 58
    u8 unk59[0x3];
};
