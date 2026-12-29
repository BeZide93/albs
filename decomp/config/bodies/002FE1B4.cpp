sead::ExpHeap* MosaicCapture::start(s32 a1, u8 kind, bool allocates)
{
    sead::Heap* const cUnchanged = (sead::Heap*)1;
    sead::ExpHeap* heap = WorldCapture::start(a1, kind, allocates);
    if (allocates) {
        sead::Heap* textureHeap = mMosaicHeap;
        if (textureHeap == NULL) {
            textureHeap = sGameResourceMgr->getOtherStageHeap();
            if (textureHeap == NULL || textureHeap->getMaxAllocatableSize(4) < 0x40080) textureHeap = sGameResourceMgr->mCurrentHeap;
        }
        sead::Heap* previousHeap = textureHeap != NULL ? sHeapMgr->setCurrentHeap(textureHeap) : cUnchanged;
        for (s32 eye = 0; eye < 2; eye++) {
            CaptureTexture* texture = new CaptureTexture();
            mMosaicTextures[eye] = texture;
            u16* pixels = (u16*)new (NULL, 128) u8[0x40000];
            if (pixels != NULL) {
                texture->mPixels = pixels;
                texture->mWidth = 256;
                texture->mHeight = 512;
            }
        }
        if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    }
    sTaskRender->setWorldHidden(false, true);
    return heap;
}
