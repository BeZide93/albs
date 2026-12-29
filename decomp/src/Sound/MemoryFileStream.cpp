#include "Sound/MemoryFileStream.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 nw::snd::internal::MemoryFileStream::read(void* buffer, s32 size)
{
    u32 position = mPosition;
    u8* data = mData;
    s32 readSize = mSize - position;
    if ((u32)readSize >= (u32)size) readSize = size;
    memcpy(buffer, &data[position], readSize);
    return readSize;
}

void nw::snd::internal::MemoryFileStream::seek(s32 offset, s32 origin)
{
    if (origin != 0) {
        if (origin == 1) {
            offset += mPosition;
        } else {
            if (origin != 2) return;
            offset = mSize - offset;
        }
    }
    mPosition = offset;
}

void nw::snd::internal::MemoryFileStream::close()
{
    mData = NULL;
    mSize = 0;
    mPosition = 0;
}

s32 nw::snd::internal::MemoryFileStream::getPosition()
{
    return mPosition;
}

bool nw::snd::internal::MemoryFileStream::canRead()
{
    return true;
}

bool nw::snd::internal::MemoryFileStream::canSeek()
{
    return true;
}

s32 nw::snd::internal::MemoryFileStream::getSize()
{
    return mSize;
}
