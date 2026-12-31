NpcShopManMagicBase::NpcShopManMagicBase(ActorParam* param, ShopKind shopKind)
    : NpcShopManMagicStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})),
      mGoodsTalker(this),
      mGoodsId(0),
      mRentalPrice(0),
      mPrice(0),
      mGoods((MagicShopGoods)0xFF),
      mTalksAboutGoods(false),
      mShopKind(shopKind),
      mShopEventState(cShopEventState_None),
      mIsTutorialClosed(false)
{
    mGoodsTalker.mRentalPrice = 0;
    mGoodsTalker.mPrice = 0;
    mGoodsTalker.mItem = 0;
    mGoodsTalker.mShopKind = cShopKind_Rental;
    mGoodsTalker.mIsSale = false;
    mGoodsTalker.mIsBuying = false;
    mGoodsPosition.x = 0.0f;
    mGoodsPosition.y = 0.0f;
    mGoodsPosition.z = 0.0f;
    mNpcFlags |= 0x20;
}
