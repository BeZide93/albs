StageMgrDisposer::~StageMgrDisposer()
{
    if (this == sStageMgrDisposer) {
        sStageMgrDisposer = NULL;
        sStageMgr->~StageMgr();
        sStageMgr = NULL;
    }
}
