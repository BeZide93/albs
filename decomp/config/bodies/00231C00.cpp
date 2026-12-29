void WorldCapture::convertTextures(CaptureTexture** textures)
{
    const u32 heapSize = mHeap->getSize();
    flushDataCache(mHeap->getStartAddress(), heapSize);
    for (s32 eye = 0; eye < 2; eye++) {
        CaptureTexture** ownTextures = &mTextures[eye * 2];
        nngx::clearCmdlist(&mCmdlist);
        nngxAddL2BTransfer(&mCmdlist, (s32)textures[eye]->mPixels, (s32)ownTextures[1]->mPixels, textures[eye]->mWidth, ownTextures[0]->mHeight, 0x8D62, 8);
        nngx::runCmdlist(&mCmdlist);
        nngxWaitCmdlistDone();
        nngxStopCmdlist();
    }
}
