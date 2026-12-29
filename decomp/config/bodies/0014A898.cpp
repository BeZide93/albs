SceneMgrDisposer::~SceneMgrDisposer()
{
    if (this == sSceneMgrDisposer) {
        sSceneMgrDisposer = NULL;
        sSceneMgr->~SceneMgr();
        sSceneMgr = NULL;
    }
}
