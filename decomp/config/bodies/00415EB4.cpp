void nw::snd::internal::driver::StreamSoundLoader::waitFinalize()
{
    mHeaderLoadTask.mFinishedEvent.wait();

    nw::ut::internal::LinkListNode* node = mLoadTasks.mNode.mNext;
    while (node != &mLoadTasks.mNode) {
        nw::snd::internal::driver::StreamDataLoadTask* task = (nw::snd::internal::driver::StreamDataLoadTask*)((u8*)node - 0x48);
        node = node->mNext;
        task->mFinishedEvent.wait();
        mLoadTasks.erase(&task->mLoaderLink);
        if (task) {
            task->~StreamDataLoadTask();
            mLoadTaskPool.freeImpl(task);
        }
    }

    if (mFileStream) {
        mFileStream->close();
        mFileStream = NULL;
    }
}
