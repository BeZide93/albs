#pragma once

#include "Types.hpp"

namespace nw { namespace font { class DispCharacter; } }
namespace nw { namespace font { class TextureObject; } }

// A printed character, kept in a string buffer until the drawing commands are made.
// 0x20 bytes, as far as is known
class nw::font::DispCharacter
{
public:
    s16 mWidth; // 0
    s16 mHeight; // 2
    s16 mX; // 4
    s16 mY; // 6
    u32 mColors[2]; // 8
    s16 mTexLeft; // 10
    s16 mTexTop; // 12
    s16 mTexRight; // 14
    s16 mTexBottom; // 16
    nw::font::TextureObject* mTextureObject; // 18
    s16 mItalicOffset; // 1C
    u16 mSheet; // 1E
};
