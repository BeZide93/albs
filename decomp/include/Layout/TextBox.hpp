#pragma once

#include "Gfx/Color4u8.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace font { class DispStringBuffer; } }
namespace nw { namespace font { class Font; } }
namespace nw { namespace font { class StringDrawer; } }
namespace nw { namespace font { class TagProcessorBase; } }
namespace nw { namespace font { class TextWriterBase; } }
namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class MatrixContext; } }
namespace nw { namespace lyt { class PaneVisitor; } }
namespace nw { namespace lyt { class ResTextBox; } }
namespace nw { namespace lyt { class TextBox; } }

// A pane with text in it. The string is UTF-16; what the graphics chip gets for it is made anew when mFlags says that something changed.
// 0x104 bytes, as far as is known
class nw::lyt::TextBox : public nw::lyt::Pane
{
public:
    TextBox(nw::lyt::ResTextBox* block, nw::lyt::ResTextBox* overrideBlock, nw::lyt::BuildArgSet* args, bool isBufferless); // 00405AE0
    virtual s32 getRuntimeTypeInfo(); // 00569560 v08
    virtual void setVtxColorElement(s32 index, u8 value); // 004057DC v20
    virtual u8 getMaterialNum(); // 00569300 v24
    virtual nw::lyt::Material* getMaterial(s32 index); // 00569254 v28
    virtual void calculateMatrix(nw::lyt::MatrixContext* context, bool isParentDirty); // 00405618 v40
    virtual bool accept(nw::lyt::PaneVisitor* visitor); // 0040566C v44
    virtual void allocateStringBuffer(u16 length); // 00403FE4 v54
    virtual void freeStringBuffer(); // 00405790 v58
    virtual u16 setString(const char16* string, s32 offset); // 00405998 v5C
    virtual u16 setString(const char16* string, s32 offset, s32 length); // 00405A44 v60
    virtual void makeTextCommands(nw::font::StringDrawer* drawer); // 00405810 v64
    virtual void setUpTextWriter(nw::font::TextWriterBase* writer); // 00405684 v68
    void calculateTextMtx(sead::Matrix34f* out); // 005694A0
    F2 getTextOffset(sead::Vector2f* size, bool isRounded); // 00569264
    void initialize(); // 00405910

    const char16* mTextBuffer; // A4
    const char* mTextId; // A8
    sead::Color4u8 mTextColors[2]; // AC
    nw::font::Font* mFont; // B4
    sead::Vector2f mFontSize; // B8
    f32 mLineSpace; // C0
    f32 mCharSpace; // C4
    nw::font::TagProcessorBase* mTagProcessor; // C8
    u16 mTextBufferLength; // CC
    u16 mTextLength; // CE
    u8 mTextPosition; // D0
    u8 unkD1[0x3];
    f32 mItalicRatio; // D4
    sead::Vector2f mShadowOffset; // D8
    sead::Vector2f mShadowScale; // E0
    sead::Color4u8 mShadowTopColor; // E8
    sead::Color4u8 mShadowBottomColor; // EC
    f32 mShadowItalicRatio; // F0
    u8 mTextFlags; // F4
    u8 unkF5[0x3];
    nw::lyt::Material* mMaterial; // F8
    nw::font::DispStringBuffer* mDispStringBuffer; // FC
    u8 unk100[0x4];
};
