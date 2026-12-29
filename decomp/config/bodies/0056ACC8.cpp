static const nw::snd::internal::BlockReference* findBlock(const nw::snd::internal::BlockReference* blocks, s32 num, u32 type)
{
    for (s32 i = 0; i < num; i++) {
        if (blocks[i].mType == type) return &blocks[i];
    }
    return NULL;
}

void* nw::snd::internal::WaveArchiveFileHeader::getInfoBlock()
{
    return (u8*)this + findBlock(mBlocks, 2, 0x6800)->mOffset;
}
