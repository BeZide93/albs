extern void initInputStatics() __asm__("func_005A82A4");

// Settings that nothing but this function was found to use.
struct InputParam {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4[3];
    u8 unk10;
    u8 unk11;
    u8 unk12;
};

// The last eight readings, with the count of the newest one. -1: nothing yet.
struct InputRing {
    s64 mCount;           // 0
    s64 mLastCount;       // 8
    s32 mIndex;           // 10
    u8 unk14[0x4];
    S_003E60D4 mLatest;   // 18
    S_003E60D4 mItems[8]; // 30
};

extern s32 data_00725908;
extern s32 data_0072590C;
extern bool data_00725910;
extern s32 data_00725914[2];
extern s64 data_00725920;
extern s64 data_00725928;
extern s64 data_00725930;
extern s64 data_00725938;
extern s64 data_00725940;
extern TimeoutConstants data_00725948;
extern InputParam data_007A8900[2];
extern InputRing data_007A8D28;
extern nn::os::EventSignaler data_007A8E30;
extern nn::os::EventSignaler data_007A8E44;

static void clear(S_003E60D4* reading)
{
    reading->unk0 = 0;
    reading->unk4 = 0;
    reading->unk8 = 0;
    reading->unkC = 0;
    reading->unkD = 0;
    reading->unk10 = 0;
    reading->unk12 = 0;
    reading->unk14 = 0;
    reading->unk16 = 0;
}

void initInputStatics()
{
    data_00725948.mInfiniteLow = -1;
    data_00725948.mInfiniteHigh = -1;
    data_00725948.mZeroLow = 0;
    data_00725948.mZeroHigh = 0;

    InputParam& param = data_007A8900[0];
    param.unk0 = 0x87;
    param.unk1 = 8;
    param.unk2 = 10;
    param.unk3 = 2;
    param.unk4[0] = 10;
    param.unk4[1] = 14;
    param.unk4[2] = 4;
    param.unk10 = 4;
    param.unk11 = 100;
    param.unk12 = 10;
    data_007A8900[1] = param;

    data_0072590C = 0;
    data_00725910 = true;

    InputRing& ring = data_007A8D28;
    ring.mCount = 0;
    ring.mLastCount = 0;
    ring.mIndex = 0;
    __atomic_store_n(&ring.mCount, -1, __ATOMIC_RELAXED);
    __atomic_store_n(&ring.mLastCount, -1, __ATOMIC_RELAXED);
    __atomic_store_n(&ring.mIndex, -1, __ATOMIC_RELAXED);
    clear(&ring.mLatest);
    __aeabi_vec_ctor_nocookie_nodtor(ring.mItems, (void*)&func_003E60D4, sizeof(S_003E60D4), 8);

    new (&data_007A8E30) nn::os::EventSignaler();
    new (&data_007A8E44) nn::os::EventSignaler();
    data_00725914[0] = 0;
    data_00725914[1] = 0;

    // Times in nanoseconds.
    data_00725920 = 1000000000;
    data_00725928 = 20000000;
    data_00725930 = 450000000;
    data_00725938 = 2000000000;
    data_00725940 = 100000000;

    // The slope of a line at 60 degrees, with 8 binary digits behind the point.
    f32 sin;
    f32 cos;
    nn::math::SinCosFIdx(&sin, &cos, 42.666668f);
    data_00725908 = (s32)(sin / cos * 256.0f);
}
