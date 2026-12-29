#pragma once

#include "Library/FontResFontBase.hpp"
#include "Library/FontResFontResource.hpp"
#include "Types.hpp"

namespace nw { namespace font { class OldFontInformation; } }
namespace nw { namespace font { class ResFont; } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x48 bytes
class nw::font::ResFont : public nw::font::ResFontBase
{
public:
    ResFont(); // 00421244
    ~ResFont(); // 0042125C
    void* removeResource(); // 004202DC
    void initializeTexture(); // 004201B8
    void setResourceBuffer(nw::ut::BinaryFileHeader* resource, nw::font::OldFontInformation* fontInfo, nw::font::FontKerningTable* kerningTable); // 0042021C
    bool setResource(void* resource); // 00420F0C
    static nw::font::FontInformation* rebuild(nw::ut::BinaryFileHeader* file); // 004210B4

    nw::font::FontInformation mConvertedFontInfo; // 2C
    u16 mSheetCount; // 44
    s16 mBaseline; // 46
};
