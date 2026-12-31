nw::snd::internal::driver::StreamSoundLoader::~StreamSoundLoader()
{
    waitFinalize();
    mLoadTaskPool.destroyImpl((void*)mDataLoadTasks, sizeof(mDataLoadTasks));
}
