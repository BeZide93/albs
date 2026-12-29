CollisionMgr::CollisionMgr()
{
    mGlobalLists.mRoom = -1;
    mGlobalLists.unk100[0] = 0;
    mIsCheckStopped = false;
    unkBF4D[0] = 0;
    field<KclResourceFactory*>(&mKclResourceFactory, 0x18) = &mKclResourceFactory;
    field<void*>(&mKclResourceFactory, 0x1C) = NULL;
    initIndexTable();
    createWallTracerWork();
    createShapePolygons();
    sResourceMgr->registerFactory(&mKclResourceFactory, "kcl");
    sKclResourceFactory = &mKclResourceFactory;
    mActiveListsOffset = 0x104;
}
