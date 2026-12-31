#pragma once

#include "Math/Vector.hpp"

namespace nw { namespace lyt { class TexCoordQuad; } }

// 0x20 bytes, as far as is known
class nw::lyt::TexCoordQuad
{
public:
    sead::Vector2f mVtx[4]; // 0
};
