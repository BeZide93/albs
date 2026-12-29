SceneEnvMgr::SceneEnvMgr()
    : mAreaEnvNum(0),
      mAreaEnvNumMax(10),
      mAreaEnvs(mAreaEnvBuffer),
      mSwitchedEnvNum(0),
      mSwitchedEnvNumMax(10),
      mSwitchedEnvs(mSwitchedEnvBuffer),
      mByaml(NULL),
      mAreaEnvIndex(-1),
      mChangeFrameNum(1),
      mOrderNum(0),
      mOrderNumMax(10),
      mOrder(mOrderBuffer),
      mDarkEnv(NULL)
{
    mScopeEnvs[0] = new SceneEnv();
    mScopeEnvs[1] = new SceneEnv();
    mScopeEnvs[2] = new StageSceneEnv;
    for (s32 i = 0; i < 3; i++) mActiveEnvs[i] = NULL;
    FilterMgr::createInstance(NULL);
    loadCommon();
}
