extern void __set_errno(s32);

f32 sinF(f32 angle)
{
    s32 quadrant;
    s32 raw = bits(angle);
    if ((u32)(raw << 1) < 0x7E921FB6) {
        quadrant = (u32)(raw << 1) < 0x73000000 ? -1 : 0;                    // so small that nothing has to be worked out
    } else if ((u32)(raw & 0x7FFFFFFF) < 0x46490E49) {
        f32 turns = angle * 0.63661975f;
        turns = raw < 0 ? turns - 8388608.0f + 8388608.0f : turns + 8388608.0f - 8388608.0f;
        quadrant = toInt(turns) & 3;
        angle = angle - turns * 1.5703125f - turns * 0.0004837513f - turns * 7.5495336e-8f - turns * 2.563344e-12f;
    } else {
        angle = reduceAngleF(&quadrant, raw, angle);
    }
    if (quadrant < 0) {
        u32 size = bits(angle) << 1;
        if (size > 0xFF000000) return angle + angle;
        if (size == 0xFF000000) {
            __set_errno(1);
            return 0.0f / 0.0f;
        }
        if (classifyFloat(bits(angle)) == 4) underflowF();
        return angle;
    }
    f32 square = angle * angle;
    f32 result = (quadrant & 1) != 0 ? 1.0f + square * (-0.49999896f + square * (0.041656293f + square * -0.0013597823f)) : angle + angle * ((-0.16666651f + square * (0.008331979f - square * 0.00019495636f)) * square);
    return (quadrant & 2) != 0 ? -result : result;
}
