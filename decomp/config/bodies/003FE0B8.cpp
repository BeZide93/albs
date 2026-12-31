bool nw::lyt::ResourceAccessor::loadTexture(nw::lyt::TextureInfo* texture, const char* name)
{
    s32 size = 0;
    void* data = getResource('timg', name, &size);
    return data != NULL && size != 0 && texture->load(data, size);
}
