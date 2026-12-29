extern "C" const u8** func_00300E2C();

s32 tolower(s32 character)
{
    const u8 upper = 0x10;
    return ((*func_00300E2C())[character] & upper) != 0 ? character + ('a' - 'A') : character;
}
