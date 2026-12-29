#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorShadowParam;

// 0x1c bytes, as far as is known
class ActorShadowParam
{
public:
    ActorShadowParam(); // 00119A18

    s16 mKind; // 0
    bool mIsValid; // 2
    u8 unk3; // 3
    sead::Vector3f mScale; // 4
    sead::Vector3f mOffset; // 10
};

void destroyNpcShopManItemLakeModelFileNames(); // 00119970
void destroyNpcShopManItemLakeUraModelFileNames(); // 0011998C
void destroyNpcShopManRentalModelFileNames(); // 001199A8
void destroyNpcZeldaModelFileNames(); // 001199C4
void destroyMiniGameRSObjModelFileNames(); // 001199E0
void destroyArrowPaneNames23(); // 001199FC
void destroyReactionReleaseNames(); // 00119A54
void destroyFontInfos(); // 00119A70
void destroyPlayerAnimInfos(); // 00119A8C
void destroyNpcZeldaDemoModelFileNames(); // 00119AA8
void destroyItemNames13(); // 00119AC4
void destroyNpcSoldierModelFileNames(); // 00119AE0
void destroyNpcFortuneGirlModelFileNames(); // 00119AFC
void destroyNpcShopManFortuneUraModelFileNames(); // 00119B18
void destroyNpcDanpeiModelFileNames(); // 00119B34
void destroyNpcDanpeiUraModelFileNames(); // 00119B50
void destroyNpcMediumModelFileNames(); // 00119B6C
void destroyNpcPriestGirlModelFileNames(); // 00119B88
void destroyNpcPriestModelFileNames(); // 00119BA4
void destroyNpcPriestUraModelFileNames(); // 00119BC0
void destroyObjAppleRedModelFileNames(); // 00119BDC
void destroyArrowPaneNames24(); // 00119BF8
void destroyTimeUpTAnimNames(); // 00119C14
void destroyMGCommonTextArrowPaneNames(); // 00119C30
void destroySRCShadowLinkInfoBArrowPaneNames(); // 00119C4C
void destroyNpcOldLadyModelFileNames(); // 00119C68
void destroyNpcOldLadyUraModelFileNames(); // 00119C84
void destroyWarpChoicesArrowPaneNames(); // 00119CA0
void destroyNpcBugBoyModelFileNames(); // 00119CBC
void destroyNpcMiddleManModelFileNames(); // 00119CD8
void destroyNpcMiddleLadyModelFileNames(); // 00119CF4
void destroyEnemySoldierAnimNames(); // 00119D10
void destroyNpcSahasrahlaModelFileNames(); // 00119D2C
void destroyEnemyTogegomaAnimNames(); // 00119D48
void destroyNpcSahasGirlModelFileNames(); // 00119D64
void destroyEnemyTogegomaEyeAnimNames(); // 00119D80
void destroyNpcWoodcutterModelFileNames(); // 00119D9C
void destroyEnemyTogegomaMaterialAnimNames(); // 00119DB8
void destroyPlayerStateMgrArrowPaneNames(); // 00119DD4
void destroyNpcWoodGirlModelFileNames(); // 00119DF0
void destroyPlayerStateInfos(); // 00119E0C
void destroyNpcShopManMagicModelFileNames(); // 00119E28
void destroyObjAppleGreenModelFileNames(); // 00119E44
void destroyMojHeartContainerArrowPaneNames(); // 00119E60
void destroyTimeUpTPaneNames(); // 00119E7C
void destroyMGCommonTextPaneNames(); // 00119E98
void destroySRCShadowLinkInfoBAnimNames(); // 00119EB4
void destroyNpcShopManMagicUraModelFileNames(); // 00119ED0
void destroyNpcShopManStallkeeperModelFileNames(); // 00119EEC
void destroyNpcZoraQueenBigModelFileNames(); // 00119F08
void destroyNpcZoraQueenSmallModelFileNames(); // 00119F24
void destroyEnemyWirtBodyAnimNames(); // 00119F40
void destroyNpcZoraAttendantModelFileNames(); // 00119F5C
void destroyEnemyWirtBodyMaterialAnimNames(); // 00119F78
void destroyNpcThiefModelFileNames(); // 00119F94
void destroyNpcInpaModelFileNames(); // 00119FB0
void destroyNpcMapleModelFileNames(); // 00119FCC
void destroyEnemyJewelRockAnimNames(); // 00119FE8
void destroyNpcBlacksmithModelFileNames(); // 0011A004

extern sead::SafeString sMiniGameRSObjModelFileNames[1];
extern sead::SafeString sNpcShopManItemLakeModelFileNames[1];
extern sead::SafeString sNpcShopManItemLakeUraModelFileNames[1];
extern sead::SafeString sNpcShopManRentalModelFileNames[1];
extern sead::SafeString sNpcZeldaModelFileNames[1];
extern sead::SafeString sNpcZeldaDemoModelFileNames[1];
extern sead::SafeString sNpcSoldierModelFileNames[1];
extern sead::SafeString sNpcFortuneGirlModelFileNames[1];
extern sead::SafeString sNpcShopManFortuneUraModelFileNames[1];
extern sead::SafeString sNpcDanpeiModelFileNames[1];
extern sead::SafeString sNpcDanpeiUraModelFileNames[1];
extern sead::SafeString sNpcPriestGirlModelFileNames[1];
extern sead::SafeString sNpcPriestModelFileNames[1];
extern sead::SafeString sEnemyWirtBodyMaterialAnimNames[1];
extern sead::SafeString sNpcMediumModelFileNames[2];
extern sead::SafeString sItemNames13[32];
extern sead::SafeString sEnemyWirtBodyAnimNames[13];
extern sead::SafeString sArrowPaneNames24[4];
extern u8 data_0076F090[];
extern sead::SafeString sMGCommonTextArrowPaneNames[4];
extern sead::SafeString sWarpChoicesArrowPaneNames[4];
