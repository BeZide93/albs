#include "Library/SoundArchiveFileStream.hpp"
#include "Sound/CachedFileStream.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 nw::snd::internal::CachedFileStream::read(void* buffer, s32 size)
{
    s32 readSize;
    void* cacheBuffer = mCacheBuffer;
    if (cacheBuffer) {
        u32 cacheSize = mCacheSize;
        if ((s32)cacheSize != 0) {
            s32 cachePosition = mCachePosition;
            if (cachePosition >= 0) {
                s32 position = mPosition;
                if (position >= cachePosition && cachePosition + cacheSize >= (u32)(position + size)) {
                    memcpy(buffer, (u8*)cacheBuffer + position - cachePosition, size);
                    mPosition += size;
                    return size;
                }
            }
            nw::snd::internal::ArchiveFileStream* stream = mStream;
            stream->seek(mPosition, 0);
            mCachePosition = getPosition();
            u32 cacheSize2 = mCacheSize;
            if (cacheSize2 < (u32)size) {
                nw::snd::internal::ArchiveFileStream* stream2 = mStream;
                readSize = stream2->read(buffer, size);
                if (readSize >= 0) {
                    memcpy(mCacheBuffer, buffer, mCacheSize);
                    mPosition += size;
                    return size;
                }
            } else {
                nw::snd::internal::ArchiveFileStream* stream3 = mStream;
                readSize = stream3->read(mCacheBuffer, cacheSize2);
                if (readSize >= 0) {
                    memcpy(buffer, mCacheBuffer, size);
                    mPosition += size;
                    return size;
                }
            }
            mCachePosition = -1;
            return readSize;
        }
    }
    nw::snd::internal::ArchiveFileStream* stream4 = mStream;
    return stream4->read(buffer, size);
}

void nw::snd::internal::CachedFileStream::seek(s32 offset, s32 origin)
{
    s32 position;
    if (!mCacheBuffer || (s32)mCacheSize == 0) {
        nw::snd::internal::ArchiveFileStream* stream = mStream;
        stream->seek(offset, origin);
        return;
    }
    if (origin == 0) {
        mPosition = offset;
    } else {
        if (origin == 1) {
            position = mPosition + offset;
        } else {
            if (origin != 2) return;
            position = getSize() - offset;
        }
        mPosition = position;
    }
}

void nw::snd::internal::CachedFileStream::close()
{
    mStream->close();
}

nw::snd::internal::CachedFileStream::CachedFileStream(nw::snd::internal::ArchiveFileStream* stream)
{
    unkC = 0;
    mStream = stream;
    unk10 = 0;
    mCacheBuffer = NULL;
    mCacheSize = 0;
    mCachePosition = -1;
    mPosition = -1;
    unk4 = 1;
}

s32 nw::snd::internal::CachedFileStream::getPosition()
{
    if (mCacheBuffer && (s32)mCacheSize != 0) return mPosition;
    nw::snd::internal::ArchiveFileStream* stream = mStream;
    return stream->getPosition();
}

bool nw::snd::internal::CachedFileStream::canRead()
{
    nw::snd::internal::ArchiveFileStream* stream = mStream;
    return stream->canRead();
}

bool nw::snd::internal::CachedFileStream::canSeek()
{
    nw::snd::internal::ArchiveFileStream* stream = mStream;
    return stream->canSeek();
}

s32 nw::snd::internal::CachedFileStream::getSize()
{
    nw::snd::internal::ArchiveFileStream* stream = mStream;
    return stream->getSize();
}
