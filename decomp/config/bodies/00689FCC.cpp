f32 curveStep2D(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    s32 pointNum = info->mUsedNum / 2;
    s32 last = pointNum * 2 - 2;
    if (floats[0] >= rate) return floats[1];
    if (floats[last] <= rate) return floats[last + 1];
    for (s32 i = 0; i < pointNum; i++) {
        s32 offset = i * 2;
        if (floats[offset + 2] > rate) return floats[offset + 1];
    }
    return 0.0f;
}
