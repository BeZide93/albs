#pragma once

#include "Gfx/OrthoCamera.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Gfx/TextWriter.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class Color4f; }
namespace sead { class Viewport; }

// Draws the pages of a TextMenu: the backgrounds with sead::PrimitiveRenderer, the texts with sead::TextWriter.
// 0x158 bytes, as far as is known
class TextMenuDrawer
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual ~TextMenuDrawer(); // 00496040 v08
    virtual void beginBack(sead::Viewport* viewport); // 00495DDC v10
    virtual void endBack(); // 00495CBC v14
    virtual void drawPageBack(sead::Vector3f* position, sead::Vector2f* size); // 00495E50 v18
    virtual void drawTitleBack(sead::Vector3f* position, sead::Vector2f* size); // 00495ED8 v1C
    virtual void drawItemBack(sead::Vector3f* position, sead::Vector2f* size); // 00495EA0 v20
    virtual void drawScrollBar(sead::Vector3f* position, sead::Vector2f* size, f32 start, f32 end); // 00495CF4 v24
    virtual void drawRect(sead::Vector3f* position, sead::Vector2f* size, sead::Color4f* topColor, sead::Color4f* bottomColor, s32 a5); // 00495F0C v28
    virtual void beginText(sead::Viewport* viewport); // 0048AB78 v2C
    virtual void endText(); // 0048AB58 v30
    virtual void drawTitle(sead::Vector3f* position, sead::SafeString* title); // 00495DA4 v34
    virtual void drawItemText(sead::Vector3f* position, sead::SafeString* text); // 00495CA8 v38
    virtual void drawCursor(sead::Vector3f* position); // 00495E84 v3C
    virtual void drawMoreMark(sead::Vector3f* position); // 00495ED4 v40
    virtual void drawText(sead::Vector3f* position, sead::SafeString* text, sead::Color4f* color); // 00495FE8 v44
    virtual f32 getLineHeight(); // 00495DB8 v48
    virtual f32 getCharWidth(); // 00495CCC v4C

    sead::OrthoProjection mProjection; // 4
    sead::OrthoCamera mCamera; // B0
    sead::TextWriter mTextWriter; // 108
};
