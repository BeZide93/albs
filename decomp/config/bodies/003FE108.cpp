nw::font::ResFont* nw::lyt::ResourceAccessor::loadFont(const char* name)
{
    s32 size = 0;
    void* data = getResource('font', name, &size);
    if (data == NULL || size == 0) return NULL;

    void* memory = nw::lyt::allocateMemory(sizeof(nw::font::ResFont), 4);
    if (memory == NULL) return NULL;
    nw::font::ResFont* font = new (memory) nw::font::ResFont();
    if (font->setResource(data)) return font;
    font->~ResFont();
    nw::lyt::freeMemory(font);
    return NULL;
}
