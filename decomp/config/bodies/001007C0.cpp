extern u32 mbrtowc(char16* character, const char* text, u32 size, s32* state) __asm__("func_001007C0");
extern "C" s32 func_00301084(char16* character, u8 byte, s32* state);
extern "C" s32* func_003010C4();

u32 mbrtowc(char16* character, const char* text, u32 size, s32* state)
{
    const s32 illegalSequence = 4;
    if (text == NULL) {
        character = NULL;
        text = "";
        size = 1;
    }
    char16 wide;
    for (u32 used = 1; size-- != 0; ++used) {
        s32 result = func_00301084(&wide, *text++, state);
        if (result == -1) {
            *func_003010C4() = illegalSequence;
            return -1;
        }
        if (result == -2) continue;                                          // the character goes on
        if (character != NULL) *character = wide;
        return wide != L'\0' ? used : 0;
    }
    return -2;
}
