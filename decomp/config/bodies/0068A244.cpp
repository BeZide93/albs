f32 curveHermit2DSmooth(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    s32 pointNum = info->mUsedNum / 3;
    s32 last = (pointNum - 1) * 3;
    if (floats[0] >= rate) return floats[1];
    if (floats[last] <= rate) return floats[last + 1];
    for (s32 i = 0; i < pointNum; i++) {
        s32 offset = i * 3;
        if (floats[offset + 3] > rate) {
            f32 length = floats[offset + 3] - floats[offset];
            f32 t = (rate - floats[offset]) / length;
            return floats[offset + 1] * (t * 2.0f * t * t - t * 3.0f * t + 1.0f)
                + floats[offset + 4] * (t * -2.0f * t * t + t * 3.0f * t)
                + floats[offset + 2] * ((t * t * t - t * 2.0f * t + t) * length)
                + floats[offset + 5] * ((t * t * t - t * t) * length);
        }
    }
    return 0.0f;
}
