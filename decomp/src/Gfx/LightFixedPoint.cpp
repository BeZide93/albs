#include "Gfx/LightFixedPoint.hpp"

#include "Raw.hpp"
#include "Types.hpp"

void beginCommands(u32** writer, u32* commands)
{
    *writer = commands;
    writer[3] = NULL;
    writer[1] = commands;
    writer[4] = NULL;
    writer[2] = commands;
}

// As the 13 bits with 11 behind the point that the chip takes for a light's direction.
s32 toFixed13(f32 value)
{
    if (value == 0.0f || 0xFF == (s32)((u32)(bits(value) << 1) >> 0x18)) return 0;
    f32 x = (value + 2.0f) * 2048.0f;
    if (!(0.0f > x)) {
        if (x < 8192.0f) {
            if (x < 4096.0f) return toUInt(x + 4096.0f);
        } else {
            x = 8191.0f;
        }
        return toUInt(x - 4096.0f);
    }
    x = 0.0f;
    return toUInt(x + 4096.0f);
}
