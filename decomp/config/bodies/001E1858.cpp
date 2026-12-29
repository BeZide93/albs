GameResourceMgrDisposer::~GameResourceMgrDisposer()
{
    if (this == sGameResourceMgrDisposer) {
        sGameResourceMgrDisposer = NULL;
        sGameResourceMgr->~GameResourceMgr();
        sGameResourceMgr = NULL;
    }
}
