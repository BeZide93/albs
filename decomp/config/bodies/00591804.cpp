extern void __set_errno(s32);

f32 tanF(f32 radians)
{
    s32 quadrant;
    s32 raw = bits(radians);
    if ((u32)(raw << 1) < 0x7E921FB6) {
        quadrant = (u32)(raw << 1) < 0x73000000 ? -1 : 0;                    // so small that nothing has to be worked out
    } else if ((u32)(raw & 0x7FFFFFFF) < 0x46490E49) {
        f32 turns = radians * 0.63661975f;
        turns = raw < 0 ? turns - 8388608.0f + 8388608.0f : turns + 8388608.0f - 8388608.0f;
        quadrant = toInt(turns) & 3;
        radians = radians - turns * 1.5703125f - turns * 0.0004837513f - turns * 7.5495336e-8f - turns * 2.563344e-12f;
    } else {
        radians = reduceAngleF(&quadrant, raw, radians);
    }
    if (quadrant < 0) {
        u32 size = bits(radians) << 1;
        if (size > 0xFF000000) return radians + radians;
        if (size == 0xFF000000) {
            __set_errno(1);
            return 0.0f / 0.0f;
        }
        if (classifyFloat(bits(radians)) == 4) underflowF();
        return radians;
    }
    f32 square = radians * radians;
    f32 result = radians + radians * ((0.33332947f + square * (0.13342746f + square * (0.05315177f + square * (0.025203008f + square * (0.0020511774f + square * 0.009943421f))))) * square);
    return (quadrant & 1) != 0 ? -1.0f / result : result;
}
