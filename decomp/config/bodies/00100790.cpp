extern s32 mbsinit(const s32* state) __asm__("func_00100790");

s32 mbsinit(const s32* state)
{
    return state == NULL || *state == 0;
}
