static bool readBlocks(const nw::snd::internal::SoundArchiveLoader* loader, nw::snd::internal::ArchiveFileStream* stream, u8* buffer, s32 size, s32 offset, s32 blockSize)
{
    if (!stream->canSeek() || !stream->canRead()) return false;
    stream->seek(offset, 0);

    if (blockSize == 0) return stream->read(buffer, (size + 31) & ~31) >= 0;

    s32 rest = size;
    while (rest > 0) {
        if (loader->mIsCanceling) return false;
        s32 readSize = stream->read(buffer, ((blockSize > rest ? rest : blockSize) + 31) & ~31);
        if (readSize < 0) return false;
        if (readSize >= rest) break;
        rest -= readSize;
        buffer += readSize;
    }
    return true;
}

s32 nw::snd::internal::SoundArchiveLoader::readFile(u32 fileId, void* buffer, s32 size, s32 offset, s32 loadBlockSize)
{
    mSoundArchive->mFileLock.enter();
    nw::snd::internal::ArchiveFileStream* stream = mSoundArchive->openFileStream(fileId, mStreamArea, sizeof(mStreamArea), NULL, 0, NULL, 1);
    bool isRead = stream && readBlocks(this, stream, (u8*)buffer, size, offset, loadBlockSize);
    mSoundArchive->mFileLock.leave();
    if (stream) stream->close();
    return isRead ? size : -1;
}
