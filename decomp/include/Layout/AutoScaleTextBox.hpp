#pragma once

#include "Layout/TextBox.hpp"
#include "Math/Vector.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Types.hpp"

class TextSpan;
namespace nw { namespace font { class TextWriterBase; } }
namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class MatrixContext; } }
namespace nw { namespace lyt { class ResTextBox; } }

// The game's text box: with AutoScale in its user data it makes the text narrower (to 80 percent at most) so that it fits.
// 0x14c bytes, as far as is known
class GameTextBox : public nw::lyt::TextBox
{
public:
    GameTextBox();
    virtual s32 getRuntimeTypeInfo(); // 0051E5AC v08
    virtual void calculateMatrix(nw::lyt::MatrixContext* context, bool isParentDirty); // 00405614 v40
    virtual u16 setString(const char16* string, s32 offset); // 0012F388 v5C
    virtual u16 setString(const char16* string, s32 offset, s32 length); // 0012F464 v60
    virtual void setUpTextWriter(nw::font::TextWriterBase* writer); // 0012F0A0 v68
    void scaleText(TextSpan* text); // 0012F0E0
    GameTextBox* construct(nw::lyt::ResTextBox* block, nw::lyt::ResTextBox* overrideBlock, nw::lyt::BuildArgSet* args); // 0012F4D4
    void fitText(TextSpan* text); // 0012F08C
    void readUserData(); // 0012F1DC
    s32 getUserDataNum(); // 00568B3C
    s32 getUserData(); // 00568B58

    s32 unk104; // 104
    f32 unk108; // 108
    sead::Vector2f mOriginalFontSize; // 10C
    GameTagProcessor mGameTagProcessor; // 114
    f32 unk144; // 144
    bool mAutoScale; // 148
    u8 unk149[0x3];
};
