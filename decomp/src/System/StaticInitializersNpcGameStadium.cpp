#include "System/StaticInitializersNpcGameStadium.hpp"

#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Enemy/EnemyOmugai.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Npc/NpcGameStadiumBase.hpp"
#include "Actor/Npc/NpcMountaineer.hpp"
#include "Actor/Npc/NpcShopManBomb.hpp"
#include "Actor/Object/ObjCreepeeBomb.hpp"
#include "Actor/Object/ObjOctorokRock.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Actor/Player/PlayerAnimName.hpp"
#include "Actor/Player/PlayerModelParts.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateBow.hpp"
#include "Actor/TagCameraFocus.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/TowerCameraParam.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays1.hpp"
#include "System/StaticArrays14.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays8.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern TimeoutConstants sNpcGameStadiumTimeouts;
extern u8 data_0070DF5C[];
extern u8 data_0070DF68[];
extern u8 data_0070DF74[];
extern u8 data_0070DF80[];
extern u8 data_0070DF8C[];
extern u8 data_0070DFA4[];
extern u8 data_0070DFB0[];
extern TimeoutConstants sNpcMountaineerTimeouts;
extern u8 data_0070E614[];
extern u8 data_0070E620[];
extern u8 data_0070E62C[];
extern u8 data_0070E638[];
extern u8 data_0070E644[];
extern u8 data_0070E650[];
extern u8 data_0070E65C[];
extern u8 data_0070E668[];
extern u8 data_0070E674[];
extern u8 data_0070E680[];
extern TimeoutConstants sArrowPanes20Timeouts;
extern TimeoutConstants sNpcShopManBombTimeouts;
extern u8 data_0070EBEC[];
extern u8 data_0070EBF8[];
extern u8 data_0070EC04[];
extern TimeoutConstants sObjCreepeeBombTimeouts;
extern TimeoutConstants sObjCrystalBallTimeouts;
extern TimeoutConstants sObjDemonPurpleTimeouts;
extern TimeoutConstants sObjDemonYellowTimeouts;
extern TimeoutConstants sObjIceFloatingTimeouts;
extern TimeoutConstants sObjMagicBottleTimeouts;
extern TimeoutConstants sObjOctorokRockTimeouts;
extern TimeoutConstants sObjOmugaiShellTimeouts;
extern TimeoutConstants sObjRupeeSilverTimeouts;
extern u8 data_0070FB78;
extern u8 data_0070FB79;
extern u8 data_0070FB7A;
extern u8 data_0070FB7B;
extern TimeoutConstants sPlayerModelTimeouts;
extern TimeoutConstants sPlayerAnimTimeouts;
extern TimeoutConstants sPlayerAnimInfoTimeouts;
extern u8 data_0070FC48[];
extern u8 data_0070FC60[];
extern u8 data_0070FC78[];
extern u8 data_0070FC90[];
extern u8 data_0070FCA8[];
extern u8 data_0070FCC0[];
extern u8 data_0070FCD8[];
extern u8 data_0070FCF0[];
extern u8 data_0070FD08[];
extern u8 data_0070FD20[];
extern u8 data_0070FD38[];
extern u8 data_0070FD50[];
extern u8 data_0070FD68[];
extern u8 data_0070FD80[];
extern u8 data_0070FD98[];
extern u8 data_0070FDB0[];
extern u8 data_0070FDC8[];
extern u8 data_0070FDE0[];
extern u8 data_0070FDF8[];
extern u8 data_0070FE10[];
extern u8 data_0070FE28[];
extern u8 data_0070FE40[];
extern u8 data_0070FE58[];
extern u8 data_0070FE70[];
extern u8 data_0070FE88[];
extern u8 data_0070FEA0[];
extern u8 data_0070FEB8[];
extern u8 data_0070FED0[];
extern u8 data_0070FEE8[];
extern u8 data_0070FF00[];
extern u8 data_0070FF18[];
extern u8 data_0070FF30[];
extern u8 data_0070FF48[];
extern u8 data_0070FF60[];
extern u8 data_0070FF78[];
extern u8 data_0070FF90[];
extern u8 data_0070FFA8[];
extern u8 data_0070FFC0[];
extern u8 data_0070FFD8[];
extern u8 data_0070FFF0[];
extern u8 data_00710008[];
extern u8 data_00710020[];
extern u8 data_00710038[];
extern u8 data_00710050[];
extern u8 data_00710068[];
extern u8 data_00710080[];
extern u8 data_00710098[];
extern u8 data_007100B0[];
extern u8 data_007100C8[];
extern u8 data_007100E0[];
extern u8 data_007100F8[];
extern u8 data_00710110[];
extern u8 data_00710128[];
extern u8 data_00710140[];
extern u8 data_00710158[];
extern u8 data_00710170[];
extern u8 data_00710188[];
extern u8 data_007101A0[];
extern u8 data_007101B8[];
extern u8 data_007101D0[];
extern u8 data_007101E8[];
extern u8 data_00710200[];
extern u8 data_00710218[];
extern u8 data_00710230[];
extern u8 data_00710248[];
extern u8 data_00710260[];
extern u8 data_00710278[];
extern u8 data_00710290[];
extern u8 data_007102A8[];
extern u8 data_007102C0[];
extern u8 data_007102D8[];
extern u8 data_007102F0[];
extern u8 data_00710308[];
extern u8 data_00710320[];
extern u8 data_00710338[];
extern u8 data_00710350[];
extern u8 data_00710368[];
extern u8 data_00710380[];
extern u8 data_00710398[];
extern u8 data_007103B0[];
extern u8 data_007103C8[];
extern u8 data_007103E0[];
extern u8 data_007103F8[];
extern u8 data_00710410[];
extern u8 data_00710428[];
extern u8 data_00710440[];
extern u8 data_00710458[];
extern u8 data_00710470[];
extern u8 data_00710488[];
extern u8 data_007104A0[];
extern u8 data_007104B8[];
extern u8 data_007104D0[];
extern u8 data_007104E8[];
extern u8 data_00710500[];
extern u8 data_00710518[];
extern u8 data_00710530[];
extern u8 data_00710548[];
extern u8 data_00710560[];
extern u8 data_00710578[];
extern u8 data_00710590[];
extern u8 data_007105A8[];
extern u8 data_007105C0[];
extern u8 data_007105D8[];
extern u8 data_007105F0[];
extern u8 data_00710608[];
extern u8 data_00710620[];
extern u8 data_00710638[];
extern u8 data_00710650[];
extern u8 data_00710668[];
extern u8 data_00710680[];
extern u8 data_00710698[];
extern u8 data_007106B0[];
extern u8 data_007106C8[];
extern u8 data_007106E0[];
extern u8 data_007106F8[];
extern u8 data_00710710[];
extern u8 data_00710728[];
extern u8 data_00710740[];
extern u8 data_00710758[];
extern u8 data_00710770[];
extern u8 data_00710788[];
extern u8 data_007107A0[];
extern u8 data_007107B8[];
extern u8 data_007107D0[];
extern u8 data_007107E8[];
extern u8 data_00710800[];
extern u8 data_00710818[];
extern u8 data_00710830[];
extern u8 data_00710848[];
extern u8 data_00710860[];
extern u8 data_00710878[];
extern u8 data_00710890[];
extern u8 data_007108A8[];
extern u8 data_007108C0[];
extern u8 data_007108D8[];
extern u8 data_007108F0[];
extern u8 data_00710908[];
extern u8 data_00710920[];
extern u8 data_00710938[];
extern u8 data_00710950[];
extern u8 data_00710968[];
extern u8 data_00710980[];
extern u8 data_00710998[];
extern u8 data_007109B0[];
extern u8 data_007109C8[];
extern u8 data_007109E0[];
extern u8 data_007109F8[];
extern u8 data_00710A10[];
extern u8 data_00710A28[];
extern u8 data_00710A40[];
extern u8 data_00710A58[];
extern u8 data_00710A70[];
extern u8 data_00710A88[];
extern u8 data_00710AA0[];
extern u8 data_00710AB8[];
extern u8 data_00710AD0[];
extern u8 data_00710AE8[];
extern u8 data_00710B00[];
extern u8 data_00710B18[];
extern u8 data_00710B30[];
extern u8 data_00710B48[];
extern u8 data_00710B60[];
extern u8 data_00710B78[];
extern u8 data_00710B90[];
extern u8 data_00710BA8[];
extern u8 data_00710BC0[];
extern u8 data_00710BD8[];
extern u8 data_00710BF0[];
extern u8 data_00710C08[];
extern u8 data_00710C20[];
extern u8 data_00710C38[];
extern u8 data_00710C50[];
extern u8 data_00710C68[];
extern u8 data_00710C80[];
extern u8 data_00710C98[];
extern TimeoutConstants sPlayerStateBowTimeouts;
extern TimeoutConstants sArrowPanes45Timeouts;
extern TimeoutConstants sPlayerStateMgrTimeouts;
extern u8 data_007111B0[];
extern u8 data_007111C0[];
extern u8 data_007111D0[];
extern u8 data_007111E0[];
extern u8 data_007111F0[];
extern u8 data_00711200[];
extern u8 data_00711210[];
extern u8 data_00711220[];
extern u8 data_00711230[];
extern u8 data_00711240[];
extern u8 data_00711250[];
extern u8 data_00711260[];
extern u8 data_00711270[];
extern u8 data_00711280[];
extern u8 data_00711290[];
extern u8 data_007112A0[];
extern u8 data_007112B0[];
extern u8 data_007112C0[];
extern u8 data_007112D0[];
extern u8 data_007112E0[];
extern u8 data_007112F0[];
extern u8 data_00711300[];
extern u8 data_00711310[];
extern u8 data_00711320[];
extern u8 data_00711330[];
extern u8 data_00711340[];
extern u8 data_00711350[];
extern u8 data_00711360[];
extern u8 data_00711370[];
extern u8 data_00711380[];
extern u8 data_00711390[];
extern u8 data_007113A0[];
extern u8 data_007113B0[];
extern u8 data_007113C0[];
extern u8 data_007113D0[];
extern u8 data_007113E0[];
extern u8 data_007113F0[];
extern u8 data_00711400[];
extern u8 data_00711410[];
extern u8 data_00711420[];
extern u8 data_00711430[];
extern u8 data_00711440[];
extern u8 data_00711450[];
extern u8 data_00711460[];
extern u8 data_00711470[];
extern u8 data_00711480[];
extern u8 data_00711490[];
extern u8 data_007114A0[];
extern u8 data_007114B0[];
extern u8 data_007114C0[];
extern u8 data_007114D0[];
extern u8 data_007114E0[];
extern u8 data_007114F0[];
extern u8 data_00711500[];
extern u8 data_00711510[];
extern u8 data_00711520[];
extern u8 data_00711530[];
extern u8 data_00711540[];
extern u8 data_00711550[];
extern u8 data_00711560[];
extern u8 data_00711570[];
extern u8 data_00711580[];
extern u8 data_00711590[];
extern u8 data_007115A0[];
extern u8 data_007115B0[];
extern u8 data_007115C0[];
extern u8 data_007115D0[];
extern u8 data_007115E0[];
extern u8 data_007115F0[];
extern u8 data_00711600[];
extern u8 data_00711610[];
extern u8 data_00711620[];
extern u8 data_00711630[];
extern u8 data_00711640[];
extern u8 data_00711650[];
extern u8 data_00711660[];
extern u8 data_00711670[];
extern u8 data_00711680[];
extern u8 data_00711690[];
extern u8 data_007116A0[];
extern u8 data_007116B0[];
extern u8 data_007116C0[];
extern u8 data_007116D0[];
extern u8 data_007116E0[];
extern u8 data_007116F0[];
extern u8 data_00711700[];
extern u8 data_00711710[];
extern u8 data_00711720[];
extern u8 data_00711730[];
extern u8 data_00711740[];
extern u8 data_00711750[];
extern u8 data_00711760[];
extern u8 data_00711770[];
extern u8 data_00711780[];
extern u8 data_00711790[];
extern u8 data_007117A0[];
extern u8 data_007117B0[];
extern u8 data_007117C0[];
extern u8 data_007117D0[];
extern u8 data_007117E0[];
extern u8 data_007117F0[];
extern u8 data_00711800[];
extern u8 data_00711810[];
extern u8 data_00711820[];
extern u8 data_00711830[];
extern u8 data_00711840[];
extern u8 data_00711850[];
extern u8 data_00711860[];
extern u8 data_00711870[];
extern u8 data_00711880[];
extern u8 data_00711890[];
extern u8 data_007118A0[];
extern u8 data_007118B0[];
extern u8 data_007118C0[];
extern u8 data_007118D0[];
extern u8 data_007118E0[];
extern u8 data_007118F0[];
extern u8 data_00711900[];
extern u8 data_00711910[];
extern u8 data_00711920[];
extern u8 data_00711930[];
extern u8 data_00711940[];
extern u8 data_00711950[];
extern u8 data_00711960[];
extern u8 data_00711970[];
extern u8 data_00711980[];
extern u8 data_00711990[];
extern u8 data_007119A0[];
extern u8 data_007119B0[];
extern u8 data_007119C0[];
extern u8 data_007119D0[];
extern u8 data_007119E0[];
extern u8 data_007119F0[];
extern u8 data_00711A00[];
extern u8 data_00711A10[];
extern u8 data_00711A20[];
extern u8 data_00711A30[];
extern u8 data_00711A40[];
extern u8 data_00711A50[];
extern u8 data_00711A60[];
extern u8 data_00711A70[];
extern u8 data_00711A80[];
extern u8 data_00711A90[];
extern u8 data_00711AA0[];
extern u8 data_00711AB0[];
extern u8 data_00711AC0[];
extern u8 data_00711AD0[];
extern u8 data_00711AE0[];
extern u8 data_00711AF0[];
extern u8 data_00711B00[];
extern u8 data_00711B10[];
extern u8 data_00711B20[];
extern u8 data_00711B30[];
extern u8 data_00711B40[];
extern u8 data_00711B50[];
extern u8 data_00711B60[];
extern u8 data_00711B70[];
extern u8 data_00711B80[];
extern u8 data_00711B90[];
extern u8 data_00711BA0[];
extern u8 data_00711BB0[];
extern u8 data_00711BC0[];
extern u8 data_00711BD0[];
extern u8 data_00711BE0[];
extern u8 data_00711BF0[];
extern u8 data_00711C00[];
extern u8 data_00711C10[];
extern u8 data_00711C20[];
extern u8 data_00711C30[];
extern u8 data_00711C40[];
extern u8 data_00711C50[];
extern u8 data_00711C60[];
extern u8 data_00711C70[];
extern u8 data_00711C80[];
extern u8 data_00711C90[];
extern u8 data_00711CA0[];
extern u8 data_00711CB0[];
extern u8 data_00711CC0[];
extern TimeoutConstants sTimeouts_00711DC8;
extern TimeoutConstants sTimeouts_00711E08;
extern TimeoutConstants sBgmMgrTimeouts;
extern TimeoutConstants sTimeouts_00711F40;
extern TimeoutConstants sTimeouts_00712190;
extern TimeoutConstants sTimeouts_007121B0;
extern TimeoutConstants sTimeouts_00712420;
extern TimeoutConstants sTimeouts_00712440;
extern TimeoutConstants sTimeouts_007124A8;
extern TimeoutConstants sTimeouts_007124C8;
extern TimeoutConstants sTagCameraFocusTimeouts;
extern TimeoutConstants sTagCameraTrailTimeouts;
extern TimeoutConstants sTagCaveSparkleTimeouts;
extern TimeoutConstants sTagRupeeAppearTimeouts;
extern TimeoutConstants sTagSoundPlayerTimeouts;
extern TimeoutConstants sTagSwitchPauseTimeouts;
extern TimeoutConstants sTagSwitchTimerTimeouts;
extern TimeoutConstants sTagTowerCameraTimeouts;
extern ActionSlotNames sNpcGameStadiumActionSlotNames;
extern u8 data_00773A60[];
extern ActorProfile sNpcGameStadiumProfile;
extern ActionSlotNames sNpcGameStadiumGirlActionSlotNames;
extern u8 data_00773CC8[];
extern ActorProfile sNpcGameStadiumGirlProfile;
extern u8 data_00773F2C[];
extern u8 data_00773F34[];
extern u8 data_00773F3C[];
extern ActionSlotNames sNpcMountaineerActionSlotNames;
extern u8 data_00776D48[];
extern ActorProfile sNpcMountaineerProfile;
extern u8 data_00776FBC[];
extern u8 data_00776FC4[];
extern u8 data_00776FCC[];
extern u8 data_00776FDC[];
extern u8 data_00776FE4[];
extern u8 data_00776FEC[];
extern u8 data_0077E1E8[];
extern u8 data_0077E1F0[];
extern u8 data_0077E1F8[];
extern ActionSlotNames sNpcShopManBombActionSlotNames;
extern u8 data_0077E20C[];
extern ActorProfile sNpcShopManBombProfile;
extern u8 data_0077E470[];
extern u8 data_0077E478[];
extern u8 data_0077E480[];
extern ActionSlotNames sObjCreepeeBombActionSlotNames;
extern u8 data_00783B1C[];
extern ActorProfile sObjCreepeeBombProfile;
extern ActionSlotNames sObjIceCreepeeBombActionSlotNames;
extern u8 data_00783D84[];
extern ActorProfile sObjIceCreepeeBombProfile;
extern ActionSlotNames sObjCrystalBallActionSlotNames;
extern u8 data_00784260[];
extern ActorProfile sObjCrystalBallProfile;
extern u8 data_007844C4[];
extern u8 data_007844CC[];
extern u8 data_007844D4[];
extern u8 data_007844DC[];
extern ActionSlotNames sObjDemonPurpleActionSlotNames;
extern u8 data_00784764[];
extern ActorProfile sObjDemonPurpleProfile;
extern ActionSlotNames sObjDemonYellowActionSlotNames;
extern u8 data_007849CC[];
extern ActorProfile sObjDemonYellowProfile;
extern ActionSlotNames sObjIceFloatingActionSlotNames;
extern u8 data_007884F8[];
extern ActorProfile sObjIceFloatingProfile;
extern ActionSlotNames sObjMagicBottleActionSlotNames;
extern u8 data_0078AE00[];
extern ActorProfile sObjMagicBottleProfile;
extern ActionSlotNames sObjOctorokRockActionSlotNames;
extern u8 data_0078D120[];
extern ActorProfile sObjOctorokRockProfile;
extern ActionSlotNames sObjSlarokRockActionSlotNames;
extern u8 data_0078D388[];
extern ActorProfile sObjSlarokRockProfile;
extern ActionSlotNames sObjOmugaiShellActionSlotNames;
extern u8 data_0078D5FC[];
extern ActorProfile sObjOmugaiShellProfile;
extern u8 data_0078D860[];
extern u8 data_0078D868[];
extern u8 data_0078D870[];
extern ActionSlotNames sObjRupeeSilverActionSlotNames;
extern u8 data_00790CB0[];
extern ActorProfile sObjRupeeSilverProfile;
extern u8 data_00796070[];
extern f32 data_00796424;
extern f32 data_00796428;
extern f32 data_0079642C;
extern f32 data_00796430;
extern f32 data_00796434;
extern f32 data_00796438;
extern f32 data_0079643C;
extern f32 data_00796440;
extern f32 data_00796444;
extern f32 data_00796448;
extern u8 data_00796514[];
extern u8 data_0079651C[];
extern u8 data_00796524[];
extern u8 data_00796554[];
extern u8 data_0079655C[];
extern u8 data_00796564[];
extern ActionSlotNames sTagCameraFocusActionSlotNames;
extern u8 data_007971D8[];
extern ActorProfile sTagCameraFocusProfile;
extern ActionSlotNames sTagCameraTrailActionSlotNames;
extern u8 data_00797910[];
extern ActorProfile sTagCameraTrailProfile;
extern ActionSlotNames sTagCaveSparkleActionSlotNames;
extern u8 data_00798048[];
extern ActorProfile sTagCaveSparkleProfile;
extern ActionSlotNames sTagRupeeAppearActionSlotNames;
extern u8 data_0079A4CC[];
extern ActorProfile sTagRupeeAppearProfile;
extern ActionSlotNames sTagSoundPlayerActionSlotNames;
extern u8 data_0079AC64[];
extern ActorProfile sTagSoundPlayerProfile;
extern ActionSlotNames sTagSwitchPauseActionSlotNames;
extern u8 data_0079AECC[];
extern ActorProfile sTagSwitchPauseProfile;
extern ActionSlotNames sTagSwitchTimerActionSlotNames;
extern u8 data_0079B39C[];
extern ActorProfile sTagSwitchTimerProfile;
extern ActionSlotNames sTagTowerCameraActionSlotNames;
extern u8 data_0079B604[];
extern ActorProfile sTagTowerCameraProfile;

void initNpcGameStadiumStatics()
{
    sNpcGameStadiumTimeouts.mInfiniteLow = -1;
    sNpcGameStadiumTimeouts.mInfiniteHigh = -1;
    sNpcGameStadiumTimeouts.mZeroLow = 0;
    sNpcGameStadiumTimeouts.mZeroHigh = 0;
    new ((void*)sNpcGameStadiumArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00773F2C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00773F34) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00773F3C) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcGameStadiumAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DF5C) sead::SafeString("talk");
    new ((void*)data_0070DF68) sead::SafeString("step");
    new ((void*)data_0070DF74) sead::SafeString("walk");
    new ((void*)data_0070DF80) sead::SafeString("swing");
    new ((void*)data_0070DF8C) sead::SafeString("run");
    new ((void*)sNpcGameStadiumGirlAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DFA4) sead::SafeString("talk");
    new ((void*)data_0070DFB0) sead::SafeString("step");
    sNpcGameStadiumParam.mLookTurnMin = 1.5f;
    sNpcGameStadiumParam.mLookTurnMax = 5.0f;
    sNpcGameStadiumParam.mLookDistance = 3.0f;
    sNpcGameStadiumParam.mInteractRadius = 1.25f;
    sNpcGameStadiumParam.mWalkSpeed = 0.04f;
    sNpcGameStadiumParam.mScale = 1.0f;
    sNpcGameStadiumParam.mBlendFrames = 0xD;
    sNpcGameStadiumParam.mLookAngle = 0x5F;
    sNpcGameStadiumParam.mTalkAngle = 0xB4;
    sNpcGameStadiumParam.mCameraPitch = 0xEE;
    sNpcGameStadiumParam.mMinHeadPitch = 0xEC;
    sNpcGameStadiumParam.mMaxHeadPitch = 0xF;
    sNpcGameStadiumParam.mMaxHeadYaw = 0x19;
    sNpcGameStadiumParam.mMaxSpineYaw = 0xA;
    sNpcGameStadiumGirlParam.mLookTurnMin = 1.5f;
    sNpcGameStadiumGirlParam.mLookTurnMax = 5.0f;
    sNpcGameStadiumGirlParam.mLookDistance = 3.0f;
    sNpcGameStadiumGirlParam.mInteractRadius = 1.25f;
    sNpcGameStadiumGirlParam.mWalkSpeed = 0.04f;
    sNpcGameStadiumGirlParam.mScale = 1.0f;
    sNpcGameStadiumGirlParam.mBlendFrames = 0xD;
    sNpcGameStadiumGirlParam.mLookAngle = 0x5F;
    sNpcGameStadiumGirlParam.mTalkAngle = 0xB4;
    sNpcGameStadiumGirlParam.mCameraPitch = -0x14;
    sNpcGameStadiumGirlParam.mMinHeadPitch = -0x14;
    sNpcGameStadiumGirlParam.mMaxHeadPitch = 0xF;
    sNpcGameStadiumGirlParam.mMaxHeadYaw = 0x1E;
    sNpcGameStadiumGirlParam.mMaxSpineYaw = 0xF;
    sNpcGameStadiumActionSlotNames.mPtrNumMax = 5;
    sNpcGameStadiumActionSlotNames.mPtrs = (void**)data_00773A60;
    sNpcGameStadiumActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcGameStadiumProfile) ActorProfile((s32)&createNpcGameStadium, cActorId_NpcGameStadium, "NpcGameStadium", (sead::PtrArrayImpl*)&sNpcGameStadiumActionSlotNames, "\203\215\203\105\203\211\203\213\203\130\203\136\203\127\203\101\203\200\211\256\201\151\222\152\202\314\216\161\201\152" /* ロウラルスタジアム屋（男の子） */, NULL);
    sNpcGameStadiumGirlActionSlotNames.mPtrNumMax = 5;
    sNpcGameStadiumGirlActionSlotNames.mPtrs = (void**)data_00773CC8;
    sNpcGameStadiumGirlActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcGameStadiumGirlProfile) ActorProfile((s32)&createNpcGameStadiumGirl, cActorId_NpcGameStadiumGirl, "NpcGameStadiumGirl", (sead::PtrArrayImpl*)&sNpcGameStadiumGirlActionSlotNames, "\203\215\203\105\203\211\203\213\203\130\203\136\203\127\203\101\203\200\211\256\201\151\217\227\202\314\216\161\201\152" /* ロウラルスタジアム屋（女の子） */, NULL);
}

void initNpcMountaineerStatics()
{
    sNpcMountaineerTimeouts.mInfiniteLow = -1;
    sNpcMountaineerTimeouts.mInfiniteHigh = -1;
    sNpcMountaineerTimeouts.mZeroLow = 0;
    sNpcMountaineerTimeouts.mZeroHigh = 0;
    new ((void*)sNpcMountaineerArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00776FBC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00776FC4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00776FCC) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcMountaineerAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E614) sead::SafeString("talk");
    new ((void*)data_0070E620) sead::SafeString("step");
    new ((void*)data_0070E62C) sead::SafeString("walk");
    new ((void*)data_0070E638) sead::SafeString("carry_step");
    new ((void*)data_0070E644) sead::SafeString("carry_wait");
    new ((void*)data_0070E650) sead::SafeString("pose");
    new ((void*)data_0070E65C) sead::SafeString("pose_loop");
    new ((void*)data_0070E668) sead::SafeString("throw");
    new ((void*)data_0070E674) sead::SafeString("throw_loop");
    new ((void*)data_0070E680) sead::SafeString("walk_rock");
    new ((void*)sNpcMountaineerExtraAnimNames) sead::SafeString("talk");
    new ((void*)data_00776FDC) sead::SafeString("throw");
    new ((void*)data_00776FE4) sead::SafeString("carry_wait");
    new ((void*)data_00776FEC) sead::SafeString("carry_step");
    new ((void*)sNpcMountaineerLeftHandJointNames) sead::SafeString("HandL");
    new ((void*)sNpcMountaineerRightHandJointNames) sead::SafeString("HandR");
    sMountaineerRockOffset.x = 0.0f;
    sMountaineerRockOffset.y = 0.1f;
    sMountaineerRockOffset.z = 0.3f;
    sMountaineerRockShadowScale.x = 0.8f;
    sMountaineerRockShadowScale.y = 6.0f;
    sMountaineerRockShadowScale.z = 0.8f;
    s32 zeroAngle = degToAngle(0.0f);
    sMountaineerRockAngleX = zeroAngle;
    sMountaineerRockAngleY = zeroAngle;
    sMountaineerRockAngleZ = zeroAngle;
    sMountaineerThrowAngle = degToAngle(80.0f);
    sMountaineerTurnSpeed = degToAngle(1.0f);
    sMountaineerRockFlyAngle = degToAngle(70.0f);
    sMountaineerRightRockOffset.x = 0.0f;
    sMountaineerRightRockOffset.y = 0.1f;
    sMountaineerRightRockOffset.z = 0.0f;
    sMountaineerLeftRockOffset.x = 0.0f;
    sMountaineerLeftRockOffset.y = 0.1f;
    sMountaineerLeftRockOffset.z = 0.0f;
    sMountaineerHandRockShadowScale.x = 0.8f;
    sMountaineerHandRockShadowScale.y = 6.0f;
    sMountaineerHandRockShadowScale.z = 0.8f;
    sNpcMountaineerParam.mWalkSpeed = 0.05f;
    sNpcMountaineerParam.mLookTurnMax = 6.0f;
    sNpcMountaineerParam.mLookDistance = 3.0f;
    sNpcMountaineerParam.mInteractRadius = 1.0f;
    sNpcMountaineerParam.mScale = 0.96f;
    sNpcMountaineerParam.mLookTurnMin = 1.5f;
    sNpcMountaineerParam.mBlendFrames = 0xF;
    sNpcMountaineerParam.mLookAngle = 0x5F;
    sNpcMountaineerParam.mTalkAngle = 0xB4;
    sNpcMountaineerParam.mCameraPitch = -0x12;
    sNpcMountaineerParam.mMinHeadPitch = -0x14;
    sNpcMountaineerParam.mMaxHeadPitch = 0xF;
    sNpcMountaineerParam.mMaxHeadYaw = 0x28;
    sNpcMountaineerParam.mMaxSpineYaw = 0x14;
    sNpcMountaineerActionSlotNames.mPtrNumMax = 5;
    sNpcMountaineerActionSlotNames.mPtrs = (void**)data_00776D48;
    sNpcMountaineerActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMountaineerProfile) ActorProfile((s32)&createNpcMountaineer, cActorId_NpcMountaineer, "NpcMountaineer", (sead::PtrArrayImpl*)&sNpcMountaineerActionSlotNames, "\215\172\220\316\211\256" /* 鉱石屋 */, NULL);
    sNpcMountaineerModelInfo.mType = 1;
    sNpcMountaineerModelInfo.mModelIndex = 0;
    sNpcMountaineerModelInfo.mIndex = 0;
    sNpcMountaineerModelInfo.mInteractShapeIndex = 0;
    sNpcMountaineerModelInfo.unkD = 1;
}

void initArrowPaneNames20()
{
    sArrowPanes20Timeouts.mInfiniteLow = -1;
    sArrowPanes20Timeouts.mInfiniteHigh = -1;
    sArrowPanes20Timeouts.mZeroLow = 0;
    sArrowPanes20Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames20) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077E1E8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077E1F0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077E1F8) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initNpcShopManBombStatics()
{
    sNpcShopManBombTimeouts.mInfiniteLow = -1;
    sNpcShopManBombTimeouts.mInfiniteHigh = -1;
    sNpcShopManBombTimeouts.mZeroLow = 0;
    sNpcShopManBombTimeouts.mZeroHigh = 0;
    new ((void*)sNpcShopManBombArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077E470) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077E478) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077E480) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcShopManBombAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EBEC) sead::SafeString("talk");
    new ((void*)data_0070EBF8) sead::SafeString("step");
    new ((void*)data_0070EC04) sead::SafeString("walk");
    sNpcShopManBombParam.mWalkSpeed = 0.04f;
    sNpcShopManBombParam.mScale = 1.0f;
    sNpcShopManBombParam.mLookTurnMin = 1.5f;
    sNpcShopManBombParam.mLookTurnMax = 5.0f;
    sNpcShopManBombParam.mLookDistance = 3.0f;
    sNpcShopManBombParam.mInteractRadius = 1.2f;
    sNpcShopManBombParam.mBlendFrames = 0xF;
    sNpcShopManBombParam.mLookAngle = 0x5F;
    sNpcShopManBombParam.mTalkAngle = 0xB4;
    sNpcShopManBombParam.mCameraPitch = 0xEE;
    sNpcShopManBombParam.mMinHeadPitch = 0xEC;
    sNpcShopManBombParam.mMaxHeadPitch = 0xF;
    sNpcShopManBombParam.mMaxHeadYaw = 0x32;
    sNpcShopManBombParam.mMaxSpineYaw = 0x1E;
    new ((void*)&sBigBombDomeLabel) sead::SafeString("Entry_DaibakudanDome");
    new ((void*)&sBigBombDarkDomeLabel) sead::SafeString("Entry_Dark1B_DaibakudanDome");
    sNpcShopManBombActionSlotNames.mPtrNum = 0;
    sNpcShopManBombActionSlotNames.mPtrNumMax = 5;
    sNpcShopManBombActionSlotNames.mPtrs = (void**)data_0077E20C;
    new ((void*)&sNpcShopManBombProfile) ActorProfile((s32)&createNpcShopManBomb, cActorId_NpcShopManBomb, "NpcShopManBomb", (sead::PtrArrayImpl*)&sNpcShopManBombActionSlotNames, "\203\157\203\116\203\137\203\223\211\256" /* バクダン屋 */, NULL);
}

void initObjCreepeeBombStatics()
{
    sObjCreepeeBombTimeouts.mInfiniteLow = -1;
    sObjCreepeeBombTimeouts.mInfiniteHigh = -1;
    sObjCreepeeBombTimeouts.mZeroLow = 0;
    sObjCreepeeBombTimeouts.mZeroHigh = 0;
    sCreepeeBombMoveOffset.x = 0.0f;
    sCreepeeBombMoveOffset.y = 0.25f;
    sCreepeeBombMoveOffset.z = 0.0f;
    sObjCreepeeBombActionSlotNames.mPtrNumMax = 5;
    sObjCreepeeBombActionSlotNames.mPtrs = (void**)data_00783B1C;
    sObjCreepeeBombActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjCreepeeBombProfile) ActorProfile((s32)&createObjCreepeeBomb, cActorId_ObjCreepeeBomb, "ObjCreepeeBomb", (sead::PtrArrayImpl*)&sObjCreepeeBombActionSlotNames, "\203\116\203\212\201\133\203\163\201\133\202\314\224\232\222\145" /* クリーピーの爆弾 */, NULL);
    sObjIceCreepeeBombActionSlotNames.mPtrNumMax = 5;
    sObjIceCreepeeBombActionSlotNames.mPtrs = (void**)data_00783D84;
    sObjIceCreepeeBombActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjIceCreepeeBombProfile) ActorProfile((s32)&createObjCreepeeBomb, cActorId_ObjIceCreepeeBomb, "ObjIceCreepeeBomb", (sead::PtrArrayImpl*)&sObjIceCreepeeBombActionSlotNames, "\203\101\203\103\203\130\203\116\203\212\201\133\203\163\201\133\202\314\224\232\222\145" /* アイスクリーピーの爆弾 */, NULL);
}

void initObjCrystalBallStatics()
{
    sObjCrystalBallTimeouts.mInfiniteLow = -1;
    sObjCrystalBallTimeouts.mInfiniteHigh = -1;
    sObjCrystalBallTimeouts.mZeroLow = 0;
    sObjCrystalBallTimeouts.mZeroHigh = 0;
    new ((void*)sObjCrystalBallMaterialAnimNames) sead::SafeString("twinkle_st");
    new ((void*)data_007844C4) sead::SafeString("twinkle");
    new ((void*)data_007844CC) sead::SafeString("twinkle_ed");
    new ((void*)data_007844D4) sead::SafeString("twinkle_fail");
    new ((void*)data_007844DC) sead::SafeString("twinkle_low");
    sObjCrystalBallActionSlotNames.mPtrNum = 0;
    sObjCrystalBallActionSlotNames.mPtrNumMax = 5;
    sObjCrystalBallActionSlotNames.mPtrs = (void**)data_00784260;
    new ((void*)&sObjCrystalBallProfile) ActorProfile((s32)&createObjCrystalBall, cActorId_ObjCrystalBall, "ObjCrystalBall", (sead::PtrArrayImpl*)&sObjCrystalBallActionSlotNames, "\220\350\202\242\211\256\202\314\220\205\217\273" /* 占い屋の水晶 */, NULL);
}

void initObjDemonPurpleStatics()
{
    sObjDemonPurpleTimeouts.mInfiniteLow = -1;
    sObjDemonPurpleTimeouts.mInfiniteHigh = -1;
    sObjDemonPurpleTimeouts.mZeroLow = 0;
    sObjDemonPurpleTimeouts.mZeroHigh = 0;
    sObjDemonPurpleActionSlotNames.mPtrNum = 0;
    sObjDemonPurpleActionSlotNames.mPtrNumMax = 5;
    sObjDemonPurpleActionSlotNames.mPtrs = (void**)data_00784764;
    new ((void*)&sObjDemonPurpleProfile) ActorProfile((s32)&createObjDemonPurple, cActorId_ObjDemonPurple, "ObjDemonPurple", (sead::PtrArrayImpl*)&sObjDemonPurpleActionSlotNames, "\226\202\225\250\202\314\212\314\201\151\216\207\201\152" /* 魔物の肝（紫） */, NULL);
}

void initObjDemonYellowStatics()
{
    sObjDemonYellowTimeouts.mInfiniteLow = -1;
    sObjDemonYellowTimeouts.mInfiniteHigh = -1;
    sObjDemonYellowTimeouts.mZeroLow = 0;
    sObjDemonYellowTimeouts.mZeroHigh = 0;
    sObjDemonYellowActionSlotNames.mPtrNum = 0;
    sObjDemonYellowActionSlotNames.mPtrNumMax = 5;
    sObjDemonYellowActionSlotNames.mPtrs = (void**)data_007849CC;
    new ((void*)&sObjDemonYellowProfile) ActorProfile((s32)&createObjDemonYellow, cActorId_ObjDemonYellow, "ObjDemonYellow", (sead::PtrArrayImpl*)&sObjDemonYellowActionSlotNames, "\226\202\225\250\202\314\212\314\201\151\211\251\201\152" /* 魔物の肝（黄） */, NULL);
}

void initObjIceFloatingStatics()
{
    sObjIceFloatingTimeouts.mInfiniteLow = -1;
    sObjIceFloatingTimeouts.mInfiniteHigh = -1;
    sObjIceFloatingTimeouts.mZeroLow = 0;
    sObjIceFloatingTimeouts.mZeroHigh = 0;
    sObjIceFloatingActionSlotNames.mPtrNum = 0;
    sObjIceFloatingActionSlotNames.mPtrNumMax = 5;
    sObjIceFloatingActionSlotNames.mPtrs = (void**)data_007884F8;
    new ((void*)&sObjIceFloatingProfile) ActorProfile((s32)&createObjIceFloating, cActorId_ObjIceFloating, "ObjIceFloating", (sead::PtrArrayImpl*)&sObjIceFloatingActionSlotNames, "\225\202\202\242\202\275\225\130" /* 浮いた氷 */, NULL);
}

void initObjMagicBottleStatics()
{
    sObjMagicBottleTimeouts.mInfiniteLow = -1;
    sObjMagicBottleTimeouts.mInfiniteHigh = -1;
    sObjMagicBottleTimeouts.mZeroLow = 0;
    sObjMagicBottleTimeouts.mZeroHigh = 0;
    sObjMagicBottleActionSlotNames.mPtrNum = 0;
    sObjMagicBottleActionSlotNames.mPtrNumMax = 5;
    sObjMagicBottleActionSlotNames.mPtrs = (void**)data_0078AE00;
    new ((void*)&sObjMagicBottleProfile) ActorProfile((s32)&createObjMagicBottle, cActorId_ObjMagicBottle, "ObjMagicBottle", (sead::PtrArrayImpl*)&sObjMagicBottleActionSlotNames, "\226\202\226\100\225\162" /* 魔法瓶 */, NULL);
}

void initObjOctorokRockStatics()
{
    sObjOctorokRockTimeouts.mInfiniteLow = -1;
    sObjOctorokRockTimeouts.mInfiniteHigh = -1;
    sObjOctorokRockTimeouts.mZeroLow = 0;
    sObjOctorokRockTimeouts.mZeroHigh = 0;
    sOctorokRockMoveOffset.x = 0.0f;
    sOctorokRockMoveOffset.y = 0.0f;
    sOctorokRockMoveOffset.z = 0.0f;
    sOctorokRockRollSpeed = degToAngle(20.0f);
    sObjOctorokRockActionSlotNames.mPtrNumMax = 5;
    sObjOctorokRockActionSlotNames.mPtrs = (void**)data_0078D120;
    sObjOctorokRockActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjOctorokRockProfile) ActorProfile((s32)&createObjOctorokRock, cActorId_ObjOctorokRock, "ObjOctorokRock", (sead::PtrArrayImpl*)&sObjOctorokRockActionSlotNames, "\203\111\203\116\203\136\203\215\203\142\203\116\212\342" /* オクタロック岩 */, NULL);
    sObjSlarokRockActionSlotNames.mPtrNumMax = 5;
    sObjSlarokRockActionSlotNames.mPtrs = (void**)data_0078D388;
    sObjSlarokRockActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjSlarokRockProfile) ActorProfile((s32)&createObjOctorokRock, cActorId_ObjSlarokRock, "ObjSlarokRock", (sead::PtrArrayImpl*)&sObjSlarokRockActionSlotNames, "\203\130\203\211\203\215\203\142\203\116\212\342" /* スラロック岩 */, NULL);
}

void initObjOmugaiShellStatics()
{
    sObjOmugaiShellTimeouts.mInfiniteLow = -1;
    sObjOmugaiShellTimeouts.mInfiniteHigh = -1;
    sObjOmugaiShellTimeouts.mZeroLow = 0;
    sObjOmugaiShellTimeouts.mZeroHigh = 0;
    new ((void*)sObjOmugaiShellAnimNames) sead::SafeString("wait");
    new ((void*)data_0078D860) sead::SafeString("fall_st");
    new ((void*)data_0078D868) sead::SafeString("fall_md");
    new ((void*)data_0078D870) sead::SafeString("fall_ed");
    sObjOmugaiShellActionSlotNames.mPtrNum = 0;
    sObjOmugaiShellActionSlotNames.mPtrNumMax = 5;
    sObjOmugaiShellActionSlotNames.mPtrs = (void**)data_0078D5FC;
    new ((void*)&sObjOmugaiShellProfile) ActorProfile((s32)&createObjOmugaiShell, cActorId_ObjOmugaiShell, "ObjOmugaiShell", (sead::PtrArrayImpl*)&sObjOmugaiShellActionSlotNames, "\203\111\203\105\203\200\203\113\203\103\202\314\212\114" /* オウムガイの貝 */, NULL);
}

void initObjRupeeSilverStatics()
{
    sObjRupeeSilverTimeouts.mInfiniteLow = -1;
    sObjRupeeSilverTimeouts.mInfiniteHigh = -1;
    sObjRupeeSilverTimeouts.mZeroLow = 0;
    sObjRupeeSilverTimeouts.mZeroHigh = 0;
    sObjRupeeSilverActionSlotNames.mPtrNum = 0;
    sObjRupeeSilverActionSlotNames.mPtrNumMax = 5;
    sObjRupeeSilverActionSlotNames.mPtrs = (void**)data_00790CB0;
    new ((void*)&sObjRupeeSilverProfile) ActorProfile((s32)&createObjRupeeSilver, cActorId_ObjRupeeSilver, "ObjRupeeSilver", (sead::PtrArrayImpl*)&sObjRupeeSilverActionSlotNames, "\202\120\202\117\202\117\203\213\203\163\201\133" /* １００ルピー */, NULL);
}

void initPlayerModelStatics()
{
    sPlayerModelTimeouts.mInfiniteLow = -1;
    sPlayerModelTimeouts.mInfiniteHigh = -1;
    sPlayerModelTimeouts.mZeroLow = 0;
    sPlayerModelTimeouts.mZeroHigh = 0;
    new ((void*)&sPlayerRootJointName) sead::SafeString("skl_root");
    new ((void*)&sPlayerCenterJointName) sead::SafeString("center");
    new ((void*)&sPlayerChestJointName) sead::SafeString("chest_jnt");
    new ((void*)&sPlayerHeadJointName) sead::SafeString("head_jnt");
    new ((void*)&sPlayerNeckJointName) sead::SafeString("neck_jnt");
    new ((void*)&sPlayerLeftHandJointName) sead::SafeString("cl_LhandA");
    new ((void*)&sPlayerRightHandJointName) sead::SafeString("cl_RhandA");
    new ((void*)&sPlayerLeftShoulderJointName) sead::SafeString("Lshoulder_jnt");
    new ((void*)&sPlayerLeftLegJointName) sead::SafeString("LlegB_jnt");
    new ((void*)&sPlayerRightLegJointName) sead::SafeString("RlegB_jnt");
    data_0070FB78 = 0xFF;
    data_0070FB79 = 0;
    data_0070FB7A = 0;
    data_0070FB7B = 0;
    sPlayerTextureWidth = 128;
    sPlayerTextureHeight = 128;
    sPlayerTextureCenter.x = 0.0f;
    sPlayerTextureCenter.y = 0.89f;
    sPlayerTextureCenter.z = 0.0f;
    sGlowColor[0] = 0xFF;
    sGlowColor[1] = 0;
    sGlowColor[2] = 0;
    sGlowColor[3] = 0xFF;
    sGlowPhaseSpeed = degToAngle(22.5f);
    sInvincibleGlowColor[0] = 0xFF;
    sInvincibleGlowColor[1] = 0;
    sInvincibleGlowColor[2] = 0x8A;
    sInvincibleGlowColor[3] = 0x6A;
    sInvincibleGlowBaseColor[0] = 0xFF;
    sInvincibleGlowBaseColor[1] = 0xF0;
    sInvincibleGlowBaseColor[2] = 0x7F;
    sInvincibleGlowBaseColor[3] = 0xE6;
    sHeadTurnMax = degToAngle(45.0f);
}

void initPlayerAnimStatics()
{
    sPlayerAnimTimeouts.mInfiniteLow = -1;
    sPlayerAnimTimeouts.mInfiniteHigh = -1;
    sPlayerAnimTimeouts.mZeroLow = 0;
    sPlayerAnimTimeouts.mZeroHigh = 0;
    new ((void*)&sPlayerUpperBodyJointName) sead::SafeString("stomach_jnt");
    new ((void*)&sPlayerLowerBodyJointName) sead::SafeString("waist_jnt");
    new ((void*)sPlayerRootJointNames) sead::SafeString("skl_root");
    new ((void*)data_00796070) sead::SafeString("center");
    __aeabi_atexit();
}

// Fills the table of the player's animations; their numbers are PlayerAnimId.
void initPlayerAnimInfoStatics()
{
    sPlayerAnimInfoTimeouts.mInfiniteLow = -1;
    sPlayerAnimInfoTimeouts.mInfiniteHigh = -1;
    sPlayerAnimInfoTimeouts.mZeroLow = 0;
    sPlayerAnimInfoTimeouts.mZeroHigh = 0;
    new ((void*)&sPlayerUnknownAnimName) sead::SafeString("???");
    new ((void*)sPlayerAnimInfos) sead::SafeString("Link_Wait");
    new ((void*)data_0070FC48) sead::SafeString("Link_WaitS");
    new ((void*)data_0070FC60) sead::SafeString("Link_WaitK");
    new ((void*)data_0070FC78) sead::SafeString("Link_WaitAtoFight");
    new ((void*)data_0070FC90) sead::SafeString("Link_WaitFight");
    new ((void*)data_0070FCA8) sead::SafeString("Link_WalkSlow");
    new ((void*)data_0070FCC0) sead::SafeString("Link_WalkSlowS");
    new ((void*)data_0070FCD8) sead::SafeString("Link_Walk");
    new ((void*)data_0070FCF0) sead::SafeString("Link_WalkS");
    new ((void*)data_0070FD08) sead::SafeString("Link_WalkK");
    new ((void*)data_0070FD20) sead::SafeString("Link_Dash");
    new ((void*)data_0070FD38) sead::SafeString("Link_DashS");
    new ((void*)data_0070FD50) sead::SafeString("Link_DashK");
    new ((void*)data_0070FD68) sead::SafeString("Link_BowWalkA");
    new ((void*)data_0070FD80) sead::SafeString("Link_BowWalkB");
    new ((void*)data_0070FD98) sead::SafeString("Link_Slipice");
    new ((void*)data_0070FDB0) sead::SafeString("Link_JumpSt");
    new ((void*)data_0070FDC8) sead::SafeString("Link_JumpAuto");
    new ((void*)data_0070FDE0) sead::SafeString("Link_JumpEdS");
    new ((void*)data_0070FDF8) sead::SafeString("Link_ShieldUp");
    new ((void*)data_0070FE10) sead::SafeString("Link_ShieldWait");
    new ((void*)data_0070FE28) sead::SafeString("Link_ShieldHit");
    new ((void*)data_0070FE40) sead::SafeString("Link_CutRF");
    new ((void*)data_0070FE58) sead::SafeString("Link_CutRFS");
    new ((void*)data_0070FE70) sead::SafeString("Link_CutRFtoKeep");
    new ((void*)data_0070FE88) sead::SafeString("Link_CutRFStoKeep");
    new ((void*)data_0070FEA0) sead::SafeString("Link_KeepWait");
    new ((void*)data_0070FEB8) sead::SafeString("Link_KeepWaitS");
    new ((void*)data_0070FED0) sead::SafeString("Link_Compete");
    new ((void*)data_0070FEE8) sead::SafeString("Link_CompeteS");
    new ((void*)data_0070FF00) sead::SafeString("Link_CutTurn");
    new ((void*)data_0070FF18) sead::SafeString("Link_CutTurnL");
    new ((void*)data_0070FF30) sead::SafeString("Link_CutTurnB");
    new ((void*)data_0070FF48) sead::SafeString("Link_CutTurnB");
    new ((void*)data_0070FF60) sead::SafeString("Link_BowWait");
    new ((void*)data_0070FF78) sead::SafeString("Link_ArrowShoot");
    new ((void*)data_0070FF90) sead::SafeString("Link_HammerWait");
    new ((void*)data_0070FFA8) sead::SafeString("Link_HammerAttack");
    new ((void*)data_0070FFC0) sead::SafeString("Link_HammerMiss");
    new ((void*)data_0070FFD8) sead::SafeString("Link_JumpB");
    new ((void*)data_0070FFF0) sead::SafeString("Link_JumpBLand");
    new ((void*)data_00710008) sead::SafeString("Link_TornadoWait");
    new ((void*)data_00710020) sead::SafeString("Link_TornadoAttack");
    new ((void*)data_00710038) sead::SafeString("Link_CarryAway");
    new ((void*)data_00710050) sead::SafeString("Link_HookshotWait");
    new ((void*)data_00710068) sead::SafeString("Link_HookshotAttack");
    new ((void*)data_00710080) sead::SafeString("Link_HookshotDrag");
    new ((void*)data_00710098) sead::SafeString("Link_Bump");
    new ((void*)data_007100B0) sead::SafeString("Link_HookshotPullSt");
    new ((void*)data_007100C8) sead::SafeString("Link_HookshotPullEd");
    new ((void*)data_007100E0) sead::SafeString("Link_BoomWait");
    new ((void*)data_007100F8) sead::SafeString("Link_BoomAttack");
    new ((void*)data_00710110) sead::SafeString("Link_RodWait");
    new ((void*)data_00710128) sead::SafeString("Link_RodAttack");
    new ((void*)data_00710140) sead::SafeString("Link_RodSandWait");
    new ((void*)data_00710158) sead::SafeString("Link_RodSandAttack");
    new ((void*)data_00710170) sead::SafeString("Link_RodIceWait");
    new ((void*)data_00710188) sead::SafeString("Link_RodIceAttack");
    new ((void*)data_007101A0) sead::SafeString("Link_DamF");
    new ((void*)data_007101B8) sead::SafeString("Link_DamB");
    new ((void*)data_007101D0) sead::SafeString("Link_DamF");
    new ((void*)data_007101E8) sead::SafeString("Link_DamB");
    new ((void*)data_00710200) sead::SafeString("Link_DamFF");
    new ((void*)data_00710218) sead::SafeString("Link_DamFB");
    new ((void*)data_00710230) sead::SafeString("Link_DamFFup");
    new ((void*)data_00710248) sead::SafeString("Link_DamFBup");
    new ((void*)data_00710260) sead::SafeString("Link_Fall");
    new ((void*)data_00710278) sead::SafeString("Link_DamBiri");
    new ((void*)data_00710290) sead::SafeString("Link_WaitQ");
    new ((void*)data_007102A8) sead::SafeString("Link_DamBoyon");
    new ((void*)data_007102C0) sead::SafeString("Link_DamSwimF");
    new ((void*)data_007102D8) sead::SafeString("Link_DamSwimB");
    new ((void*)data_007102F0) sead::SafeString("Link_FMhold");
    new ((void*)data_00710308) sead::SafeString("Link_LLhold");
    new ((void*)data_00710320) sead::SafeString("Link_LLstruggle");
    new ((void*)data_00710338) sead::SafeString("Link_LLswallowSt");
    new ((void*)data_00710350) sead::SafeString("Link_Drown");
    new ((void*)data_00710368) sead::SafeString("Link_FallSand");
    new ((void*)data_00710380) sead::SafeString("Link_FallLava");
    new ((void*)data_00710398) sead::SafeString("Link_WaitAtoB");
    new ((void*)data_007103B0) sead::SafeString("Link_WaitB");
    new ((void*)data_007103C8) sead::SafeString("Link_Die");
    new ((void*)data_007103E0) sead::SafeString("Link_DieSt");
    new ((void*)data_007103F8) sead::SafeString("Link_DieEd");
    new ((void*)data_00710410) sead::SafeString("Link_Revive");
    new ((void*)data_00710428) sead::SafeString("Link_DieRental");
    new ((void*)data_00710440) sead::SafeString("Link_GrabP");
    new ((void*)data_00710458) sead::SafeString("Link_GrabP");
    new ((void*)data_00710470) sead::SafeString("Link_GrabUp");
    new ((void*)data_00710488) sead::SafeString("Link_GrabWait");
    new ((void*)data_007104A0) sead::SafeString("Link_GrabThrow");
    new ((void*)data_007104B8) sead::SafeString("Link_GrabHeavy");
    new ((void*)data_007104D0) sead::SafeString("Link_GrabReady");
    new ((void*)data_007104E8) sead::SafeString("Link_GrabHeavyUp");
    new ((void*)data_00710500) sead::SafeString("Link_WaitPushPull");
    new ((void*)data_00710518) sead::SafeString("Link_WaitPushGrave");
    new ((void*)data_00710530) sead::SafeString("Link_WalkPush");
    new ((void*)data_00710548) sead::SafeString("Link_WalkPull");
    new ((void*)data_00710560) sead::SafeString("Link_Swim");
    new ((void*)data_00710578) sead::SafeString("Link_SwimWait");
    new ((void*)data_00710590) sead::SafeString("Link_SwimDive");
    new ((void*)data_007105A8) sead::SafeString("Link_SwimLand");
    new ((void*)data_007105C0) sead::SafeString("Link_SwimDrift");
    new ((void*)data_007105D8) sead::SafeString("Link_PDashReady");
    new ((void*)data_007105F0) sead::SafeString("Link_PDash");
    new ((void*)data_00710608) sead::SafeString("Link_PDashCrash");
    new ((void*)data_00710620) sead::SafeString("Link_PDashBrake");
    new ((void*)data_00710638) sead::SafeString("Link_PDashStagger");
    new ((void*)data_00710650) sead::SafeString("Link_UnlockA");
    new ((void*)data_00710668) sead::SafeString("Link_UnlockB");
    new ((void*)data_00710680) sead::SafeString("Link_ItemGetA");
    new ((void*)data_00710698) sead::SafeString("Link_ItemGetA");
    new ((void*)data_007106B0) sead::SafeString("Link_ItemGetB");
    new ((void*)data_007106C8) sead::SafeString("Link_ItemGetW");
    new ((void*)data_007106E0) sead::SafeString("Link_WaitTelepathy");
    new ((void*)data_007106F8) sead::SafeString("Link_Dance");
    new ((void*)data_00710710) sead::SafeString("Link_TurnBack");
    new ((void*)data_00710728) sead::SafeString("Link_Kandelaar");
    new ((void*)data_00710740) sead::SafeString("Link_Net");
    new ((void*)data_00710758) sead::SafeString("Link_BottleDrink");
    new ((void*)data_00710770) sead::SafeString("Link_BottleRelease");
    new ((void*)data_00710788) sead::SafeString("Link_Bell");
    new ((void*)data_007107A0) sead::SafeString("Link_BellMiss");
    new ((void*)data_007107B8) sead::SafeString("Link_BroomRide");
    new ((void*)data_007107D0) sead::SafeString("Link_BroomWait");
    new ((void*)data_007107E8) sead::SafeString("Link_BroomTransfer");
    new ((void*)data_00710800) sead::SafeString("Link_BroomLandA");
    new ((void*)data_00710818) sead::SafeString("Link_BombSet");
    new ((void*)data_00710830) sead::SafeString("Link_HintGlasses");
    new ((void*)data_00710848) sead::SafeString("Link_ThrowFruit");
    new ((void*)data_00710860) sead::SafeString("Link_PaintIn");
    new ((void*)data_00710878) sead::SafeString("Link_PaintOutL");
    new ((void*)data_00710890) sead::SafeString("Link_PaintOutR");
    new ((void*)data_007108A8) sead::SafeString("Link_PaintOut");
    new ((void*)data_007108C0) sead::SafeString("Link_PaintOutDown");
    new ((void*)data_007108D8) sead::SafeString("Link_AppleBite");
    new ((void*)data_007108F0) sead::SafeString("Link_Sheathe");
    new ((void*)data_00710908) sead::SafeString("Link_Skyward");
    new ((void*)data_00710920) sead::SafeString("Link_Read");
    new ((void*)data_00710938) sead::SafeString("Link_Warp");
    new ((void*)data_00710950) sead::SafeString("Link_PickUp");
    new ((void*)data_00710968) sead::SafeString("Link_Beckon");
    new ((void*)data_00710980) sead::SafeString("Link_Pull");
    new ((void*)data_00710998) sead::SafeString("Link_WaitCross");
    new ((void*)data_007109B0) sead::SafeString("Link_WaitCrossS");
    new ((void*)data_007109C8) sead::SafeString("Link_WaitCrossEd");
    new ((void*)data_007109E0) sead::SafeString("Link_WaitCrossSEd");
    new ((void*)data_007109F8) sead::SafeString("Link_Dejected");
    new ((void*)data_00710A10) sead::SafeString("Link_Sad");
    new ((void*)data_00710A28) sead::SafeString("Link_Talk");
    new ((void*)data_00710A40) sead::SafeString("Link_LookAround");
    new ((void*)data_00710A58) sead::SafeString("Link_SwingBat");
    new ((void*)data_00710A70) sead::SafeString("Link_SwingBatReturn");
    new ((void*)data_00710A88) sead::SafeString("Link_SwingBatWait");
    new ((void*)data_00710AA0) sead::SafeString("Link_SwingBatFollow");
    new ((void*)data_00710AB8) sead::SafeString("Link_MSdraw");
    new ((void*)data_00710AD0) sead::SafeString("Link_MSdrawWait");
    new ((void*)data_00710AE8) sead::SafeString("Link_KnockDown");
    new ((void*)data_00710B00) sead::SafeString("Link_BedSleep");
    new ((void*)data_00710B18) sead::SafeString("Link_BedStandUp");
    new ((void*)data_00710B30) sead::SafeString("Link_BedSurprise");
    new ((void*)data_00710B48) sead::SafeString("Link_BedWake");
    new ((void*)data_00710B60) sead::SafeString("Link_BedWakeWait");
    new ((void*)data_00710B78) sead::SafeString("Link_TouchPicture");
    new ((void*)data_00710B90) sead::SafeString("Link_TouchPictureWait");
    new ((void*)data_00710BA8) sead::SafeString("Link_Encounter");
    new ((void*)data_00710BC0) sead::SafeString("Link_EncounterWait");
    new ((void*)data_00710BD8) sead::SafeString("Link_Surprise");
    new ((void*)data_00710BF0) sead::SafeString("Link_Down");
    new ((void*)data_00710C08) sead::SafeString("Link_StandUp");
    new ((void*)data_00710C20) sead::SafeString("Link_MSreplace");
    new ((void*)data_00710C38) sead::SafeString("Link_MMabsorb");
    new ((void*)data_00710C50) sead::SafeString("Link_KnockDownGuri");
    new ((void*)data_00710C68) sead::SafeString("Link_Smile");
    new ((void*)data_00710C80) sead::SafeString("Link_SmileWait");
    new ((void*)data_00710C98) sead::SafeString("Link_WaitTriForce");
    __aeabi_atexit();
}

void initPlayerStateBowStatics()
{
    sPlayerStateBowTimeouts.mInfiniteLow = -1;
    sPlayerStateBowTimeouts.mInfiniteHigh = -1;
    sPlayerStateBowTimeouts.mZeroLow = 0;
    sPlayerStateBowTimeouts.mZeroHigh = 0;
    data_00796424 = 1.0f;
    data_00796428 = 0.0f;
    data_0079642C = 0.0f;
    data_00796430 = 1.0f;
    data_00796434 = 0.0f;
    data_00796438 = 0.6f;
    data_0079643C = 0.5f;
    data_00796440 = 0.0f;
    data_00796444 = 0.0f;
    data_00796448 = -0.3f;
    sBowSideArrowAngle = degToAngle(10.0f);
}

void initArrowPaneNames45()
{
    sArrowPanes45Timeouts.mInfiniteLow = -1;
    sArrowPanes45Timeouts.mInfiniteHigh = -1;
    sArrowPanes45Timeouts.mZeroLow = 0;
    sArrowPanes45Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames45) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796514) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079651C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796524) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initPlayerStateMgrStatics()
{
    sPlayerStateMgrTimeouts.mInfiniteLow = -1;
    sPlayerStateMgrTimeouts.mInfiniteHigh = -1;
    sPlayerStateMgrTimeouts.mZeroLow = 0;
    sPlayerStateMgrTimeouts.mZeroHigh = 0;
    new ((void*)sPlayerStateMgrArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796554) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079655C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796564) sead::SafeString("N_ArrowR_00");
    new ((void*)data_007111B0) sead::SafeString("State_Wait");
    new ((void*)data_007111C0) sead::SafeString("State_Move");
    new ((void*)data_007111D0) sead::SafeString("State_Jump");
    new ((void*)data_007111E0) sead::SafeString("State_KokkoJump");
    new ((void*)data_007111F0) sead::SafeString("State_HammerJump");
    new ((void*)data_00711200) sead::SafeString("State_HammerJumpBig");
    new ((void*)data_00711210) sead::SafeString("State_HammerJumpBigLanding");
    new ((void*)data_00711220) sead::SafeString("State_Landing");
    new ((void*)data_00711230) sead::SafeString("State_Flutter");
    new ((void*)data_00711240) sead::SafeString("State_DashStagger");
    new ((void*)data_00711250) sead::SafeString("State_IceStagger");
    new ((void*)data_00711260) sead::SafeString("State_DamageNormalF");
    new ((void*)data_00711270) sead::SafeString("State_DamageNormalB");
    new ((void*)data_00711280) sead::SafeString("State_DamageMiddleF");
    new ((void*)data_00711290) sead::SafeString("State_DamageMiddleB");
    new ((void*)data_007112A0) sead::SafeString("State_DamageBigF");
    new ((void*)data_007112B0) sead::SafeString("State_DamageBigB");
    new ((void*)data_007112C0) sead::SafeString("State_DamageFall");
    new ((void*)data_007112D0) sead::SafeString("State_DamageDrown");
    new ((void*)data_007112E0) sead::SafeString("State_DamageSandDrown");
    new ((void*)data_007112F0) sead::SafeString("State_DamageLavaFall");
    new ((void*)data_00711300) sead::SafeString("State_DamageBiriBiri");
    new ((void*)data_00711310) sead::SafeString("State_DamagePiyori");
    new ((void*)data_00711320) sead::SafeString("State_DamageBoyoyon");
    new ((void*)data_00711330) sead::SafeString("State_DamageFirePillar");
    new ((void*)data_00711340) sead::SafeString("State_DamageHammer");
    new ((void*)data_00711350) sead::SafeString("State_DamageTornade");
    new ((void*)data_00711360) sead::SafeString("State_DamageTornadeWait");
    new ((void*)data_00711370) sead::SafeString("State_DamageBoomerangPull");
    new ((void*)data_00711380) sead::SafeString("State_DamageSwimF");
    new ((void*)data_00711390) sead::SafeString("State_DamageSwimB");
    new ((void*)data_007113A0) sead::SafeString("State_DamageFireF");
    new ((void*)data_007113B0) sead::SafeString("State_DamageFireB");
    new ((void*)data_007113C0) sead::SafeString("State_DamageIce");
    new ((void*)data_007113D0) sead::SafeString("State_DamageGrab");
    new ((void*)data_007113E0) sead::SafeString("State_DamageGrabLikeLike");
    new ((void*)data_007113F0) sead::SafeString("State_DamageBelchLikeLike");
    new ((void*)data_00711400) sead::SafeString("State_DamageBelchLikeLikeUp");
    new ((void*)data_00711410) sead::SafeString("State_DamageChewUpLikeLike");
    new ((void*)data_00711420) sead::SafeString("State_DamageShield");
    new ((void*)data_00711430) sead::SafeString("State_DamageSceneChange");
    new ((void*)data_00711440) sead::SafeString("State_DamageLayerChange");
    new ((void*)data_00711450) sead::SafeString("State_CutRF");
    new ((void*)data_00711460) sead::SafeString("State_SwordBrace");
    new ((void*)data_00711470) sead::SafeString("State_SwordWalk");
    new ((void*)data_00711480) sead::SafeString("State_SwordCompete");
    new ((void*)data_00711490) sead::SafeString("State_SwordRolling");
    new ((void*)data_007114A0) sead::SafeString("State_SwordSpecialRolling");
    new ((void*)data_007114B0) sead::SafeString("State_SwordDrinkPurple");
    new ((void*)data_007114C0) sead::SafeString("State_ShieldUp");
    new ((void*)data_007114D0) sead::SafeString("State_ShieldWait");
    new ((void*)data_007114E0) sead::SafeString("State_FireShotWait");
    new ((void*)data_007114F0) sead::SafeString("State_FireShot");
    new ((void*)data_00711500) sead::SafeString("State_BowWait");
    new ((void*)data_00711510) sead::SafeString("State_BowShot");
    new ((void*)data_00711520) sead::SafeString("State_HammerWait");
    new ((void*)data_00711530) sead::SafeString("State_HammerAttack");
    new ((void*)data_00711540) sead::SafeString("State_HammerMiss");
    new ((void*)data_00711550) sead::SafeString("State_TornadeWait");
    new ((void*)data_00711560) sead::SafeString("State_TornadeAttack");
    new ((void*)data_00711570) sead::SafeString("State_TornadeFloat");
    new ((void*)data_00711580) sead::SafeString("State_TornadeWinded");
    new ((void*)data_00711590) sead::SafeString("State_TornadeLanding");
    new ((void*)data_007115A0) sead::SafeString("State_SwimWait");
    new ((void*)data_007115B0) sead::SafeString("State_SwimAccel");
    new ((void*)data_007115C0) sead::SafeString("State_SwimLand");
    new ((void*)data_007115D0) sead::SafeString("State_SwimDive");
    new ((void*)data_007115E0) sead::SafeString("State_SwimFlowing");
    new ((void*)data_007115F0) sead::SafeString("State_DashWait");
    new ((void*)data_00711600) sead::SafeString("State_DashShot");
    new ((void*)data_00711610) sead::SafeString("State_DashBreak");
    new ((void*)data_00711620) sead::SafeString("State_DashBreakUp");
    new ((void*)data_00711630) sead::SafeString("State_DashAttachWall");
    new ((void*)data_00711640) sead::SafeString("State_DashBrake");
    new ((void*)data_00711650) sead::SafeString("State_BoomerangWait");
    new ((void*)data_00711660) sead::SafeString("State_BoomerangShot");
    new ((void*)data_00711670) sead::SafeString("State_HookShotWait");
    new ((void*)data_00711680) sead::SafeString("State_HookShotShot");
    new ((void*)data_00711690) sead::SafeString("State_HookShotHooked");
    new ((void*)data_007116A0) sead::SafeString("State_HookShotGraspPull");
    new ((void*)data_007116B0) sead::SafeString("State_HookShotWaitPull");
    new ((void*)data_007116C0) sead::SafeString("State_HookShotAttachWall");
    new ((void*)data_007116D0) sead::SafeString("State_HookShotWaterSwitchPull");
    new ((void*)data_007116E0) sead::SafeString("State_SandRodWait");
    new ((void*)data_007116F0) sead::SafeString("State_SandRodShot");
    new ((void*)data_00711700) sead::SafeString("State_SandRodDestroy");
    new ((void*)data_00711710) sead::SafeString("State_IceRodWait");
    new ((void*)data_00711720) sead::SafeString("State_IceRodShot");
    new ((void*)data_00711730) sead::SafeString("State_StageIn");
    new ((void*)data_00711740) sead::SafeString("State_StageInFalling");
    new ((void*)data_00711750) sead::SafeString("State_StageInSwim");
    new ((void*)data_00711760) sead::SafeString("State_StageInTornadeJump");
    new ((void*)data_00711770) sead::SafeString("State_StageOut");
    new ((void*)data_00711780) sead::SafeString("State_StageOutFalling");
    new ((void*)data_00711790) sead::SafeString("State_StageOutTornade");
    new ((void*)data_007117A0) sead::SafeString("State_ZeldaScroll");
    new ((void*)data_007117B0) sead::SafeString("State_LayerScroll");
    new ((void*)data_007117C0) sead::SafeString("State_UraOmoteIn");
    new ((void*)data_007117D0) sead::SafeString("State_UraOmoteOut");
    new ((void*)data_007117E0) sead::SafeString("State_StairUpOut");
    new ((void*)data_007117F0) sead::SafeString("State_StairDownOut");
    new ((void*)data_00711800) sead::SafeString("State_StairUpIn");
    new ((void*)data_00711810) sead::SafeString("State_StairDownIn");
    new ((void*)data_00711820) sead::SafeString("State_PreWallIn");
    new ((void*)data_00711830) sead::SafeString("State_PreWallOut");
    new ((void*)data_00711840) sead::SafeString("State_PreWallOutForce");
    new ((void*)data_00711850) sead::SafeString("State_PreWallOutForceDamege");
    new ((void*)data_00711860) sead::SafeString("State_Grab");
    new ((void*)data_00711870) sead::SafeString("State_ReverseGrab");
    new ((void*)data_00711880) sead::SafeString("State_Lift");
    new ((void*)data_00711890) sead::SafeString("State_Throw");
    new ((void*)data_007118A0) sead::SafeString("State_CantGrab");
    new ((void*)data_007118B0) sead::SafeString("State_GrabHeavyWait");
    new ((void*)data_007118C0) sead::SafeString("State_GrabHeavyUp");
    new ((void*)data_007118D0) sead::SafeString("State_LiftAndThrow");
    new ((void*)data_007118E0) sead::SafeString("State_Grasp");
    new ((void*)data_007118F0) sead::SafeString("State_Push");
    new ((void*)data_00711900) sead::SafeString("State_Pull");
    new ((void*)data_00711910) sead::SafeString("State_GraspPull");
    new ((void*)data_00711920) sead::SafeString("State_WaitPull");
    new ((void*)data_00711930) sead::SafeString("State_OpenDoorSuccess");
    new ((void*)data_00711940) sead::SafeString("State_OpenDoorFailure");
    new ((void*)data_00711950) sead::SafeString("State_DoorMove");
    new ((void*)data_00711960) sead::SafeString("State_GetDemoBefore");
    new ((void*)data_00711970) sead::SafeString("State_GetDemoAnm");
    new ((void*)data_00711980) sead::SafeString("State_GetDemoMessage");
    new ((void*)data_00711990) sead::SafeString("State_OneAnm");
    new ((void*)data_007119A0) sead::SafeString("State_RailWalk");
    new ((void*)data_007119B0) sead::SafeString("State_Pullup");
    new ((void*)data_007119C0) sead::SafeString("State_TakeAlong");
    new ((void*)data_007119D0) sead::SafeString("State_TakeAlongBandolero");
    new ((void*)data_007119E0) sead::SafeString("State_WarpHoleOut");
    new ((void*)data_007119F0) sead::SafeString("State_WarpHoleIn");
    new ((void*)data_00711A00) sead::SafeString("State_WarpFloorOut");
    new ((void*)data_00711A10) sead::SafeString("State_WarpFloorIn");
    new ((void*)data_00711A20) sead::SafeString("State_WarpSagesOut");
    new ((void*)data_00711A30) sead::SafeString("State_WarpSagesIn");
    new ((void*)data_00711A40) sead::SafeString("State_BroomRide");
    new ((void*)data_00711A50) sead::SafeString("State_BroomWait");
    new ((void*)data_00711A60) sead::SafeString("State_BroomTransferOut");
    new ((void*)data_00711A70) sead::SafeString("State_BroomTransferIn");
    new ((void*)data_00711A80) sead::SafeString("State_BroomLandA");
    new ((void*)data_00711A90) sead::SafeString("State_CrossResult");
    new ((void*)data_00711AA0) sead::SafeString("State_DemoWalkToTarget");
    new ((void*)data_00711AB0) sead::SafeString("State_DemoNoMainGame");
    new ((void*)data_00711AC0) sead::SafeString("State_Talk");
    new ((void*)data_00711AD0) sead::SafeString("State_Read");
    new ((void*)data_00711AE0) sead::SafeString("State_Look");
    new ((void*)data_00711AF0) sead::SafeString("State_Check");
    new ((void*)data_00711B00) sead::SafeString("State_Touch");
    new ((void*)data_00711B10) sead::SafeString("State_AnmFromFlow");
    new ((void*)data_00711B20) sead::SafeString("State_FlowRailMove");
    new ((void*)data_00711B30) sead::SafeString("State_DieBefore");
    new ((void*)data_00711B40) sead::SafeString("State_DieAnm");
    new ((void*)data_00711B50) sead::SafeString("State_Resurge");
    new ((void*)data_00711B60) sead::SafeString("State_DieRental");
    new ((void*)data_00711B70) sead::SafeString("State_Ignite");
    new ((void*)data_00711B80) sead::SafeString("State_Insectnet");
    new ((void*)data_00711B90) sead::SafeString("State_BottleDrink");
    new ((void*)data_00711BA0) sead::SafeString("State_BottleBeeRelease");
    new ((void*)data_00711BB0) sead::SafeString("State_BottleRelease");
    new ((void*)data_00711BC0) sead::SafeString("State_RingBell");
    new ((void*)data_00711BD0) sead::SafeString("State_MissBell");
    new ((void*)data_00711BE0) sead::SafeString("State_BellWait");
    new ((void*)data_00711BF0) sead::SafeString("State_BombSet");
    new ((void*)data_00711C00) sead::SafeString("State_WearHintGlasses");
    new ((void*)data_00711C10) sead::SafeString("State_UseFruitDoron");
    new ((void*)data_00711C20) sead::SafeString("State_UseFruitDahlian");
    new ((void*)data_00711C30) sead::SafeString("State_EatApple");
    new ((void*)data_00711C40) sead::SafeString("State_WaitBottleMessage");
    new ((void*)data_00711C50) sead::SafeString("State_CheckKinsta");
    new ((void*)data_00711C60) sead::SafeString("State_BowLightWait");
    new ((void*)data_00711C70) sead::SafeString("State_BowLightShot");
    new ((void*)data_00711C80) sead::SafeString("State_RSStart");
    new ((void*)data_00711C90) sead::SafeString("State_RSWait");
    new ((void*)data_00711CA0) sead::SafeString("State_RSSwing");
    new ((void*)data_00711CB0) sead::SafeString("State_RSSwingInv");
    new ((void*)data_00711CC0) sead::SafeString("State_RSFollow");
    __aeabi_atexit();
}

void initTimeouts_005CA16C()
{
    sTimeouts_00711DC8.mInfiniteLow = -1;
    sTimeouts_00711DC8.mInfiniteHigh = -1;
    sTimeouts_00711DC8.mZeroLow = 0;
    sTimeouts_00711DC8.mZeroHigh = 0;
}

void initTimeouts_005CA198()
{
    sTimeouts_00711E08.mInfiniteLow = -1;
    sTimeouts_00711E08.mInfiniteHigh = -1;
    sTimeouts_00711E08.mZeroLow = 0;
    sTimeouts_00711E08.mZeroHigh = 0;
}

void initBgmMgrStatics()
{
    sBgmMgrTimeouts.mInfiniteLow = -1;
    sBgmMgrTimeouts.mInfiniteHigh = -1;
    sBgmMgrTimeouts.mZeroLow = 0;
    sBgmMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_005CA1F0()
{
    sTimeouts_00711F40.mInfiniteLow = -1;
    sTimeouts_00711F40.mInfiniteHigh = -1;
    sTimeouts_00711F40.mZeroLow = 0;
    sTimeouts_00711F40.mZeroHigh = 0;
}

void initTimeouts_005CA21C()
{
    sTimeouts_00712190.mInfiniteLow = -1;
    sTimeouts_00712190.mInfiniteHigh = -1;
    sTimeouts_00712190.mZeroLow = 0;
    sTimeouts_00712190.mZeroHigh = 0;
}

void initTimeouts_005CA248()
{
    sTimeouts_007121B0.mInfiniteLow = -1;
    sTimeouts_007121B0.mInfiniteHigh = -1;
    sTimeouts_007121B0.mZeroLow = 0;
    sTimeouts_007121B0.mZeroHigh = 0;
}

void initTimeouts_005CA274()
{
    sTimeouts_00712420.mInfiniteLow = -1;
    sTimeouts_00712420.mInfiniteHigh = -1;
    sTimeouts_00712420.mZeroLow = 0;
    sTimeouts_00712420.mZeroHigh = 0;
}

void initTimeouts_005CA2A0()
{
    sTimeouts_00712440.mInfiniteLow = -1;
    sTimeouts_00712440.mInfiniteHigh = -1;
    sTimeouts_00712440.mZeroLow = 0;
    sTimeouts_00712440.mZeroHigh = 0;
}

void initTimeouts_005CA2CC()
{
    sTimeouts_007124A8.mInfiniteLow = -1;
    sTimeouts_007124A8.mInfiniteHigh = -1;
    sTimeouts_007124A8.mZeroLow = 0;
    sTimeouts_007124A8.mZeroHigh = 0;
}

void initTimeouts_005CA2F8()
{
    sTimeouts_007124C8.mInfiniteLow = -1;
    sTimeouts_007124C8.mInfiniteHigh = -1;
    sTimeouts_007124C8.mZeroLow = 0;
    sTimeouts_007124C8.mZeroHigh = 0;
}

void initTagCameraFocusStatics()
{
    sTagCameraFocusTimeouts.mInfiniteLow = -1;
    sTagCameraFocusTimeouts.mInfiniteHigh = -1;
    sTagCameraFocusTimeouts.mZeroLow = 0;
    sTagCameraFocusTimeouts.mZeroHigh = 0;
    sTagCameraFocusActionSlotNames.mPtrNum = 0;
    sTagCameraFocusActionSlotNames.mPtrNumMax = 5;
    sTagCameraFocusActionSlotNames.mPtrs = (void**)data_007971D8;
    new ((void*)&sTagCameraFocusProfile) ActorProfile((s32)&createTagCameraFocus, cActorId_TagCameraFocus, "TagCameraFocus", (sead::PtrArrayImpl*)&sTagCameraFocusActionSlotNames, "\222\215\226\332\203\112\203\201\203\211\203\136\203\117" /* 注目カメラタグ */, NULL);
}

void initTagCameraTrailStatics()
{
    sTagCameraTrailTimeouts.mInfiniteLow = -1;
    sTagCameraTrailTimeouts.mInfiniteHigh = -1;
    sTagCameraTrailTimeouts.mZeroLow = 0;
    sTagCameraTrailTimeouts.mZeroHigh = 0;
    sTagCameraTrailActionSlotNames.mPtrNum = 0;
    sTagCameraTrailActionSlotNames.mPtrNumMax = 5;
    sTagCameraTrailActionSlotNames.mPtrs = (void**)data_00797910;
    new ((void*)&sTagCameraTrailProfile) ActorProfile((s32)&createTagCameraTrail, cActorId_TagCameraTrail, "TagCameraTrail", (sead::PtrArrayImpl*)&sTagCameraTrailActionSlotNames, "\203\214\201\133\203\213\222\307\217\135\203\112\203\201\203\211\203\136\203\117" /* レール追従カメラタグ */, NULL);
}

void initTagCaveSparkleStatics()
{
    sTagCaveSparkleTimeouts.mInfiniteLow = -1;
    sTagCaveSparkleTimeouts.mInfiniteHigh = -1;
    sTagCaveSparkleTimeouts.mZeroLow = 0;
    sTagCaveSparkleTimeouts.mZeroHigh = 0;
    sTagCaveSparkleActionSlotNames.mPtrNum = 0;
    sTagCaveSparkleActionSlotNames.mPtrNumMax = 5;
    sTagCaveSparkleActionSlotNames.mPtrs = (void**)data_00798048;
    new ((void*)&sTagCaveSparkleProfile) ActorProfile((s32)&createTagCaveSparkle, cActorId_TagCaveSparkle, "TagCaveSparkle", (sead::PtrArrayImpl*)&sTagCaveSparkleActionSlotNames, "\223\264\214\101\214\365\202\351\223\301\216\352\203\136\203\117" /* 洞窟光る特殊タグ */, NULL);
}

void initTagRupeeAppearStatics()
{
    sTagRupeeAppearTimeouts.mInfiniteLow = -1;
    sTagRupeeAppearTimeouts.mInfiniteHigh = -1;
    sTagRupeeAppearTimeouts.mZeroLow = 0;
    sTagRupeeAppearTimeouts.mZeroHigh = 0;
    sTagRupeeAppearActionSlotNames.mPtrNum = 0;
    sTagRupeeAppearActionSlotNames.mPtrNumMax = 5;
    sTagRupeeAppearActionSlotNames.mPtrs = (void**)data_0079A4CC;
    new ((void*)&sTagRupeeAppearProfile) ActorProfile((s32)&createTagRupeeAppear, cActorId_TagRupeeAppear, "TagRupeeAppear", (sead::PtrArrayImpl*)&sTagRupeeAppearActionSlotNames, "\203\213\203\163\201\133\217\157\214\273\203\174\203\103\203\223\203\147" /* ルピー出現ポイント */, NULL);
}

void initTagSoundPlayerStatics()
{
    sTagSoundPlayerTimeouts.mInfiniteLow = -1;
    sTagSoundPlayerTimeouts.mInfiniteHigh = -1;
    sTagSoundPlayerTimeouts.mZeroLow = 0;
    sTagSoundPlayerTimeouts.mZeroHigh = 0;
    sTagSoundPlayerActionSlotNames.mPtrNum = 0;
    sTagSoundPlayerActionSlotNames.mPtrNumMax = 5;
    sTagSoundPlayerActionSlotNames.mPtrs = (void**)data_0079AC64;
    new ((void*)&sTagSoundPlayerProfile) ActorProfile((s32)&createTagSoundPlayer, cActorId_TagSoundPlayer, "TagSoundPlayer", (sead::PtrArrayImpl*)&sTagSoundPlayerActionSlotNames, "\203\124\203\105\203\223\203\150\215\304\220\266\203\136\203\117" /* サウンド再生タグ */, NULL);
}

void initTagSwitchPauseStatics()
{
    sTagSwitchPauseTimeouts.mInfiniteLow = -1;
    sTagSwitchPauseTimeouts.mInfiniteHigh = -1;
    sTagSwitchPauseTimeouts.mZeroLow = 0;
    sTagSwitchPauseTimeouts.mZeroHigh = 0;
    sTagSwitchPauseActionSlotNames.mPtrNum = 0;
    sTagSwitchPauseActionSlotNames.mPtrNumMax = 5;
    sTagSwitchPauseActionSlotNames.mPtrs = (void**)data_0079AECC;
    new ((void*)&sTagSwitchPauseProfile) ActorProfile((s32)&createTagSwitchPause, cActorId_TagSwitchPause, "TagSwitchPause", (sead::PtrArrayImpl*)&sTagSwitchPauseActionSlotNames, "\203\130\203\103\203\142\203\140\212\304\216\213\203\136\203\117" /* スイッチ監視タグ */, NULL);
}

void initTagSwitchTimerStatics()
{
    sTagSwitchTimerTimeouts.mInfiniteLow = -1;
    sTagSwitchTimerTimeouts.mInfiniteHigh = -1;
    sTagSwitchTimerTimeouts.mZeroLow = 0;
    sTagSwitchTimerTimeouts.mZeroHigh = 0;
    sTagSwitchTimerActionSlotNames.mPtrNum = 0;
    sTagSwitchTimerActionSlotNames.mPtrNumMax = 5;
    sTagSwitchTimerActionSlotNames.mPtrs = (void**)data_0079B39C;
    new ((void*)&sTagSwitchTimerProfile) ActorProfile((s32)&createTagSwitchTimer, cActorId_TagSwitchTimer, "TagSwitchTimer", (sead::PtrArrayImpl*)&sTagSwitchTimerActionSlotNames, "\203\130\203\103\203\142\203\140\203\136\203\103\203\175\201\133\203\136\203\117" /* スイッチタイマータグ */, NULL);
}

void initTagTowerCameraStatics()
{
    sTagTowerCameraTimeouts.mInfiniteLow = -1;
    sTagTowerCameraTimeouts.mInfiniteHigh = -1;
    sTagTowerCameraTimeouts.mZeroLow = 0;
    sTagTowerCameraTimeouts.mZeroHigh = 0;
    sTagTowerCameraActionSlotNames.mPtrNumMax = 5;
    sTagTowerCameraActionSlotNames.mPtrs = (void**)data_0079B604;
    sTagTowerCameraActionSlotNames.mPtrNum = 0;
    new ((void*)&sTagTowerCameraProfile) ActorProfile((s32)&createTagTowerCamera, cActorId_TagTowerCamera, "TagTowerCamera", (sead::PtrArrayImpl*)&sTagTowerCameraActionSlotNames, "\223\203\203\112\203\201\203\211\203\136\203\117" /* 塔カメラタグ */, NULL);
    s32 angleX = degToAngle(30.0f);
    sTowerCameraParams[0].mAngleX = angleX;
    sTowerCameraParams[0].mTurnSpeed = degToAngle(1.5f);
    s32 slowAngle = degToAngle(100.0f);
    sTowerCameraParams[0].mSlowAngle = slowAngle;
    s32 oppositeSlowAngle = degToAngle(0.0f);
    sTowerCameraParams[0].mOppositeSlowAngle = oppositeSlowAngle;
    sTowerCameraParams[0].mAngleYOffset = 0;
    sTowerCameraParams[0].mBottomAngleY = 0;
    sTowerCameraParams[1].mAngleX = angleX;
    sTowerCameraParams[1].mTurnSpeed = degToAngle(5.0f);
    sTowerCameraParams[1].mAngleYOffset = (s32)(s32)0x80000000;
    sTowerCameraParams[1].mOppositeSlowAngle = oppositeSlowAngle;
    sTowerCameraParams[1].mSlowAngle = slowAngle;
    sTowerCameraParams[1].mBottomAngleY = (s32)(s32)0xA38E38E3;
}
