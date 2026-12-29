#include "System/GameCoinData.hpp"

#include "Heap/Heap.hpp"
#include "Library/Applet.hpp"
#include "Library/ConfigRegion.hpp"
#include "Library/DateTime.hpp"
#include "Library/DateTimeParameters.hpp"
#include "Library/FatalError.hpp"
#include "Library/File/IStream.hpp"
#include "Library/FileBase.hpp"
#include "Library/FileIo.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ServerArchive.hpp"
#include "Library/ThreadSync.hpp"
#include "Library/UnitHeap.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Save/FileOutputStream.hpp"
#include "System/BackgroundThread.hpp"
#include "System/FramebufferState.hpp"
#include "System/GameCoinThread.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "System/Thread.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

extern u8 data_006E314C[];
extern bool sIsGameCoinInitialized;
extern const char* sGameCoinArchiveName;
extern const char16* sGameCoinFilePath;

void GameCoinThread::execute()
{
    nn::pl::initializeGameCoin();
    if (!mIsUseRequested) {
        if ((nn::pl::getGameCoinNum(&mCoinNum) & (s32)0x80000000) < 0) mCoinNum = 0;
        mIsCoinNumRead = true;
    } else {
        nn::pl::useGameCoins(&mCoinNum, mUseNum);
    }
    nn::pl::finalizeGameCoin();
    mIsUseRequested = false;
    mIsAsleep = true;
    mWakeUpEvent.wait();
    mIsSleepRequested = false;
    sSleepMgr->removeBusyThread(this);
}

bool GameCoinThread::start()
{
    mIsUseRequested = false;
    mIsStarted = true;
    return sead::Thread::start();
}

void GameCoinThread::wakeUp()
{
    sSleepMgr->addBusyThread(this);
    mWakeUpEvent.signal();
    mIsAsleep = false;
}

GameCoinThread::GameCoinThread(sead::Heap* heap)
    : BackgroundThread("GameCoin", heap, 0x13, 0x2800, 2, 0)
{
    mIsCoinNumRead = false;
    unk18 = (s32)data_006E314C;
    mIsUseRequested = false;
    mCoinNum = 0;
    mUseNum = 1;
}

GameCoinThread::~GameCoinThread()
{

}

void nn::fs::ExtSaveDataPath::set(u8 mediaType, s32 idLow, s32 idHigh)
{
    unk2 = 0;
    mMediaType = mediaType;
    unk1 = 0;
    mIdLow = idLow;
    mIdHigh = idHigh;
}

s32 nn::fs::mountSharedExtSaveData(const char* archiveName, s32 id)
{
    nn::fs::ExtSaveDataPath path;
    void* archive;
    path.set(0, id, 0);
    s32 result = nn::fs::openSharedExtSaveData(&archive, &path);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 registerResult = nn::fs::registerArchive(archiveName, archive, false, false);
        result = (u32)registerResult >> 0x1F;
        if (result != 0) {
            s32 archiveObject = (s32)archive;
            vcall<void>(archiveObject, 0x30);
            result = registerResult;
        }
    }
    return result;
}

s32 nn::fs::openSharedExtSaveData(void** outArchive, void* path)
{
    s32 closeSession;
    s32 archiveHandle[2];
    s32 session;
    s32 v3;
    session = sFsSession;
    s32 result = nn::fs::cmdOpenArchive(&session, (s32*)archiveHandle, 7, 2, path, 0xC);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 handleLow = archiveHandle[0];
        s32 handleHigh = archiveHandle[1];
        s32 sFsSession2 = sFsSession;
        void* archive = sServerArchiveUnitHeap.allocate();
        if (archive) {
            v3 = (s32)data_006EFB60;
            field<s32>(archive, 0x0) = v3;
            field<s32>(archive, 0x8) = handleLow;
            field<s32>(archive, 0xC) = handleHigh;
            field<s32>(archive, 0x4) = sFsSession2;
        }
        s32 allocResult = (s32)(!archive ? (void*)(s32)0xD8604659 : NULL);
        *outArchive = archive;
        result = (u32)allocResult >> 0x1F;
        if (result != 0) {
            s32 archiveHandle4 = archiveHandle[0];
            s32 archiveHandle5 = archiveHandle[1];
            closeSession = sFsSession;
            nn::fs::cmdCloseArchive(&closeSession, v3, archiveHandle4, archiveHandle5);
            result = allocResult;
        }
    }
    return result;
}

// The result 0xC8A11465 says that there are not enough coins; 0x11464 that the file had to be made anew.
s32 nn::pl::useGameCoins(u16* outCoinNum, s32 num)
{
    s32 stream[7];
    nn::pl::GameCoinData data;
    ((nn::fs::FileStream*)stream)->mFileBase.mFile = 0;
    ((nn::fs::FileStream*)stream)->mFileBase.mPosition[0] = 0;
    ((nn::fs::FileStream*)stream)->mFileBase.mPosition[1] = 0;
    ((nn::fs::FileStream*)stream)->mFileBase.mSize[0] = 0;
    ((nn::fs::FileStream*)stream)->mFileBase.mSize[1] = 0;
    s32 v = data_006EF848;
    ((nn::fs::FileStream*)stream)->unk0 = v;
    field<s32>(((nn::fs::FileStream*)stream), field<s32>(v, -0x30)) = data_006EF868;
    ((nn::fs::FileStream*)stream)->unk4 = data_006EF86C;
    s32 isNew = nn::pl::readGameCoinFile((nn::fs::IStream*)((nn::fs::FileStream*)stream), &data);
    nn::pl::updateGameCoins(&data);
    u16 coinNum = data.mCoinNum;
    if ((u32)num > coinNum) {
        nn::pl::writeGameCoinFile((nn::fs::IStream*)((nn::fs::FileStream*)stream), &data);
        ((nn::fs::FileStream*)stream)->~FileStream();
        return (s32)(s32)0xC8A11465;
    }
    data.mCoinNum = coinNum - num;
    nn::pl::writeGameCoinFile((nn::fs::IStream*)((nn::fs::FileStream*)stream), &data);
    *outCoinNum = data.mCoinNum;
    if (isNew == 0) {
        ((nn::fs::FileStream*)stream)->~FileStream();
        return 0;
    }
    ((nn::fs::FileStream*)stream)->~FileStream();
    return 0x11464;
}

// The steps of each hour from the time on, which counts milliseconds.
void nn::pl::getStepHistory(u16* outSteps, s32 hourNum, s32 timeLow, s32 timeHigh)
{
    s32 result = nn::ptm::getStepHistory(outSteps, hourNum, timeLow, timeHigh);
    if ((s32)((u32)result >> 0x1F) == 0) return;
    nndbgPanic();
}

void nn::pl::finalizeGameCoin()
{
    if (sIsGameCoinInitialized) {
        nn::pl::unmountGameCoinArchive();
        sIsGameCoinInitialized = false;
    }
}

// The result 0x11464 says that the file had to be made anew.
s32 nn::pl::getGameCoinNum(u16* outCoinNum)
{
    s32 stream[7];
    nn::pl::GameCoinData data;
    ((nn::fs::FileStream*)stream)->mFileBase.mFile = 0;
    ((nn::fs::FileStream*)stream)->mFileBase.mPosition[0] = 0;
    ((nn::fs::FileStream*)stream)->mFileBase.mPosition[1] = 0;
    ((nn::fs::FileStream*)stream)->mFileBase.mSize[0] = 0;
    ((nn::fs::FileStream*)stream)->mFileBase.mSize[1] = 0;
    s32 v = data_006EF848;
    ((nn::fs::FileStream*)stream)->unk0 = v;
    field<s32>(((nn::fs::FileStream*)stream), field<s32>(v, -0x30)) = data_006EF868;
    ((nn::fs::FileStream*)stream)->unk4 = data_006EF86C;
    s32 isNew = nn::pl::readGameCoinFile((nn::fs::IStream*)((nn::fs::FileStream*)stream), &data);
    nn::pl::updateGameCoins(&data);
    nn::pl::writeGameCoinFile((nn::fs::IStream*)((nn::fs::FileStream*)stream), &data);
    *outCoinNum = data.mCoinNum;
    if (isNew == 0) {
        ((nn::fs::FileStream*)stream)->~FileStream();
        return 0;
    }
    ((nn::fs::FileStream*)stream)->~FileStream();
    return 0x11464;
}

s32 nn::pl::getTotalStepCount()
{
    s32 stepNum;
    stepNum = 0;
    nn::ptm::getTotalStepCount(&stepNum);
    return stepNum;
}

void nn::pl::initializeGameCoin()
{
    if (!sIsGameCoinInitialized) {
        nn::pl::mountGameCoinArchive();
        nn::pl::createGameCoinFile();
        sIsGameCoinInitialized = true;
    }
}

void nn::pl::mountGameCoinArchive()
{
    s32 result = nn::fs::mountSharedExtSaveData(sGameCoinArchiveName, (s32)(s32)0xF000000B);
    if ((result & (s32)0x80000000) >= 0 || (s32)((u32)result >> 0x1F) == 0) return;
    nn::err::throwFatalErrorAndBreak(result, 0x3CDEF4);
}

void nn::pl::unmountGameCoinArchive()
{
    s32 result = nn::fs::unmount(sGameCoinArchiveName);
    if ((result & (s32)0x80000000) >= 0 || (s32)((u32)result >> 0x1F) == 0) return;
    nn::err::throwFatalErrorAndBreak(result, 0x3CDF28);
}

// Returns whether the file was missing or broken and had to be made anew.
bool nn::pl::openGameCoinFile(nn::fs::FileStream* file)
{
    s32 isNew = 0;
    s32 v2 = isNew;
    for (;;) {
        const char16* sGameCoinFilePath2 = sGameCoinFilePath;
        file->mFileBase.mSize[0] = v2;
        file->mFileBase.mSize[1] = v2;
        file->mFileBase.mPosition[0] = v2;
        file->mFileBase.mPosition[1] = v2;
        s32 result = file->mFileBase.tryOpen(sGameCoinFilePath2, 3);
        if ((result & (s32)0x80000000) >= 0) break;
        s32 module = (u32)(result & 0x3FC00) >> 0xA;
        if (module != 0x11 || (result & 0x3FF) < 0xE6 || (result & 0x3FF) >= 0x154) {
            if (module != 0x11 || (result & 0x3FF) < 0x64 || (result & 0x3FF) > 0xB3) {
                if ((module != 0x11 || (result & 0x3FF) < 0x168 || (result & 0x3FF) > 0x185) && (module != 0x11 || 0x186 > (result & 0x3FF) || (result & 0x3FF) >= 0x190)) {
                    if ((s32)((u32)result >> 0x1F) == 0) continue;
                    nn::err::throwFatalErrorAndBreak(result, 0x3CE098);
                    continue;
                }
                const char16* sGameCoinFilePath3 = sGameCoinFilePath;
                nn::fs::checkInitialized();
                s32 deleteResult = nn::fs::tryDeleteFile(sGameCoinFilePath3);
                if (((s32)((u32)(deleteResult & 0x3FC00) >> 0xA) != 0x11 || (deleteResult & 0x3FF) < 0x64 || (deleteResult & 0x3FF) > 0xB3) && (s32)((u32)deleteResult >> 0x1F) != 0) nn::err::throwFatalErrorAndBreak(deleteResult, 0x3CE080);
            }
            nn::pl::createGameCoinFile();
            isNew = 1;
        } else {
            nn::os::sleepThread(0x989680, 0);
        }
    }
    return isNew;
}

// Goes through the days since the last time and turns the steps of each into coins.
void nn::pl::updateGameCoins(nn::pl::GameCoinData* data)
{
    s32 b10a0[2];
    nn::fnd::DateTimeParameters todayTime;
    nn::fnd::DateTime now;
    nn::fnd::DateTime lastTime;
    s32 today[15];
    nn::fnd::DateTime dateTime;
    s32 v56;
    s32 j;
    s32 v53;
    u16 v54;
    s32 v55;
    s32 v24;
    nn::fnd::DateTime::getNow(&now);
    dateTime = now;
    nn::fnd::DateTime::getParameters(&todayTime, &dateTime);
    copy<3>(today, &todayTime);
    field<u8>(today, 0x8) = 0;
    field<u8>(today, 0x9) = 0;
    field<u8>(today, 0x7) = 0;
    field<u16>(today, 0xA) = 0;
    nn::cec::toTime((s64*)b10a0, (nn::cec::DateTime*)today);
    s32 todayLow = field<s32>(b10a0, 0x0);
    s32 todayHigh = field<s32>(b10a0, 0x4);
    lastTime.set(data->mYear, data->mMonth, data->mDay, 0, 0, 0, 0);
    s32 dayLow = field<s32>(&lastTime, 0x0);
    s32 dayHigh = field<s32>(&lastTime, 0x4);
    s32 stepCount = nn::pl::getTotalStepCount();
    s32 v11 = (s32)((join(todayHigh, 0) + join(~dayHigh, 0) + join(((u32)todayLow >= (u32)dayLow), 0)) >> 32);
    s32 v12 = todayHigh - dayHigh - (((u32)todayLow >= (u32)dayLow) ^ 1);
    s32 lastDayLow = dayLow;
    s32 lastDayHigh = dayHigh;
    if (v12 < 0) {
        if ((todayHigh ^ dayHigh | todayLow ^ dayLow) == 0) goto L39;
    } else {
        s32 totalStepNum = data->mTotalStepNum;
        if ((u32)totalStepNum <= (u32)stepCount) {
            u16 v15 = data->mCoinNum;
            if (v15 < 0x12C) {
                if ((todayLow ^ dayLow | todayHigh ^ dayHigh) == 0) {
                    u16 v16 = data->mTodayCoinNum;
                    if (v16 >= 0xA) {
                        if ((todayHigh ^ dayHigh | todayLow ^ dayLow) != 0) goto L38_1;
                        goto L39;
                    }
                }
                if ((u32)(stepCount - totalStepNum) < 0x64) return;
                for (;;) {
                    if (todayHigh - dayHigh - (((u32)todayLow >= (u32)dayLow) ^ 1) < 0) goto LE2;
                    nn::pl::getStepHistory((u16*)((s32)today + 0xC), 0x18, dayLow, dayHigh);
                    s32 v19 = field<u16>(today, 0xC);
                    u16 v20 = field<u16>(today, 0xE);
                    s32 v21 = (s32)today + 0xC;
                    s32 v22 = 0;
                    s32 i = 0xB;
                    do {
                        u16 v23 = field<u16>(v21, 0x4);
                        v21 += 4;
                        v19 += v20;
                        v20 = field<u16>(v21, 0x2);
                        i--;
                        v24 = i + 1;
                        v22 += v23;
                    } while (v24 != 1);
                    s32 todayCoinNum = 0;
                    s32 daySteps = field<u16>(today, 0x3A) + (v19 + v22);
                    s32 countedSteps = todayCoinNum;
                    if ((lastDayLow ^ dayLow | dayHigh ^ lastDayHigh) == 0) {
                        todayCoinNum = data->mTodayCoinNum;
                        countedSteps = (u16)data->mTodayStepNum;
                    }
                    s32 v27 = -(((u32)daySteps >= (u32)countedSteps) ^ 1);
                    s32 newSteps = -v27 - ((0 >= (u32)(daySteps - countedSteps)) ^ 1) >= 0 ? 0 : daySteps - countedSteps;
                    s32 v29 = (u32)(s32)(((s64)((u64)(u32)0x51EB851F * (u32)newSteps)) >> 32) >> 5;
                    s32 restSteps = newSteps + (v29 * (-0x19) << 2);
                    s32 newCoinNum = (u16)v29;
                    if ((u32)(todayCoinNum + (u16)v29) >= 0xA) {
                        s32 v32 = 0xA - todayCoinNum;
                        if (v32 <= 0) v32 = 0;
                        restSteps = 0;
                        newCoinNum = (u16)v32;
                    }
                    u16 coinNum = data->mCoinNum;
                    s32 v33 = coinNum + newCoinNum;
                    s32 v34 = 0x12C;
                    if ((u32)v33 >= (u32)v34) {
                        s32 v35 = 0x12C - coinNum;
                        v33 = v35;
                        v34 = 0;
                        if (v33 <= v34) v35 = 0;
                        restSteps = 0;
                        newCoinNum = (u16)v35;
                    }
                    if ((dayLow ^ todayLow | dayHigh ^ todayHigh) == 0) {
                        s32 v36 = -(((u32)stepCount >= (u32)restSteps) ^ 1);
                        s32 v38 = -v36 - ((0 >= (u32)(stepCount - restSteps)) ^ 1);
                        s32 v37 = (s32)((join(0, 0) + join(~v36, 0) + join((0 >= (u32)(stepCount - restSteps)), 0)) >> 32);
                        s32 v39 = v38;
                        data->mTodayCoinNum = todayCoinNum + newCoinNum;
                        if (v39 < 0) v38 = stepCount;
                        s32 v40 = -(((u32)daySteps >= (u32)restSteps) ^ 1);
                        data->mTotalStepNum = v39 >= 0 ? 0 : v38 - restSteps;
                        data->mTodayStepNum = -v40 - ((0 >= (u32)(daySteps - restSteps)) ^ 1) >= 0 ? 0 : daySteps - restSteps;
                    }
                    data->mCoinNum += newCoinNum;
                    field<s32>(today, 0xC) = 0;
                    field<s32>(today, 0x10) = 0;
                    s32 v41 = (s32)((s64)((u64)(u32)0x4E94 * (u32)(s32)(s32)0xD7B634DB));
                    s32 v42 = (s32)0x914F0000 * 0 + (0 * (s32)0xD7B634DB + (s32)(((s64)((u64)(u32)(s32)(s32)0x914F0000 * (u32)(s32)(s32)0xD7B634DB)) >> 32));
                    field<s32>(today, 0x14) = v41 + v42;
                    s32 v43 = 0x4E94 * 0 + ((0x4E94 >> 0x1F) * (s32)0xD7B634DB + (s32)(((s64)((u64)(u32)0x4E94 * (u32)(s32)(s32)0xD7B634DB)) >> 32)) + ((u32)(v41 + v42) < (u32)v42);
                    s32 v44 = field<s32>(today, 0xC);
                    s32 v45 = (s32)((s64)((u64)(u32)0x4E94 * (u32)0x431BDE82));
                    s32 v46 = v44 * (s32)0x914F0000 + (0 * 0x431BDE82 + (s32)(((s64)((u64)(u32)(s32)(s32)0x914F0000 * (u32)0x431BDE82)) >> 32)) + field<s32>(today, 0x10) + ((u32)((s32)((s64)((u64)(u32)(s32)(s32)0x914F0000 * (u32)0x431BDE82)) + field<s32>(today, 0x14)) < (u32)field<s32>(today, 0x14));
                    s32 v47 = v44 * 0x4E94 + ((0x4E94 >> 0x1F) * 0x431BDE82 + (s32)(((s64)((u64)(u32)0x4E94 * (u32)0x431BDE82)) >> 32)) + ((v46 >> 0x1F) + (v43 >> 0x1F) + ((u32)(v46 + v43) < (u32)v43)) + ((u32)(v45 + (v46 + v43)) < (u32)(v46 + v43));
                    s32 v48 = (u32)(v45 + (v46 + v43)) >> 0x12 | v47 << 0xE;
                    s32 v49 = v48 + (0x4E94 >> 0x1F);
                    s32 v50 = dayLow;
                    dayLow += v49;
                    dayHigh = dayHigh + ((v47 >> 0x12) + ((u32)(v48 + (0x4E94 >> 0x1F)) < (u32)(0x4E94 >> 0x1F))) + ((u32)(v50 + v49) < (u32)v49);
                }
            }
            if ((todayHigh ^ dayHigh | todayLow ^ dayLow) == 0) goto L39;
        } else if ((todayHigh ^ dayHigh | todayLow ^ dayLow) == 0) {
            goto L39;
        }
    }
L38_1:;
    data->mTodayCoinNum = 0;
L39:;
    data->mTotalStepNum = stepCount;
    nn::pl::getStepHistory((u16*)((s32)today + 0xC), 0x18, todayLow, todayHigh);
    v53 = field<u16>(today, 0xC);
    v54 = field<u16>(today, 0xE);
    v55 = (s32)today + 0xC;
    v56 = 0;
    j = 0xB;
    do {
        u16 v57 = field<u16>(v55, 0x4);
        v55 += 4;
        v53 += v54;
        v54 = field<u16>(v55, 0x2);
        j--;
        v56 += v57;
    } while (j != 0);
    data->mTodayStepNum = v53 + v56 + field<u16>(today, 0x3A);
LE2:;
    u16 coinNum2 = data->mCoinNum;
    data->mYear = field<s32>(today, 0x0);
    data->mMonth = field<u8>(today, 0x4);
    data->mDay = field<u8>(today, 0x5);
    if (coinNum2 > 0x12C) data->mCoinNum = 0x12C;
}

// Returns whether the file had to be made anew.
bool nn::pl::readGameCoinFile(nn::fs::IStream* file, nn::pl::GameCoinData* data)
{
    s32 readSize;
    s32 isNew = nn::pl::openGameCoinFile((nn::fs::FileStream*)file);
    s32 result = file->tryRead(&readSize, data, 0x14);
    if ((result & (s32)0x80000000) < 0) {
        s32 v5 = field<s32>(file, 0x8);
        if ((v5 & ~1) != 0) {
            if ((v5 & 1) != 0) nndbgPanic();
            nn::fs::closeFile((void*)(field<s32>(file, 0x8) & ~1));
            field<s32>(file, 0x8) = 0;
        }
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErrorAndBreak(result, 0x3CE4F0);
    }
    s32 magic = data->mMagic;
    if (magic != 0x4F00) {
        s32 v13 = field<s32>(file, 0x8);
        if ((v13 & ~1) != 0) {
            if ((v13 & 1) != 0) nndbgPanic();
            nn::fs::closeFile((void*)(field<s32>(file, 0x8) & ~1));
            field<s32>(file, 0x8) = 0;
        }
        const char16* sGameCoinFilePath2 = sGameCoinFilePath;
        nn::fs::checkInitialized();
        s32 deleteResult = nn::fs::tryDeleteFile(sGameCoinFilePath2);
        if (((s32)((u32)(deleteResult & 0x3FC00) >> 0xA) != 0x11 || (deleteResult & 0x3FF) < 0x64 || (deleteResult & 0x3FF) > 0xB3) && (s32)((u32)deleteResult >> 0x1F) != 0) nn::err::throwFatalErrorAndBreak(deleteResult, 0x3CE56C);
        nn::pl::createGameCoinFile();
        isNew = 1;
        nn::pl::openGameCoinFile((nn::fs::FileStream*)file);
        s32 secondResult = file->tryRead(&readSize, data, 0x14);
        if ((secondResult & (s32)0x80000000) < 0) {
            s32 v30 = field<s32>(file, 0x8);
            if ((v30 & ~1) != 0) {
                if ((v30 & 1) != 0) nndbgPanic();
                nn::fs::closeFile((void*)(field<s32>(file, 0x8) & ~1));
                field<s32>(file, 0x8) = 0;
            }
            if ((s32)((u32)secondResult >> 0x1F) != 0) nn::err::throwFatalErrorAndBreak(secondResult, 0x3CE5DC);
        }
    }
    return isNew;
}

void nn::pl::writeGameCoinFile(nn::fs::IStream* file, nn::pl::GameCoinData* data)
{
    s32 writtenSize[2];
    s32 seekResult = vcall<s32>(file, 0x8, (s64)0, 0);
    if ((seekResult & (s32)0x80000000) < 0) {
        s32 v3 = field<s32>(file, 0x8);
        if ((v3 & ~1) != 0) {
            if ((v3 & 1) != 0) nndbgPanic();
            nn::fs::closeFile((void*)(field<s32>(file, 0x8) & ~1));
            field<s32>(file, 0x8) = 0;
        }
        if ((s32)((u32)seekResult >> 0x1F) != 0) nn::err::throwFatalErrorAndBreak(seekResult, 0x3CE658);
    }
    s32 writeResult = file->tryWrite((s32*)writtenSize, data, 0x14, true);
    s32 v12 = 1;
    s32 v13 = writeResult & (s32)0x80000000;
    if (v13 < 0) {
        s32 v14 = field<s32>(file, 0x8);
        if ((v14 & ~1) != 0) {
            if ((v14 & 1) != 0) nndbgPanic();
            nn::fs::closeFile((void*)(field<s32>(file, 0x8) & ~1));
            field<s32>(file, 0x8) = 0;
        }
        v12 = (u32)writeResult >> 0x1E & 1;
        v13 = (u32)writeResult >> 0x1F;
        if (v13 != 0) nn::err::throwFatalErrorAndBreak(writeResult, 0x3CE6BC);
    }
    s32 v21 = field<s32>(file, 0x8);
    if ((v21 & ~1) != 0) {
        if ((v21 & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(field<s32>(file, 0x8) & ~1));
        field<s32>(file, 0x8) = 0;
    }
}

void nn::pl::createGameCoinFile()
{
    nn::fnd::DateTime dateTime2;
    nn::fs::FileStream stream;
    nn::cec::DateTime today;
    s32 steps[13];
    nn::fnd::DateTimeParameters& dateTimeParameters = *(nn::fnd::DateTimeParameters*)steps;
    s32* b3c = &steps[12];
    s32 todayTime[2];
    nn::pl::GameCoinData data;
    nn::fnd::DateTime dateTime;
    s32 v2;
    const char16* sGameCoinFilePath2 = sGameCoinFilePath;
    nn::fs::checkInitialized();
    s32 result = nn::fs::tryCreateFile(sGameCoinFilePath2, v2, 0x14, 0);
    if ((result & (s32)0x80000000) < 0) {
        if (((s32)((u32)(result & 0x3FC00) >> 0xA) != 0x11 || (result & 0x3FF) < 0xB4 || (result & 0x3FF) > 0xC7) && (s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErrorAndBreak(result, 0x3CE894);
    } else {
        nn::fnd::DateTime::getNow(&dateTime2);
        dateTime = dateTime2;
        nn::fnd::DateTime::getParameters(&dateTimeParameters, &dateTime);
        copy<3>(&today, &dateTimeParameters);
        today.mMinute = 0;
        today.mSecond = 0;
        today.mHour = 0;
        today.mMilliSecond = 0;
        nn::cec::toTime((s64*)todayTime, &today);
        data.mTotalStepNum = nn::pl::getTotalStepCount();
        s32 todayLow = field<s32>(todayTime, 0x0);
        s32 todayHigh = field<s32>(todayTime, 0x4);
        data.mTodayCoinNum = 0;
        nn::pl::getStepHistory((u16*)&dateTimeParameters.mMonth, 0x18, todayLow, todayHigh);
        s32 v14 = field<u16>(&dateTimeParameters, 0x4);
        u16 v15 = field<u16>(&dateTimeParameters, 0x6);
        s8* p = &dateTimeParameters.mMonth;
        s32 v16 = 0;
        s32 i = 0xB;
        do {
            u16 v17 = field<u16>(p, 0x4);
            p = &p[4];
            v14 += v15;
            v15 = field<u16>(p, 0x2);
            i--;
            v16 += v17;
        } while (i != 0);
        data.mTodayStepNum = v14 + v16 + field<u16>(b3c, 0x2);
        data.mYear = today.mYear;
        data.mMonth = (u8)today.mMonth;
        data.mDay = (u8)today.mDay;
        data.mMagic = 0x4F00;
        data.mCoinNum = 0;
        stream.mFileBase.mFile = 0;
        stream.mFileBase.mPosition[0] = 0;
        stream.mFileBase.mPosition[1] = 0;
        stream.mFileBase.mSize[0] = 0;
        stream.mFileBase.mSize[1] = 0;
        s32 v18 = data_006EF848;
        stream.unk0 = v18;
        field<s32>(&stream, field<s32>(v18, -0x30)) = data_006EF868;
        stream.unk4 = data_006EF86C;
        nn::pl::openGameCoinFile(&stream);
        nn::pl::writeGameCoinFile((nn::fs::IStream*)&stream, &data);
        if ((stream.mFileBase.mFile & ~1) != 0) {
            if ((stream.mFileBase.mFile & 1) != 0) nndbgPanic();
            nn::fs::closeFile((void*)(stream.mFileBase.mFile & ~1));
            stream.mFileBase.mFile = 0;
        }
    }
}

void nn::err::throwFatalErrorAndBreak(s32 result, s32 address)
{
    sFatalErrorInfo.mType = 5;
    sFatalErrorInfo.mRevisionHigh = 0;
    sFatalErrorInfo.mRevisionLow = 0xCACA;
    sFatalErrorInfo.mAddress = address;
    sFatalErrorInfo.mResult = result;
    nn::err::sendFatalError(&sFatalErrorInfo);
    nn::dbg::breakAsPanic();
}

s32 nn::ptm::getStepHistory(u16* outSteps, s32 hourNum, s32 timeLow, s32 timeHigh)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xB00C2;
    field<s32>(tls(), 0x84) = hourNum;
    field<s32>(tls(), 0x88) = timeLow;
    field<s32>(tls(), 0x8C) = timeHigh;
    field<s32>(tls(), 0x94) = (s32)outSteps;
    field<s32>(tls(), 0x90) = 0xC | hourNum << 5;
    s32 result = ::svc<0x32, 0x1>(v2, sPtmSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::ptm::getTotalStepCount(s32* outStepNum)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xC0000;
    s32 result = ::svc<0x32, 0x1>(v2, sPtmSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outStepNum = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}
