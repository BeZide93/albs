#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class FieldPosAddData; } }

// 0x10 bytes, as far as is known
class nw::eft::FieldPosAddData
{
public:
    sead::Vector3f mAdd; // 0
    bool mIsWorld; // C
    u8 unkD[0x3];
};
