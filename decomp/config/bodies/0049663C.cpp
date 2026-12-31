s32 allocateGraphicsMemory(GxMemoryArea area, GxMemoryUse use, s32 id, s32 size)
{
    return sGraphicsMemoryMgr->allocate(area, use, id, size);
}
