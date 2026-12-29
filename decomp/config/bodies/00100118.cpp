void* __aeabi_vec_ctor_nocookie_nodtor(void* array, const void* constructor, s32 size, s32 count)
{
    if (constructor != NULL) {
        for (u8* element = (u8*)array; count-- != 0; element += size) ((void (*)(void*))constructor)(element);
    }
    return array;
}
