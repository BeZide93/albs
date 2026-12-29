#include "System/StaticArrays1.hpp"

#include "Actor/Enemy/EnemyBubble.hpp"
#include "Actor/Enemy/EnemyGueldMan.hpp"
#include "Actor/Enemy/EnemyHinoxChargeParts.hpp"
#include "Actor/Enemy/EnemyOctorok.hpp"
#include "Actor/Enemy/EnemySoldierBombParts.hpp"
#include "Actor/Enemy/EnemyZoraBase.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFairyBigRupee.hpp"
#include "Actor/Npc/NpcMountaineer.hpp"
#include "Actor/Object/MapleBase.hpp"
#include "Actor/Object/MojCurtain.hpp"
#include "Actor/Object/MojTombBase.hpp"
#include "Actor/Object/MojWaterExit.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Minigame/MiniGameRSMgr.hpp"
#include "Raw.hpp"
#include "Scene/TaskStaffrollStates.hpp"
#include "System/DivideByZero.hpp"
#include "System/RuntimeDivide.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersAreaCameraOffset.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "System/StaticInitializersResourceMgr.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/StaticInitializersShadowLinkStateSandRod.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

void func_004371D0();
void func_004C18C0();
void func_00688D9C();

void func_001164F4(const char* a0, s32 a1)
{
    if ((u32)a1 < 4) {
        s32 v = (u32)a1 >> 1 & 1;
        if (v != 0) {
            *((char*)a0) = 0;
            ((char*)a0)[1] = 0;
            a0 = &a0[2];
        }
        if (a1 << 0x1F < 0) *((char*)a0) = 0;
        return;
    }
    s32 v2 = (s32)a0 & 3;
    if (v2 == 0) {
        _memset_w((void*)a0, a1, 0);
        return;
    }
    if (4 - v2 != 2) {
        *((char*)a0) = 0;
        a0 = &a0[1];
    }
    if (4 - v2 >= 2) {
        *((char*)a0) = 0;
        a0 = &a0[2];
    }
    _memset_w((void*)a0, a1 - (4 - v2), 0);
}

void func_00116534()
{
    func_00110388();
}

// The compiler makes one such function for each static array with a destructor; the static initializer registers it for the end of the program.
void destroyObjDemonBlueModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjDemonBlueModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyBubbleMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyBubbleMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyGueldManAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyGueldManAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroyEnemyHinoxChargeAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyHinoxChargeAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroyShadowModelNames()
{
    __aeabi_vec_dtor((void*)sShadowModelNames, (void*)&func_00688D9C, 8, 8);
}

void destroyMojJewelRockCandleMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojJewelRockCandleMaterialAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyNpcFairyBigRupeeExtraAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcFairyBigRupeeExtraAnimNames, (void*)&func_004BCBA0, 8, 2);
}

void destroyGiriGiriResultTAnimNames()
{
    __aeabi_vec_dtor((void*)sGiriGiriResultTAnimNames, (void*)&func_00688D9C, 8, 6);
}

void destroyObjPictureZeldaModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPictureZeldaModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyGueldManMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyGueldManMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyHinoxChargeMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyHinoxChargeMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjPictureSahasPupilModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPictureSahasPupilModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyGiiboAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyGiiboAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyNpcMountaineerArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcMountaineerArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyStaffRollCharacters()
{
    __aeabi_vec_dtor((void*)sStaffrollStages, (void*)&func_004371D0, 0x24, 0xC);
}

void destroyObjKinSta10ModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjKinSta10ModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyKuLandAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyKuLandAnimNames, (void*)&func_00688D9C, 8, 8);
}

void destroyMojCurtainAnimNames()
{
    __aeabi_vec_dtor((void*)sMojCurtainAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyMojTelephoneArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojTelephoneArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcMountaineerAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcMountaineerAnimTable, (void*)&func_004C18C0, 0xC, 0xB);
}

void destroyObjGtEvBottleMessageModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGtEvBottleMessageModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyOctorokAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyOctorokAnimNames, (void*)&func_00688D9C, 8, 9);
}

void destroyItemNames1()
{
    __aeabi_vec_dtor((void*)sItemNames1, (void*)&func_00688D9C, 8, 32);
}

void destroyItemNames2()
{
    __aeabi_vec_dtor((void*)sItemNames2, (void*)&func_00688D9C, 8, 32);
}

void destroyMojCurtainMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojCurtainMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojTelephoneAnimNames()
{
    __aeabi_vec_dtor((void*)sMojTelephoneAnimNames, (void*)&func_00688D9C, 8, 5);
}

void destroyMiniGameRSMgrArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSMgrArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcMountaineerExtraAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcMountaineerExtraAnimNames, (void*)&func_004BCBA0, 8, 4);
}

void destroyObjMedusaModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjMedusaModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyOmugaiAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyOmugaiAnimNames, (void*)&func_00688D9C, 8, 16);
}

void destroyMojTelephoneMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojTelephoneMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMiniGameRSMgrAnimNames()
{
    __aeabi_vec_dtor((void*)sMiniGameRSMgrAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyNpcMountaineerLeftHandJointNames()
{
    __aeabi_vec_dtor((void*)sNpcMountaineerLeftHandJointNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjMapleArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sObjMapleArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjGtEvSwordAModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjGtEvSwordAModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyRupeeLikeAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyRupeeLikeAnimNames, (void*)&func_00688D9C, 8, 0xB);
}

void destroyItemNames3()
{
    __aeabi_vec_dtor((void*)sItemNames3, (void*)&func_00688D9C, 8, 32);
}

void destroyMojBoardFallAnimNames()
{
    __aeabi_vec_dtor((void*)sMojBoardFallAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcMountaineerRightHandJointNames()
{
    __aeabi_vec_dtor((void*)sNpcMountaineerRightHandJointNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjMapleAnimNames()
{
    __aeabi_vec_dtor((void*)sObjMapleAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjScarecrowAnimNames()
{
    __aeabi_vec_dtor((void*)sObjScarecrowAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyObjTurtleTurnModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjTurtleTurnModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyZoraAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyZoraAnimNames, (void*)&func_00688D9C, 8, 0xB);
}

void destroyObjMapleBroomAnimNames()
{
    __aeabi_vec_dtor((void*)sObjMapleBroomAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyObjTurtleWallModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjTurtleWallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorChurchArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sMojDoorChurchArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyObjOmugaiShellAnimNames()
{
    __aeabi_vec_dtor((void*)sObjOmugaiShellAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyArrowPaneNames1()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames1, (void*)&func_00688D9C, 8, 4);
}

void destroyObjTurtleBulliedModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjTurtleBulliedModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojDoorChurchAnimNames()
{
    __aeabi_vec_dtor((void*)sMojDoorChurchAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojTombAnimNames()
{
    __aeabi_vec_dtor((void*)sMojTombAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojWaterExitAnimNames()
{
    __aeabi_vec_dtor((void*)sMojWaterExitAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojPushPullLowralStatueModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojPushPullLowralStatueModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjFlatLightArrowModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjFlatLightArrowModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyGapuraAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyGapuraAnimNames, (void*)&func_00688D9C, 8, 0x13);
}

void destroyEnemySoldierBombAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemySoldierBombAnimNames, (void*)&func_00688D9C, 8, 0xC);
}

void destroyObjPouchModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjPouchModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyAreaDropArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sAreaDropArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}
