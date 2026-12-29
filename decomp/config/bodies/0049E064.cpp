static sead::TaskMgrThreadDelegate* createPrepareDelegate(sead::TaskMgr* mgr, sead::Heap* heap)
{
    sead::TaskMgrThreadDelegate* delegate = new (heap, 4) sead::TaskMgrThreadDelegate;
    if (delegate == NULL) return NULL;
    delegate->mOwner = mgr;
    (void (sead::TaskMgr::*&)(sead::Thread*, s32))delegate->mFunction = &sead::TaskMgr::prepareTask;
    return delegate;
}

static sead::DelegateThread* createPrepareThread(sead::TaskMgr* mgr, sead::Heap* heap)
{
    enum { cDefaultPriority = 17, cQuitMessage = 0x7FFFFFFF };

    s32 priority = mgr->mInitializeArg.mPriority;
    if (priority == -1) priority = cDefaultPriority;
    return new (heap, 4) sead::DelegateThread("Prepare Thread", (sead::ThreadDelegate*)createPrepareDelegate(mgr, heap), heap, priority, 0, cQuitMessage, mgr->mInitializeArg.mStackSize, 32);
}

// While a context is free, its first word leads to the next free one.
static void allocContexts(sead::TaskCreateContextList* list, s32 num, sead::Heap* heap)
{
    if (num <= 0) return;
    sead::TaskCreateContext* contexts = (sead::TaskCreateContext*)new (heap, 4) u8[num * sizeof(sead::TaskCreateContext)];
    if (contexts == NULL) return;
    list->mFreeHead = contexts;
    for (s32 i = 0; i < num - 1; i++) *(sead::TaskCreateContext**)&contexts[i] = &contexts[i + 1];
    *(sead::TaskCreateContext**)&contexts[num - 1] = NULL;
    list->mWork = contexts;
    list->mMaxNum = num;
}

static sead::TaskCreateContextList* createContextList(s32 num, sead::Heap* heap)
{
    sead::TaskCreateContextList* list = new (heap, 4) sead::TaskCreateContextList();
    if (list == NULL) return NULL;
    allocContexts(list, num, heap);
    return list;
}

void sead::TaskMgr::initialize()
{
    enum { cState_Running = 4 };

    sead::Heap* heap = mHeapArray.mHeaps[mHeapArray.mPrimaryIndex];

    mPrepareThread = createPrepareThread(this, heap);
    mPrepareThread->start();

    sead::HeapArray heaps;
    heaps.mPrimaryIndex = 0;
    heaps.mHeaps[0] = heap;
    for (s32 i = 0; i < 4; i++) heaps.mIsAdjusted[i] = false;
    sead::TaskConstructArg arg;
    arg.mHeapArray = &heaps;
    arg.mTaskMgr = this;
    arg.mParameter = 0;

    mDefaultFader = new (heap, 4) NullFaderTask(&arg);
    mDefaultFader->mName = "NullFader";
    mDefaultFader->mState = cState_Running;

    mCreateContexts = createContextList(mMaxCreateNum, heap);
}
