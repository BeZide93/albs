static const nw::snd::internal::BlockReference* findBlock(const nw::snd::internal::BlockReference* blocks, s32 num, u32 type)
{
    for (s32 i = 0; i < num; i++) {
        if (blocks[i].mType == type) return &blocks[i];
    }
    return NULL;
}

s32 nw::snd::internal::WaveArchiveFileHeader::getFileBlockOffset()
{
    return findBlock(mBlocks, 2, 0x6801)->mOffset;
}
