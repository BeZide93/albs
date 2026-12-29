namespace {

void widen(char16* out, const char* text)
{
    s32 state[2] = {0, 0};
    mbsinit(state);
    for (;;) {
        u32 length = mbrlen(text, 0x105, state);
        if (length == 0 || mbrtowc(out, text, length, state) == 0) break;
        out++;
        text += length;
    }
    *out = 0;
}

struct InputStream : public nn::fs::FileInputStream {
    InputStream()
    {
        mFileBase.mFile = 0;
        clearPosition();
    }

    ~InputStream() { close(); }

    void clearPosition()
    {
        mFileBase.mPosition[0] = 0;
        mFileBase.mPosition[1] = 0;
        mFileBase.mSize[0] = 0;
        mFileBase.mSize[1] = 0;
    }

    bool open(const sead::SafeString& path)
    {
        char16 widePath[262];
        widen(widePath, path.cstr());
        clearPosition();
        return mFileBase.tryOpen(widePath, 1) >= 0;
    }

    void close()
    {
        if ((mFileBase.mFile & ~1) == 0) return;
        if ((mFileBase.mFile & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(mFileBase.mFile & ~1));
        mFileBase.mFile = 0;
    }
};

// Whether it was right.
bool updateChecksum(s32* checksum, const void* data, s32 size)
{
    s32 saved = *checksum;
    *checksum = calcCrc32(data, size);
    return *checksum == saved;
}

} // namespace

void SaveThread::load()
{
    SaveMgr* saveMgr = sSaveMgr;
    SaveData& data = saveMgr->mSaveData;
    InputStream stream;
    sead::FixedSafeString<48> path;
    path.format("%s/%s", sSaveArchiveName, sSaveCommonFileName);
    if (!stream.open(path)) {
        mRequest = cSaveRequest_Create;
        return;
    }

    // The file is shorter than that.
    s32 commonSize = 0;
    if (stream.mFileBase.tryRead(&commonSize, &data.mVersion, sizeof(SaveFile)) < 0) {
        mRequest = cSaveRequest_Create;
        return;
    }
    stream.close();
    if (!updateChecksum(&data.mCommonChecksum, &data.mVersion, 0x1FC) || data.mVersion != 4) {
        mRequest = cSaveRequest_Create;
        return;
    }

    for (u32 i = 0; i < 3; i++) {
        path.format("%s/Save_%d.bin", sSaveArchiveName, i);
        if (!stream.open(path)) {
            mRequest = cSaveRequest_Create;
            return;
        }

        SaveFile* file = &data.mFiles[i];
        s32 size = 0;
        stream.mFileBase.tryRead(&size, file, sizeof(SaveFile));
        stream.close();
        if (size != sizeof(SaveFile)) {
            mRequest = cSaveRequest_Create;
            return;
        }

        bool isValid = updateChecksum(&file->mChecksum, file, 0xDFC);
        if (isValid) {
            ShadowLinkListSaveData* shadowLinks = &file->mShadowLinkList;
            if (!updateChecksum(&shadowLinks->mChecksum, shadowLinks, 0x5FC)) shadowLinks->reset();
            if (!updateChecksum(&file->mLastBlockChecksum, file->unk1400, sizeof(file->unk1400))) {
                memset(file->unk1400, 0, sizeof(file->unk1400) + sizeof(file->mLastBlockChecksum));
                file->mLastBlockChecksum = calcCrc32(file->unk1400, sizeof(file->unk1400));
            }
        }
        if (!isValid) {
            mRequest = cSaveRequest_Create;
            return;
        }
        data.mFileFlags[i].mBits |= 8;
    }

    saveMgr->mState = cSaveState_Loaded;
    mRequest = cSaveRequest_None;
    sSleepMgr->removeBusyThread(this);
    mIsSleepRequested = true;
}
