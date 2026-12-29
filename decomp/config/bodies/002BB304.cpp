EnemyShadowLink::~EnemyShadowLink()
{
    sShadowLinkMgr->onShadowLinkDead();
    sSoundMgr->mShadowLink = NULL;
}
