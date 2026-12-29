// What a unit does until something else is set: it gives on what the one before it made.
static void resetUnit(nn::gr::CombinerUnit* unit, s32 index)
{
    enum { cSource_Constant = 14, cSource_Previous = 15 };
    static const u16 cRegisters[] = { 0xC0, 0xC8, 0xD0, 0xD8, 0xF0, 0xF8 };

    u8 source = index == 0 ? cSource_Constant : cSource_Previous;
    unit->mRgbFunction = 0;
    unit->mRgbScale = 0;
    unit->mAlphaFunction = 0;
    unit->mAlphaScale = 0;
    unit->unk8[0] = 0;
    unit->unk11[0] = 0;
    for (s32 i = 0; i < 3; ++i) {
        unit->mRgbOperands[i] = 0;
        unit->mRgbSources[i] = source;
        unit->mAlphaOperands[i] = 0;
        unit->mAlphaSources[i] = source;
    }
    for (s32 i = 0; i < 4; ++i) unit->mConstantColor[i] = 0;
    unit->mRegister = cRegisters[index];
}

nn::gr::Combiner::Combiner()
{
    for (s32 i = 0; i < 4; ++i) mBufferColor[i] = 0;
    for (s32 i = 0; i < 6; ++i) resetUnit(&mUnits[i], i);
}
