namespace {

// Pointers to objects, and the memory that these come from.
template <class T, s32 N>
struct FixedObjectArray : public sead::PtrArray<T> {
    T* mFreePlaces; // each says where the next one is
    T* mMemory;
    u8 mPlaces[N * sizeof(T)];
    T* mPtrPlaces[N];

    T* init()
    {
        this->mPtrNum = 0;
        this->mPtrNumMax = 0;
        this->mPtrs = NULL;

        T* places = (T*)mPlaces;
        for (s32 i = 0; i < N - 1; i++) *(T**)&places[i] = &places[i + 1];
        *(T**)&places[N - 1] = NULL;
        mFreePlaces = places;
        mMemory = places;
        this->setBuffer(N, mPtrPlaces);
        return mFreePlaces;
    }
};

void copyProjection(sead::PerspectiveProjection* to, sead::PerspectiveProjection* from)
{
    to->mIsDirty = from->mIsDirty;
    to->mIsDeviceDirty = from->mIsDeviceDirty;
    copyMatrix(&to->mMatrix, &from->mMatrix);
    copyMatrix(&to->mDeviceMatrix, &from->mDeviceMatrix);
    to->mDevicePosture = from->mDevicePosture;
    to->mDeviceZScale = from->mDeviceZScale;
    to->mDeviceZOffset = from->mDeviceZOffset;
    to->mNear = from->mNear;
    to->mFar = from->mFar;
    to->mAngle = from->mAngle;
    to->mFovySin = from->mFovySin;
    to->mFovyCos = from->mFovyCos;
    to->mFovyTan = from->mFovyTan;
    to->mAspect = from->mAspect;
    to->mOffset = from->mOffset;
}

} // namespace

FogMgr::FogMgr() : mEnvironment(NULL), mFreeFogs(((FixedObjectArray<Fog, 10>&)mFogs).init()), mLastLoaded(NULL), unk714(false)
{
    sead::PerspectiveProjection projection(0.2f, 5000.0f, 0.34906584f, 1.6666666f);
    copyProjection(&mProjection, &projection);
}
