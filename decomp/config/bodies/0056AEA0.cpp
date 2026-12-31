static const nw::snd::internal::BlockReference* findBlock(const nw::snd::internal::BlockReference* blocks, s32 num, u32 type)
{
    for (s32 i = 0; i < num; i++) {
        if (blocks[i].mType == type) return &blocks[i];
    }
    return NULL;
}

s32 nw::snd::internal::SoundArchiveFileReader::getStringBlockOffset()
{
    return findBlock(mBlocks, 3, 0x2000)->mOffset;
}
