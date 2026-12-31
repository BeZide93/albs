#include "Sound/SoundLinkSearch.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioPlayerSetupArg.hpp"
#include "Sound/AudioStopperCtr.hpp"
#include "Sound/AudioTaskParts.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/ResourceBuffer.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SystemSLink.hpp"
#include "Sound/UserInstanceSLink.hpp"
#include "Types.hpp"

void xlink::UserInstanceSLink::searchAsset(xlink::LocatorSLink* locator, const char* name)
{
    locator->mAsset = mResource->mResource->searchAsset(name, mCondition0, mCondition1);
    locator->mTrigger = NULL;
}

s32 EffectNameTable::findForSound(const char* name)
{
    s32 entry;
    s32 i = 0;
    if (mNum > 0) {
        for (;;) {
            entry = (s32)((u8*)mEntries + i * 8);
            if (func_0010FBAC((const char*)field<s32>(entry, 0x0), name) == 0) break;
            i++;
            if (mNum <= i) return 0xFFFF;
        }
        return field<s32>(entry, 0x4);
    }
    return 0xFFFF;
}

xlink::ResUserHeaderSLink* xlink::ResourceBuffer::searchSoundUser(const char* name)
{
    s32 user;
    s32 i = 0;
    if (mResourceNum > 0) {
        for (;;) {
            void* resources = mResources[i];
            if (resources && field<u8>(resources, 0x0) == 0x53 && field<u8>(resources, 0x1) == 0x4C && field<u8>(resources, 0x2) == 0x4E && field<u8>(resources, 0x3) == 0x4B && field<s32>(resources, 0x8) == 0x32) {
                s32 userNum = field<s32>(resources, 0xC);
                s32 j = 0;
                s32 nameTable = (s32)((u8*)resources + userNum * 4 + 0x10);
                if (userNum != 0) {
                    for (;;) {
                        user = (s32)((u8*)resources + field<s32>(resources, j * 4 + 0x10));
                        field<s32>(user, 0x1C) = nameTable;
                        if (func_0010FBAC((const char*)(field<s32>(user, 0x8) + nameTable), name) == 0) break;
                        j++;
                        if ((u32)field<s32>(resources, 0xC) <= (u32)j) goto L2D;
                    }
                    return (xlink::ResUserHeaderSLink*)user;
                }
            }
        L2D:;
            i++;
            if (mResourceNum <= i) return NULL;
        }
        return (xlink::ResUserHeaderSLink*)user;
    }
    return NULL;
}

s32 xlink::SystemSLink::findSoundId(const char* name)
{
    sead::AudioPlayer* player = sAudioSystem->mPlayer;
    sead::AudioPlayer* audioPlayer = sead::DynamicCast<sead::AudioPlayer>(player);
    nw::snd::SoundArchive* archive = audioPlayer->mDataMgr->getArchive();
    if (!archive) return -1;
    return ((nw::snd::MemorySoundArchive*)archive)->getItemId(name);
}

bool xlink::LocatorSLink::isFollow()
{
    u8 kind = mKind;
    if (kind != 1) return kind == 2 || kind == 3 ? (s32)((u32)(mTrigger->mFlags & 4) >> 2) : 0;
    s32 isFollow = mAsset->mIsFollow;
    if (isFollow != 0) isFollow = 1;
    return isFollow;
}

// The body that is being checked, for use inside a contact callback.
CollisionBody* getCheckedBody()
{
    return sCheckedBody;
}

s32 CollisionMgr::getCellIndex(sead::Vector3f* position, s32 room)
{
    MapRoom* mapRoom = &sMapMgr->mRooms->mRooms[room];
    s32 cellX = toInt((position->x - (mapRoom->mMinX + mapRoom->mMax.x) * 0.5f + 26.0f) * 0.5f);
    s32 cellZ = toInt((position->z - (mapRoom->mMinZ + mapRoom->mMax.z) * 0.5f + 26.0f) * 0.5f);
    if (cellX <= 0) {
        cellX = 0;
    } else if (cellX >= 0x1A) {
        cellX = 0x19;
    }
    if (cellZ <= 0) {
        cellZ = 0;
    } else if (cellZ >= 0x1A) {
        cellZ = 0x19;
    }
    return cellX + cellZ * 0x1A;
}

bool MapMgr::isRemoved(s32 serial)
{
    s32 stage = mStage;
    StageRemovedFlags* removedFlags = mRemovedFlags;
    s32 removedFlagsNum = mRemovedFlagsNum;
    if ((u32)removedFlagsNum > (u32)stage) removedFlags = &removedFlags[stage];
    s32 flag = removedFlags->mFlags[((u32)serial >> 5)] & lsl(1, serial & 0x1F);
    if (flag != 0) flag = 1;
    return flag;
}

MapRoom* MapMgr::getMapRoom(s32 room)
{
    MapRooms* rooms = mRooms;
    if (rooms) rooms = room < 0 ? NULL : (MapRooms*)&rooms->mRooms[room];
    return (MapRoom*)rooms;
}
