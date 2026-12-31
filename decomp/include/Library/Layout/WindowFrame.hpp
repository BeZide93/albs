#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class WindowFrame; } }

// 0x8 bytes, as far as is known
class nw::lyt::WindowFrame
{
public:
    u8 mTextureFlip; // 0
    u8 unk1[0x3];
    nw::lyt::Material* mMaterial; // 4
};
