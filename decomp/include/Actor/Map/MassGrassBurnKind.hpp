#pragma once


class PackedColor;
namespace sead { namespace hostio { class Curve; } }

// How grass changes color while it burns: the color that it takes on, and how fast.
// 0x8 bytes, as far as is known
class MassGrassBurnKind
{
public:
    PackedColor* mColor; // 0
    sead::hostio::Curve* mCurve; // 4
};
