#include "System/StaticArrays12.hpp"

#include "Actor/Boss/LineXZ.hpp"
#include "Net/ShadowLinkRoom.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrPushHeaps.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersAreaPlayerStateCheck.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"

void func_00688D9C();

void destroyEnemyFireGimosModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyFireGimosModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyMediumFlatAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyMediumFlatAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjFirePillarModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjFirePillarModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyActorNames()
{
    __aeabi_vec_dtor((void*)sActorNames, (void*)&func_00688D9C, 8, 0x280);
}

void destroyReactionDamageAttrNames()
{
    __aeabi_vec_dtor((void*)sReactionDamageAttrNames, (void*)&func_00688D9C, 8, 5);
}

void destroySceneEnvNames()
{
    __aeabi_vec_dtor((void*)sSceneEnvNames, (void*)&func_00688D9C, 8, 64);
}

void destroyCrossBoardHints()
{
    __aeabi_vec_dtor((void*)sShadowLinkRooms, (void*)&destroyShadowLinkRoom, 16, 0x1D);
}

void destroyArrowPaneNames28()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames28, (void*)&func_00688D9C, 8, 4);
}

void destroyResourceHeapNames()
{
    __aeabi_vec_dtor((void*)sResourceHeapNames, (void*)&func_00688D9C, 8, 4);
}

void destroyEnemyGueldManModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyGueldManModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyBuzzBlobModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyBuzzBlobModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyLeeverModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyLeeverModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyIronBallModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyIronBallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyStalModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyStalModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyStalfosModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyStalfosModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyTektightModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyTektightModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyPametModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyPametModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyRopaModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyRopaModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyRopeModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyRopeModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjTornadeModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjTornadeModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyPawnModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyPawnModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyCrowlyModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyCrowlyModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyKyuneModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyKyuneModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyTailModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyTailModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyUraTailModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyUraTailModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyDegTailModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyDegTailModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyDegTail2ModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyDegTail2ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyEyegoreModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyEyegoreModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyBlueEyegoreModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyBlueEyegoreModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyRedEyegoreModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyRedEyegoreModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjIceBlockModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjIceBlockModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyAreaEventTalkEpilogueArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sAreaEventTalkEpilogueArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyItemNames16()
{
    __aeabi_vec_dtor((void*)sItemNames16, (void*)&func_00688D9C, 8, 32);
}

void destroyEnemySoldierGreenModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemySoldierGreenModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySoldierBlueModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemySoldierBlueModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySoldierDaggerModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemySoldierDaggerModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySoldierGreenSpearModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemySoldierGreenSpearModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySoldierRedSpearModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemySoldierRedSpearModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyShooterArrowModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyShooterArrowModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyShooterSpearModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyShooterSpearModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyMoriblinSwordModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyMoriblinSwordModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyMoriblinSpearModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyMoriblinSpearModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyMoriblinShooterSpearModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyMoriblinShooterSpearModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjGrassLiftModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGrassLiftModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyTarosBlueModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyTarosBlueModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyTarosRedModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyTarosRedModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySoldierGreatModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemySoldierGreatModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyShooterGreatModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyShooterGreatModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyGoozeModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyGoozeModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyKnuckleMasterModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyKnuckleMasterModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyEnemyDeadRockModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyDeadRockModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySalamanderModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemySalamanderModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyBiriModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyBiriModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyBariModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyBariModelFileNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjGrassLiftDarkModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGrassLiftDarkModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames17()
{
    __aeabi_vec_dtor((void*)sItemNames17, (void*)&func_00688D9C, 8, 32);
}

void destroyItemNames18()
{
    __aeabi_vec_dtor((void*)sItemNames18, (void*)&func_00688D9C, 8, 32);
}

void destroyTagEventTalkArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sTagEventTalkArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyEnemyKatabiriModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyKatabiriModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyKatabariModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyKatabariModelFileNames, (void*)&func_00688D9C, 8, 2);
}
