#pragma once

#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class BoundBox2f; }
namespace sead { class Camera; }
namespace sead { class FontBase; }
namespace sead { class Projection; }
namespace sead { class TextWriter; }
namespace sead { class Viewport; }

// Nintendo's sead::TextWriter: draws text with a font, for tools and debugging.
// 0x50 bytes, as far as is known
class sead::TextWriter
{
public:
    virtual void vf00();
    TextWriter(); // 0048ABB8
    void print(const char* text, s32 length, bool isDrawing, sead::BoundBox2f* outBox); // 0048A6CC
    void printUtf16(const char16* text, s32 length, bool isDrawing, sead::BoundBox2f* outBox); // 0048A744
    void printLines(const char16* text, s32 length, bool isDrawing, sead::BoundBox2f* outBox, sead::Projection* projection, sead::Camera* camera); // 0048A828
    static void setupGraphics(); // 0048AB2C
    static sead::FontBase* getDefaultFont(); // 0048AB38
    void endDraw(); // 0048AB60
    void beginDraw(); // 0048AB94

    sead::Viewport* mViewport; // 4
    sead::Projection* mProjection; // 8
    sead::Camera* mCamera; // C
    sead::FontBase* mFont; // 10
    sead::Vector2f mCursor; // 14
    sead::Vector2f mScale; // 1C
    sead::Color4f mColor; // 24
    f32 unk34; // 34
    f32 mLineSpace; // 38
    sead::Matrix34f* mMatrix; // 3C
    f32 mWidthLimit; // 40
    const char16* mFormatBuffer; // 44
    s32 mFormatBufferSize; // 48
    bool mBeginsByItself; // 4C
    u8 unk4D[0x3];
};
