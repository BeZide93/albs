// Makes the only task of its class.
template <class T>
static T* createSingletonTaskSync(sead::TaskMgr* taskMgr, const sead::TaskCreateArg& arg)
{
    sead::TaskCreateArg singletonArg(arg);
    void (T::*setInstance)() = &T::setInstance;
    singletonArg.mConstructCallback = *(s32*)&setInstance;
    return sead::DynamicCast<T>(taskMgr->createTaskSync(&singletonArg));
}

void TaskRoot::prepare()
{
    sead::TaskMgr* taskMgr = mTaskMgr;
    AppFramework* framework = sead::DynamicCast<AppFramework>(taskMgr->mFramework);
    sead::Heap* heap = sead::Heap::getCurrent();
    s32 systemTaskArg[3] = { 0, 0, 0 };
    framework->createSystemTasks(this, systemTaskArg);

    sead::TaskClassId classId;
    classId.mType = 2;
    classId.mFactory = (s32)&createTaskAudio;
    sead::SystemMgrTaskArg audioArg(&classId);
    audioArg.mParent = this;
    sSoundMgr->setUpTaskArg(&audioArg);
    createSingletonTaskSync<sead::AudioTask>(mTaskMgr, audioArg);
    sSoundMgr->initialize();

    SceneMgr::createInstance(NULL);
    sSceneMgr->initialize(this, taskMgr, framework);
    sGameResourceMgr->loadArchive(0, "RegionBoot.szs");
    sGameResourceMgr->loadArchive(1, "LanguageBoot.szs");

    classId.mType = 2;
    classId.mFactory = (s32)&createTaskRender;
    sead::TaskCreateArg renderArg(&classId);
    for (s32 i = 0; i < sRootHeapNum; i++) renderArg.mHeapPolicies[i].mIsAdjusted = true;
    renderArg.mHeapPolicies[0].mParent = mHeapArray.mHeaps[0];
    s32 heapIndex = safeIndex(1, sRootHeapNum);
    renderArg.mHeapPolicies[heapIndex].mParent = mHeapArray.mHeaps[heapIndex];
    createSingletonTaskSync<TaskRender>(mTaskMgr, renderArg);

    sead::PrimitiveRenderer::createInstance(NULL);
    sPrimitiveRenderer->prepare(heap, "World/Shader/primitive_renderer_ctr.bsm");
    adjustHeapAll();
    unk10C = 0;
}
