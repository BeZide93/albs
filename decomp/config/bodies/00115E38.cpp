s32 decodeSZS(void* dst, void* src)
{
    const u8* in = (const u8*)src + 0x10; // behind the header
    u8* out = (u8*)dst;
    const s32 size = rev(((const s32*)src)[1]);
    s32 rest = size;
    u32 flags = 0; // one bit for each of the next eight steps, from the highest: whether it is a byte or a copy
    u32 flag = 0;
    do {
        flag >>= 1;
        if (flag == 0) {
            flags = *in++;
            flag = 0x80;
        }
        if ((flags & flag) != 0) {
            *out++ = *in++;
            --rest;
        } else {
            u32 pack = in[0] << 8 | in[1];
            in += 2;
            s32 distance = (pack & 0xFFF) + 1;
            s32 length = pack >> 12;
            if (length == 0) {
                length = *in++ + 0x12;
            } else {
                length += 2;
            }
            rest -= length;
            for (; length != 0; --length, ++out) *out = out[-distance];
        }
    } while (rest != 0);
    return size;
}
