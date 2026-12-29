void NpcShopManMagicCommon::updateNpc()
{
    mStateMachine.execute();
    updateModel();
    updateSubModel(0);
    NpcShopManMagicBase::updateNpc();
}
