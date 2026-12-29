#include "Cutscene/DemoMgrRead5.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/DisposerBase.hpp"
#include "Raw.hpp"
#include "Resource/ArchiveResource.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/SharcArchiveRes.hpp"
#include "Resource/sead__ArchiveRes.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

ArchiveResource::ArchiveResource()
    : DisposerBase(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mLevel = 7;
    mKind = 0xFF;
    mFileDevice.mListNode.mPrev = NULL;
    mFileDevice.mListNode.mNext = NULL;
    mFileDevice.mSelf = &mFileDevice;
    mFileDevice.mList = NULL;
    mFileDevice.mDriveName.mBufferSize = 32;
    mFileDevice.mDriveName.mStringTop = &mFileDevice.mDriveName.mBuffer[0];
    mFileDevice.mDriveName.mBuffer[31] = 0;
    *((char*)mFileDevice.mDriveName.mStringTop) = 0;
    field<s32>(this, 0x104) = (s32)data_006F5BF8;
    mFileDevice.mIsPermitted = true;
    const char* stringTop = mFileDevice.mDriveName.mStringTop;
    s32 nameLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("arc"))->calcLength();
    s32 bufferSize = mFileDevice.mDriveName.mBufferSize;
    if (bufferSize <= nameLength) nameLength = bufferSize - 1;
    memcpy((void*)stringTop, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("arc"))->cstr(), nameLength);
    ((char*)stringTop)[nameLength] = 0;
    mFileDevice.mArchive = (sead::ArchiveRes*)&((sead::SharcArchiveRes&)*this);
}

ArchiveResource::~ArchiveResource()
{
    s32 kind = (s8)mKind;
    if (kind >= 0) {
        GameResourceMgr* sGameResourceMgr2 = sGameResourceMgr;
        if (sGameResourceMgr2->mArchives[kind] == this) sGameResourceMgr2->mArchives[kind] = NULL;
    }
}
