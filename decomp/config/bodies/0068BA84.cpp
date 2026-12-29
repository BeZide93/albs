void SoundSourceMainSendDelegate::invoke(f32 value)
{
    if (mOwner == NULL) return;
    if (mFunction[0] == 0 && ((mFunction[1] & 1) == 0 || mFunction[1] == 0)) return;
    pcall<void>(mOwner, mFunction, value);
}
