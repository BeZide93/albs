GameLayout* GameLayout::buildPartsLayout(const char* name, nw::lyt::PartsBuildDataSet* partsData, nw::lyt::BuildArgSet* args)
{
    nw::ut::BinaryFileHeader* binaryFileHeader = getLayoutResource(name);
    void* p = nw::lyt::allocateMemory(0x34, 4);
    if (p) {
        field<s32>(p, 0x0) = 0;
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0x8) = 0;
        field<s32>(p, 0xC) = 0;
        field<s32>(p, 0x10) = 0;
        field<s32>(p, 0x14) = 0;
        field<s32>(p, 0x18) = 0;
        field<s32>(p, 0x1C) = 0;
        field<s32>(p, 0x20) = 0;
        field<s32>(p, 0x24) = 0;
        field<s32>(p, 0x28) = 0;
        field<s32>(p, 0x2C) = 0;
        field<s32>(p, 0x30) = 0;
        new (p) GameLayout();
    }
    ((GameLayout*)p)->buildImpl(binaryFileHeader, mResourceAccessor, args, partsData);
    return (GameLayout*)p;
}
