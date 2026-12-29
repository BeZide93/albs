void* LoadedLayoutAccessor::getResource(u32 type, const char* name, s32* outSize)
{
    for (s32 i = 0; i < mLoadedNum; i++) {
        s32 slot = 0;
        if ((u32)i < (u32)mLoadedNum) {
            slot = mLoadedHead + i;
            if (slot >= mLoadedMax) slot -= mLoadedMax;
        }
        nw::lyt::ArcResourceAccessor* accessor = (nw::lyt::ArcResourceAccessor*)mAccessors[mLoadedIndices[slot]];
        void* resource = accessor->getResource(type, name, outSize);
        if (resource != NULL) return resource;
    }
    return NULL;
}
