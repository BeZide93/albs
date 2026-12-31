void CullingMgr::cullModel(ActorModel* model, s32 index)
{
    ModelCuller* culler = &mBuffers[mBufferIndex].mModels;
    culler->submit(model, index);
    ModelCullingEntry* entry = (u32)culler->mNum > (u32)index ? &culler->mEntries[index] : culler->mEntries;
    if (entry->mIsUsed && entry->mModel && !entry->mIsReleased) {
        (u8&)entry->mIsHidden = entry->mModel->isInFrustum(&entry->mMatrix, &culler->mFrustum) ^ 1;
    }
}
