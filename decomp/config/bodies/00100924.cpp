extern const s32 data_006FD2C0[];
extern const s32 data_006FE5F8[];

void __cpp_initialize__aeabi_()
{
    // Each entry says how far its function is from the entry itself.
    for (const s32* entry = data_006FD2C0; entry != data_006FE5F8; ++entry) ((void (*)())((s32)entry + *entry))();
}
