#include "System/StaticArrays5.hpp"

#include "Actor/ActorFactories2.hpp"
#include "Actor/Object/MojBeamos.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Math/Vector.hpp"
#include "Menu/SelectButtonBase.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersAreaPlayerStateCheck.hpp"
#include "System/StaticInitializersCameraShake.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "System/StaticInitializersResourceMgr.hpp"

void func_004C18C0();
void func_00688D9C();

void destroyObjBombItemNames()
{
    __aeabi_vec_dtor((void*)sObjBombItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroySellKimoTAnimNames()
{
    __aeabi_vec_dtor((void*)sSellKimoTAnimNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojSwitchStepModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchStepModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojBeamosMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojBeamosMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroySellKimoTPartsNames()
{
    __aeabi_vec_dtor((void*)sSellKimoTPartsNames, (void*)&func_00688D9C, 8, 3);
}

void destroyMojSwitchCandleModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchCandleModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroySellKimoTShoulderButtonNames()
{
    __aeabi_vec_dtor((void*)sSellKimoTShoulderButtonNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojSwitchSunlightModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojSwitchSunlightModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcBirdLiftArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcBirdLiftArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyGameOverTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sGameOverTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroySellKimoTTextPaneNames()
{
    __aeabi_vec_dtor((void*)sSellKimoTTextPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojCandleFloorModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCandleFloorModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcBirdLiftAnimNames()
{
    __aeabi_vec_dtor((void*)sNpcBirdLiftAnimNames, (void*)&func_00688D9C, 8, 0xE);
}

void destroyEnemyLikeLikeModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyLikeLikeModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojCandleFloorHyruleModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCandleFloorHyruleModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyPauseTArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sPauseTArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojCandleWallModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCandleWallModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyPauseTFirstButtonNames()
{
    __aeabi_vec_dtor((void*)sPauseTFirstButtonNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojCandleWallDokuroModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCandleWallDokuroModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyArrowPaneNames12()
{
    __aeabi_vec_dtor((void*)sArrowPaneNames12, (void*)&func_00688D9C, 8, 4);
}

void destroyPauseTSecondButtonNames()
{
    __aeabi_vec_dtor((void*)sPauseTSecondButtonNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojCandleWallWindModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCandleWallWindModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyBeeItemNames()
{
    __aeabi_vec_dtor((void*)sEnemyBeeItemNames, (void*)&func_00688D9C, 8, 32);
}

void destroyMojCandleWallWindOutSideModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCandleWallWindOutSideModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyBeeAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyBeeAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojNeedleRollerModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojNeedleRollerModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyBeeMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemyBeeMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyNpcStandardDefaultArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sNpcStandardDefaultArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyNpcStandardWalkAnimTable()
{
    __aeabi_vec_dtor((void*)sNpcStandardWalkAnimTable, (void*)&func_004C18C0, 0xC, 4);
}

void destroyMojTreasureBoxLModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojTreasureBoxLModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojTreasureBoxSModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojTreasureBoxSModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojCrossBoardModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojCrossBoardModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojBoardHookModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojBoardHookModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemyRupeeLikeModelFileNames()
{
    __aeabi_vec_dtor((void*)sEnemyRupeeLikeModelFileNames, (void*)&func_00688D9C, 8, 3);
}

void destroyObjFirePillarModelNames()
{
    __aeabi_vec_dtor((void*)sObjFirePillarModelNames, (void*)&func_00688D9C, 8, 3);
}

void destroyTagItemEventArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sTagItemEventArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyStadiumBArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sStadiumBArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyScreenBArrowPaneNames()
{
    __aeabi_vec_dtor((void*)sScreenBArrowPaneNames, (void*)&func_00688D9C, 8, 4);
}

void destroyMojIcePillarModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojIcePillarModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyFlatLinkModelPaths()
{
    __aeabi_vec_dtor((void*)sFlatLinkModelPaths, (void*)&func_00688D9C, 8, 4);
}

void destroyMojTombNormalModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojTombNormalModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojTombBoneAModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojTombBoneAModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojTombStairsModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojTombStairsModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojFanSModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojFanSModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojFanLModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojFanLModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojOutFanSModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojOutFanSModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySandBossAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemySandBossAnimNames, (void*)&func_00688D9C, 8, 0x1C);
}

void destroyMojJumpStandAnimNames()
{
    __aeabi_vec_dtor((void*)sMojJumpStandAnimNames, (void*)&func_00688D9C, 8, 3);
}

void destroyMojOutFanLModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojOutFanLModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyEnemySandBossMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sEnemySandBossMaterialAnimNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojJumpStandMaterialAnimNames()
{
    __aeabi_vec_dtor((void*)sMojJumpStandMaterialAnimNames, (void*)&func_00688D9C, 8, 2);
}

void destroyMojWindSModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWindSModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyMojWaterFlowModelFileNames()
{
    __aeabi_vec_dtor((void*)sMojWaterFlowModelFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyObjMapleModelFileNames()
{
    __aeabi_vec_dtor((void*)sObjMapleModelFileNames, (void*)&func_00688D9C, 8, 2);
}

ActorShapeParam::ActorShapeParam()
{
    mType = 0;
    unk2 = 0;
    mSize = *&sead::Vector3f::ones;
}

void destroyReactionDamageNames()
{
    __aeabi_vec_dtor((void*)sReactionDamageNames, (void*)&func_00688D9C, 8, 0xB);
}

void destroyReactionGroupNames()
{
    __aeabi_vec_dtor((void*)sReactionGroupNames, (void*)&func_00688D9C, 8, 16);
}

void destroyReactionWeaponNames()
{
    __aeabi_vec_dtor((void*)sReactionWeaponNames, (void*)&func_00688D9C, 8, 0x13);
}

void destroyEffectFileNames()
{
    __aeabi_vec_dtor((void*)sEffectFileNames, (void*)&func_00688D9C, 8, 1);
}

void destroyItemNames10()
{
    __aeabi_vec_dtor((void*)sItemNames10, (void*)&func_00688D9C, 8, 32);
}
