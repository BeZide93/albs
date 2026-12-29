#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class TextMenuDrawer;

// A line of a TextMenuPage.
// 0x5c bytes, as far as is known
class TextMenuItem
{
public:
    TextMenuItem(); // 0048D854
    virtual ~TextMenuItem(); // 0048D8B8 v00
    virtual void getText(sead::BufferedSafeString* out); // 0057E1CC v08
    virtual void drawText(TextMenuDrawer* drawer, sead::Vector3f* position); // 0048D7DC v0C
    virtual void drawBack(TextMenuDrawer* drawer, sead::Vector3f* position, sead::Vector2f* size); // 0048D7B8 v10

    s32 mIndex; // 4
    s32 unk8; // 8
    s32 mIndent; // C
    sead::FixedSafeString<64> mText; // 10
};
