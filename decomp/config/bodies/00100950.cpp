extern "C" void __aeabi_vec_dtor(void* array, const void* destructor, s32 size, s32 count) __asm__("func_00100950");

void __aeabi_vec_dtor(void* array, const void* destructor, s32 size, s32 count)
{
    if (count == 0) return;
    u8* element = (u8*)array + size * count;
    do {
        element -= size;
        ((void (*)(void*))destructor)(element);
    } while (element != array);
}
