#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class BoolArray;
class GameLayout;
class LayoutTextSearcher;
class PaneVisibilityCollector;
class PartsPane;
struct S_0026E7D4__28;
struct S_0026E7D4__2C;
struct S_0067F578_50_0;
struct S_0067F578_C;
namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class BuildResSet; } }
namespace nw { namespace lyt { class ControlCreator; } }
namespace nw { namespace lyt { class MatrixContext; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class ResBlock; } }
namespace nw { namespace lyt { class ResPartsPaneBasicInfo; } }

// What the panes need to calculate their matrices and alpha.
// 0x18 bytes, as far as is known
class nw::lyt::MatrixContext
{
public:
    u8 unk0[0x4];
    sead::Matrix34f* mViewMatrix; // 4
    sead::Vector2f mLocationAdjustScale; // 8
    f32 mGlobalAlpha; // 10
    bool mIsLocationAdjusted; // 14
    bool mUpdatesHiddenPanes; // 15
    bool mUpdatesTransparentPanes; // 16
    bool mIsAlphaInherited; // 17
};

// Goes through all panes below a parts pane and writes down which of them can be seen. The stack holds whether each parent can.
// 0x54 bytes, as far as is known
class PaneVisibilityCollector
{
public:
    void collect(PartsPane* root); // 0067F578

    bool* mStack; // 0
    s32 mStackSize; // 4
    s32 mStackFirst; // 8
    s32 mStackNum; // C
    bool mStackBuffer[64]; // 10
    BoolArray* mVisibles; // 50
};

// 0x30 bytes, as far as is known
struct S_0026E7D4__28
{
    u8 unk0[0x30];
};

// 0x34 bytes, as far as is known
struct S_0026E7D4__2C
{
    u8 unk0[0xc];
    S_0026E7D4__2C* unkC; // C
    u8 unk10[0x24];
};

// 0x4 bytes, as far as is known
struct S_0067F578_C
{
    s8 unk0; // 0
    u8 unk1[0x3];
};

// 0xc bytes, as far as is known
class BoolArray
{
public:
    s32 mNum; // 0
    s32 mNumMax; // 4
    bool* mItems; // 8
};

// 0x4 bytes, as far as is known
struct S_0067F578_50_0
{
    u8 unk0[0x4];
};

// What every pane needs while a layout is being made.
// 0x3c bytes, as far as is known
class nw::lyt::BuildArgSet
{
public:
    sead::Vector2f mPartsScale; // 0
    sead::Vector2f mPartsSize; // 8
    nw::lyt::ControlCreator* mControlCreator; // 10
    LayoutTextSearcher* mTextSearcher; // 14
    GameLayout* mLayout; // 18
    nw::lyt::BuildResSet* mResSet; // 1C
    nw::lyt::BuildResSet* mOverrideResSet; // 20
    u32 mOverrideFlags; // 24
    nw::lyt::ResPartsPaneBasicInfo* mPaneBasicInfo; // 28
    nw::lyt::Pane* mParentPane; // 2C
    nw::lyt::ResBlock* mUserData; // 30
    nw::lyt::ResBlock* mOverrideBlock; // 34
    s32 mGroupDepth; // 38
};
