void getItemIconLevels(ItemIconLevels* outLevels)
{
    if (outLevels == NULL) return;
    for (s32 i = 0; i < 45; i++) outLevels->mLevels[i] = 0;
    if (sPlayerMgr == NULL) return;
    for (s32 i = 0; i < 45; i++) {
        ItemIconKind kind = getItemIconKind((ItemId)i);
        if (kind != cItemIconKind_None) outLevels->mLevels[safeIndex(kind, 45)] = sPlayerMgr->getItemLevel(i);
    }
}
