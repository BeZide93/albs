s32 sead::BufferedSafeString::append(const sead::SafeString& from, s32 length)
{
    char* to = buffer();
    s32 end = calcLength();
    if (length < 0) length = from.calcLength();
    if (length >= mBufferSize - end) length = mBufferSize - end - 1;
    if (length <= 0) return 0;
    memcpy(to + end, from.cstr(), length);
    to[end + length] = '\0';
    return length;
}
