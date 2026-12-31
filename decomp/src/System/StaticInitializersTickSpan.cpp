#include "System/StaticInitializersTickSpan.hpp"

#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorFactories1C.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyDeguRockStates1.hpp"
#include "Actor/Boss/EnemyDeguRockStates2.hpp"
#include "Actor/Boss/EnemySandBossParts.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Actor/Boss/EnemyWirtBodyRound.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyBombZakoParts.hpp"
#include "Actor/Enemy/EnemyBuzzBlobParts.hpp"
#include "Actor/Enemy/EnemyDeadRock.hpp"
#include "Actor/Enemy/EnemyDeadRockStates.hpp"
#include "Actor/Enemy/EnemyDevilandParts.hpp"
#include "Actor/Enemy/EnemyGueldMan.hpp"
#include "Actor/Enemy/EnemyGueldManStates.hpp"
#include "Actor/Enemy/EnemyHockBock.hpp"
#include "Actor/Enemy/EnemyHockBockBullet.hpp"
#include "Actor/Enemy/EnemyMoldworm.hpp"
#include "Actor/Enemy/EnemyNuranuru.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Actor/Object/ObjMeganeLava.hpp"
#include "Collision/SweepQuery.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/GxCommands.hpp"
#include "Library/SndSoftwareReverbConstructorParts.hpp"
#include "Library/Sound/AdshrCurve.hpp"
#include "Library/Sound/ReverbFilterSize.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/WaveInfo.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays14.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays3.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticArrays6.hpp"
#include "System/StaticArrays9.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyBiriDefaultBaseScale;
extern f32 sEnemyBariDefaultBaseScale;
extern f32 sEnemyKatabariDefaultBaseScale;
extern f32 sEnemyKatabiriDefaultBaseScale;
extern f32 sEnemyGigabariDefaultBaseScale;
extern f32 sEnemyBombZakoDefaultBaseScale;
extern f32 sEnemyBuzzBlobDefaultBaseScale;
extern f32 sEnemyDeadRockDefaultBaseScale;
extern f32 sEnemyDeguRockDefaultBaseScale;
extern f32 sEnemyDevilandDefaultBaseScale;
extern f32 sEnemyGueldManDefaultBaseScale;
extern f32 sEnemyHockBockDefaultBaseScale;
extern f32 sEnemyHockBockBulletDefaultBaseScale;
extern f32 sEnemyIronBallDefaultBaseScale;
extern f32 sEnemyKyameronDefaultBaseScale;
extern f32 sEnemyLikeLikeDefaultBaseScale;
extern f32 sEnemyMoldwormDefaultBaseScale;
extern f32 sEnemyFireMoldwormDefaultBaseScale;
extern f32 sEnemyNuranuruDefaultBaseScale;
extern f32 sEnemySandBossDefaultBaseScale;
extern f32 sEnemyTektightDefaultBaseScale;
extern f32 sEnemyTogegomaDefaultBaseScale;
extern f32 sEnemyWirtBodyDefaultBaseScale;
extern f32 sEnemyUraWirtBodyDefaultBaseScale;
extern TimeoutConstants sTimeouts_00706D30;
extern TimeoutConstants sTimeouts_00706DA0;
extern TimeoutConstants sTimeouts_00706DB0;
extern TimeoutConstants sTimeouts_00706DE0;
extern TimeoutConstants sTimeouts_00706DF0;
extern TimeoutConstants sTimeouts_00708690;
extern TimeoutConstants sTimeouts_007086A0;
extern TimeoutConstants sTimeouts_007086C0;
extern TimeoutConstants sArrowPanes30Timeouts;
extern TimeoutConstants sAreaEventTalkTimeouts;
extern TimeoutConstants sAreaFirstSaveTimeouts;
extern TimeoutConstants sTimeouts_007089D0;
extern TimeoutConstants sReactionDamageTimeouts;
extern s32 data_00709C7C;
extern TimeoutConstants sWallTracerTimeouts;
extern TimeoutConstants sKclShapeTimeouts;
extern TimeoutConstants sReactionWeaponNameTimeouts;
extern f32* sEnemyBiriBaseScale;
extern f32* sEnemyBariBaseScale;
extern f32* sEnemyKatabariBaseScale;
extern f32* sEnemyKatabiriBaseScale;
extern f32* sEnemyGigabariBaseScale;
extern TimeoutConstants sEnemyBiriTimeouts;
extern f32* sEnemyBombZakoBaseScale;
extern TimeoutConstants sEnemyBombZakoTimeouts;
extern f32* sEnemyBuzzBlobBaseScale;
extern TimeoutConstants sEnemyBuzzBlobTimeouts;
extern f32* sEnemyDeadRockBaseScale;
extern TimeoutConstants sEnemyDeadRockTimeouts;
extern TimeoutConstants sEnemyDeguRockTimeouts;
extern f32* sEnemyDevilandBaseScale;
extern TimeoutConstants sEnemyDevilandTimeouts;
extern f32* sEnemyGueldManBaseScale;
extern TimeoutConstants sEnemyGueldManTimeouts;
extern f32* sEnemyHockBockBaseScale;
extern f32* sEnemyHockBockBulletBaseScale;
extern s32 data_0070AA70;
extern TimeoutConstants sEnemyHockBockTimeouts;
extern f32* sEnemyIronBallBaseScale;
extern TimeoutConstants sEnemyIronBallTimeouts;
extern f32* sEnemyKyameronBaseScale;
extern TimeoutConstants sEnemyKyameronTimeouts;
extern TimeoutConstants sTimeouts_0070AC88;
extern f32* sEnemyLikeLikeBaseScale;
extern TimeoutConstants sEnemyLikeLikeTimeouts;
extern f32* sEnemyMoldwormBaseScale;
extern f32* sEnemyFireMoldwormBaseScale;
extern TimeoutConstants sEnemyMoldwormTimeouts;
extern f32* sEnemyNuranuruBaseScale;
extern TimeoutConstants sEnemyNuranuruTimeouts;
extern f32* sEnemySandBossBaseScale;
extern TimeoutConstants sEnemySandBossTimeouts;
extern TimeoutConstants sEnemySubModelTimeouts;
extern f32* sEnemyTektightBaseScale;
extern TimeoutConstants sEnemyTektightTimeouts;
extern f32* sEnemyTogegomaBaseScale;
extern TimeoutConstants sEnemyTogegomaTimeouts;
extern f32* sEnemyWirtBodyBaseScale;
extern f32* sEnemyUraWirtBodyBaseScale;
extern s32 data_0070B5A4;
extern s32 data_0070B5A8;
extern TimeoutConstants sEnemyWirtBodyTimeouts;
extern TimeoutConstants sLocatorSLinkTimeouts;
extern TimeoutConstants sTimeouts_00714EB8;
extern TimeoutConstants sTimeouts_00715098;
extern TimeoutConstants sTimeouts_007151C8;
extern TimeoutConstants sTimeouts_00715230;
extern TimeoutConstants sTickSpanTimeouts;
extern TimeoutConstants sTimeouts_00715470;
extern u8 data_0072AC6C[];
extern u8 data_0072AC74[];
extern u8 data_0072AC7C[];
extern ActionSlotNames sAreaEventTalkActionSlotNames;
extern u8 data_0072D838[];
extern ActorProfile sAreaEventTalkProfile;
extern u8 data_0072DA9C[];
extern u8 data_0072DAA4[];
extern u8 data_0072DAAC[];
extern ActionSlotNames sAreaFirstSaveActionSlotNames;
extern u8 data_0072E4A0[];
extern ActorProfile sAreaFirstSaveProfile;
extern u8 data_0072E704[];
extern u8 data_0072E70C[];
extern u8 data_0072E714[];
extern ActionSlotNames sEnemyBiriActionSlotNames;
extern u8 data_0073705C[];
extern ActorProfile sEnemyBiriProfile;
extern ActionSlotNames sEnemyBariActionSlotNames;
extern u8 data_007372C4[];
extern ActorProfile sEnemyBariProfile;
extern ActionSlotNames sEnemyKatabariActionSlotNames;
extern u8 data_0073752C[];
extern ActorProfile sEnemyKatabariProfile;
extern ActionSlotNames sEnemyKatabiriActionSlotNames;
extern u8 data_00737794[];
extern ActorProfile sEnemyKatabiriProfile;
extern ActionSlotNames sEnemyGigabariActionSlotNames;
extern u8 data_007379FC[];
extern ActorProfile sEnemyGigabariProfile;
extern u8 data_00737C60[];
extern u8 data_00737C68[];
extern u8 data_00737C70[];
extern u8 data_00737C78[];
extern u8 data_00737C80[];
extern u8 data_00737C88[];
extern u8 data_00737C90[];
extern u8 data_00737C98[];
extern ActionSlotNames sEnemyBombZakoActionSlotNames;
extern u8 data_00738208[];
extern ActorProfile sEnemyBombZakoProfile;
extern u8 data_0073846C[];
extern u8 data_00738474[];
extern u8 data_0073847C[];
extern ActionSlotNames sEnemyBuzzBlobActionSlotNames;
extern u8 data_007387D0[];
extern ActorProfile sEnemyBuzzBlobProfile;
extern ActionSlotNames sEnemyDeadRockActionSlotNames;
extern u8 data_00739B38[];
extern ActorProfile sEnemyDeadRockProfile;
extern u8 data_00739D9C[];
extern u8 data_00739DA4[];
extern u8 data_00739DAC[];
extern u8 data_00739DB4[];
extern u8 data_00739DBC[];
extern u8 data_00739DC4[];
extern u8 data_00739DCC[];
extern u8 data_00739DD4[];
extern u8 data_00739DE4[];
extern u8 data_00739DEC[];
extern ActionSlotNames sEnemyDeguRockActionSlotNames;
extern u8 data_0073A45C[];
extern ActorProfile sEnemyDeguRockProfile;
extern u8 data_0073A6C0[];
extern u8 data_0073A6C8[];
extern u8 data_0073A6D0[];
extern f32 data_0073A6F0;
extern f32 data_0073A6F4;
extern f32 data_0073A6F8;
extern u8 data_0073A728[];
extern u8 data_0073A730[];
extern u8 data_0073A738[];
extern u8 data_0073A740[];
extern u8 data_0073A748[];
extern u8 data_0073A750[];
extern u8 data_0073A758[];
extern u8 data_0073A760[];
extern u8 data_0073A768[];
extern u8 data_0073A770[];
extern u8 data_0073A778[];
extern u8 data_0073A780[];
extern u8 data_0073A788[];
extern u8 data_0073A790[];
extern u8 data_0073A798[];
extern u8 data_0073A7A0[];
extern u8 data_0073A7A8[];
extern u8 data_0073A7B0[];
extern u8 data_0073A7B8[];
extern u8 data_0073A7C0[];
extern u8 data_0073A7C8[];
extern u8 data_0073A7D0[];
extern u8 data_0073A7D8[];
extern u8 data_0073A7E0[];
extern u8 data_0073A7E8[];
extern u8 data_0073A7F0[];
extern u8 data_0073A7F8[];
extern u8 data_0073A800[];
extern u8 data_0073A808[];
extern u8 data_0073A810[];
extern u8 data_0073A818[];
extern u8 data_0073A820[];
extern u8 data_0073A830[];
extern u8 data_0073A888[];
extern u8 data_0073A890[];
extern u8 data_0073A898[];
extern u8 data_0073A8A0[];
extern u8 data_0073A8A8[];
extern u8 data_0073A8B0[];
extern u8 data_0073A8B8[];
extern u8 data_0073A8C0[];
extern u8 data_0073A8C8[];
extern u8 data_0073A8D0[];
extern u8 data_0073A8D8[];
extern u8 data_0073A8E0[];
extern u8 data_0073A8E8[];
extern u8 data_0073A8F0[];
extern u8 data_0073A8F8[];
extern u8 data_0073A900[];
extern u8 data_0073A908[];
extern u8 data_0073A910[];
extern u8 data_0073A918[];
extern u8 data_0073A920[];
extern u8 data_0073A928[];
extern u8 data_0073A930[];
extern u8 data_0073A938[];
extern u8 data_0073A940[];
extern u8 data_0073A948[];
extern u8 data_0073A950[];
extern u8 data_0073A958[];
extern u8 data_0073A960[];
extern u8 data_0073A968[];
extern u8 data_0073A970[];
extern u8 data_0073A978[];
extern ActionSlotNames sEnemyDevilandActionSlotNames;
extern u8 data_0073A98C[];
extern ActorProfile sEnemyDevilandProfile;
extern u8 data_0073ABF0[];
extern u8 data_0073ABF8[];
extern u8 data_0073AC00[];
extern u8 data_0073AC08[];
extern u8 data_0073AC10[];
extern u8 data_0073AC18[];
extern u8 data_0073AC20[];
extern u8 data_0073AC28[];
extern u8 data_0073AC30[];
extern ActionSlotNames sEnemyGueldManActionSlotNames;
extern u8 data_0073C8F8[];
extern ActorProfile sEnemyGueldManProfile;
extern u8 data_0073CB5C[];
extern u8 data_0073CB64[];
extern u8 data_0073CB6C[];
extern u8 data_0073CB74[];
extern u8 data_0073CB7C[];
extern u8 data_0073CB84[];
extern u8 data_0073CB8C[];
extern ActionSlotNames sEnemyHockBockActionSlotNames;
extern u8 data_0073E1E0[];
extern ActorProfile sEnemyHockBockProfile;
extern ActionSlotNames sEnemyHockBockBulletActionSlotNames;
extern u8 data_0073E448[];
extern ActorProfile sEnemyHockBockBulletProfile;
extern u8 data_0073E6AC[];
extern u8 data_0073E6B4[];
extern u8 data_0073E6BC[];
extern u8 data_0073E6C4[];
extern u8 data_0073E6CC[];
extern u8 data_0073E6DC[];
extern u8 data_0073E6E4[];
extern u8 data_0073E6EC[];
extern u8 data_0073E6F4[];
extern u8 data_0073E6FC[];
extern u8 data_0073E704[];
extern ActionSlotNames sEnemyIronBallActionSlotNames;
extern u8 data_0073ED84[];
extern ActorProfile sEnemyIronBallProfile;
extern ActionSlotNames sEnemyKyameronActionSlotNames;
extern u8 data_00741244[];
extern ActorProfile sEnemyKyameronProfile;
extern u8 data_007414A8[];
extern ActionSlotNames sEnemyLikeLikeActionSlotNames;
extern u8 data_007417E4[];
extern ActorProfile sEnemyLikeLikeProfile;
extern u8 data_00741A48[];
extern u8 data_00741A50[];
extern u8 data_00741A58[];
extern u8 data_00741A60[];
extern u8 data_00741A68[];
extern u8 data_00741A70[];
extern u8 data_00741A78[];
extern u8 data_00741A80[];
extern u8 data_00741A88[];
extern u8 data_00741A90[];
extern u8 data_00741A98[];
extern ActionSlotNames sEnemyMoldwormActionSlotNames;
extern u8 data_00742820[];
extern ActorProfile sEnemyMoldwormProfile;
extern ActionSlotNames sEnemyFireMoldwormActionSlotNames;
extern u8 data_00742A88[];
extern ActorProfile sEnemyFireMoldwormProfile;
extern u8 data_00742CEC[];
extern u8 data_00742CF4[];
extern u8 data_00742CFC[];
extern u8 data_00742D0C[];
extern u8 data_00742D14[];
extern u8 data_00742D1C[];
extern ActionSlotNames sEnemyNuranuruActionSlotNames;
extern u8 data_00742D78[];
extern ActorProfile sEnemyNuranuruProfile;
extern u8 data_00742FDC[];
extern u8 data_00742FE4[];
extern u8 data_00742FEC[];
extern u8 data_00742FF4[];
extern u8 data_00742FFC[];
extern u8 data_00743004[];
extern u8 data_0074300C[];
extern ActionSlotNames sEnemySandBossActionSlotNames;
extern u8 data_007464B4[];
extern ActorProfile sEnemySandBossProfile;
extern u8 data_00746718[];
extern u8 data_00746720[];
extern u8 data_00746728[];
extern u8 data_00746730[];
extern u8 data_00746738[];
extern u8 data_00746740[];
extern u8 data_00746748[];
extern u8 data_00746750[];
extern u8 data_00746758[];
extern u8 data_00746760[];
extern u8 data_00746768[];
extern u8 data_00746770[];
extern u8 data_00746778[];
extern u8 data_00746780[];
extern u8 data_00746788[];
extern u8 data_00746790[];
extern u8 data_00746798[];
extern u8 data_007467A0[];
extern u8 data_007467A8[];
extern u8 data_007467B0[];
extern u8 data_007467B8[];
extern u8 data_007467C0[];
extern u8 data_007467C8[];
extern u8 data_007467D0[];
extern u8 data_007467D8[];
extern u8 data_007467E0[];
extern u8 data_007467E8[];
extern ActionSlotNames sEnemyTektightActionSlotNames;
extern u8 data_0074CB00[];
extern ActorProfile sEnemyTektightProfile;
extern u8 data_0074CD64[];
extern u8 data_0074CD6C[];
extern u8 data_0074CD74[];
extern u8 data_0074CD7C[];
extern u8 data_0074CD84[];
extern u8 data_0074CD8C[];
extern u8 data_0074CD94[];
extern u8 data_0074CD9C[];
extern ActionSlotNames sEnemyTogegomaActionSlotNames;
extern u8 data_0074D10C[];
extern ActorProfile sEnemyTogegomaProfile;
extern u8 data_0074D3AC[];
extern u8 data_0074D3B4[];
extern u8 data_0074D3BC[];
extern u8 data_0074D3C4[];
extern u8 data_0074D3CC[];
extern u8 data_0074D3D4[];
extern u8 data_0074D3DC[];
extern u8 data_0074D3E4[];
extern u8 data_0074D3EC[];
extern u8 data_0074D3F4[];
extern u8 data_0074D3FC[];
extern u8 data_0074D404[];
extern u8 data_0074D40C[];
extern u8 data_0074D414[];
extern u8 data_0074D41C[];
extern u8 data_0074D424[];
extern u8 data_0074D42C[];
extern u8 data_0074D434[];
extern s32 data_0074D43C;
extern const char* data_0074D440;
extern u8 data_0074D44C[];
extern ActionSlotNames sEnemyWirtBodyActionSlotNames;
extern u8 data_0074D460[];
extern ActorProfile sEnemyWirtBodyProfile;
extern ActionSlotNames sEnemyUraWirtBodyActionSlotNames;
extern u8 data_0074D6C8[];
extern ActorProfile sEnemyUraWirtBodyProfile;
extern u8 data_0074D92C[];
extern u8 data_0074D934[];
extern u8 data_0074D93C[];
extern u8 data_0074D944[];
extern u8 data_0074D94C[];
extern u8 data_0074D954[];
extern u8 data_0074D95C[];
extern u8 data_0074D964[];
extern u8 data_0074D96C[];
extern u8 data_0074D974[];
extern u8 data_0074D97C[];
extern u8 data_0074D984[];

void initTickSpanStatics()
{
    sTickSpanTimeouts.mInfiniteLow = -1;
    sTickSpanTimeouts.mInfiniteHigh = -1;
    sTickSpanTimeouts.mZeroLow = 0;
    sTickSpanTimeouts.mZeroHigh = 0;
    (s32&)sTicksPerSecond = 0xFFB0FF0;
    data_0071545C = 0;
}

void initTimeouts_005B9628()
{
    sTimeouts_00715470.mInfiniteLow = -1;
    sTimeouts_00715470.mInfiniteHigh = -1;
    sTimeouts_00715470.mZeroLow = 0;
    sTimeouts_00715470.mZeroHigh = 0;
}

void initTimeouts_005B9654()
{
    sTimeouts_00714EB8.mInfiniteLow = -1;
    sTimeouts_00714EB8.mInfiniteHigh = -1;
    sTimeouts_00714EB8.mZeroLow = 0;
    sTimeouts_00714EB8.mZeroHigh = 0;
}

void initTimeouts_005B9680()
{
    sTimeouts_00715098.mInfiniteLow = -1;
    sTimeouts_00715098.mInfiniteHigh = -1;
    sTimeouts_00715098.mZeroLow = 0;
    sTimeouts_00715098.mZeroHigh = 0;
}

void initTimeouts_005B96AC()
{
    sTimeouts_00715230.mInfiniteLow = -1;
    sTimeouts_00715230.mInfiniteHigh = -1;
    sTimeouts_00715230.mZeroLow = 0;
    sTimeouts_00715230.mZeroHigh = 0;
}

void initTimeouts_005B96D8()
{
    sTimeouts_007151C8.mInfiniteLow = -1;
    sTimeouts_007151C8.mInfiniteHigh = -1;
    sTimeouts_007151C8.mZeroLow = 0;
    sTimeouts_007151C8.mZeroHigh = 0;
}

void initLocatorSLinkStatics()
{
    sLocatorSLinkTimeouts.mInfiniteLow = -1;
    sLocatorSLinkTimeouts.mInfiniteHigh = -1;
    sLocatorSLinkTimeouts.mZeroLow = 0;
    sLocatorSLinkTimeouts.mZeroHigh = 0;
    sLocatorRandom.init();
}

void initBankVelocityRegionStatics()
{
    sDefaultVelocityRegionAdshrCurve.mAttack = 0x7F;
    sDefaultVelocityRegionAdshrCurve.mDecay = 0x7F;
    sDefaultVelocityRegionAdshrCurve.mSustain = 0x7F;
    sDefaultVelocityRegionAdshrCurve.mHold = 0x7F;
    sDefaultVelocityRegionAdshrCurve.mRelease = 0x7F;
}

void initSoftwareReverbStatics()
{
    sDefaultReverbFilterSize.mCombLengths[0] = 0xBE0;
    sDefaultReverbFilterSize.mCombLengths[1] = 0xE60;
    sDefaultReverbFilterSize.mAllPassLength = 0x820;
}

void initFxReverbStatics()
{
    sDefaultNwReverbFilterSize.mCombLengths[0] = 0xBE0;
    sDefaultNwReverbFilterSize.mCombLengths[1] = 0xE60;
    sDefaultNwReverbFilterSize.mAllPassLength = 0x820;
}

void initTimeouts_005B979C()
{
    sTimeouts_00706D30.mInfiniteLow = -1;
    sTimeouts_00706D30.mInfiniteHigh = -1;
    sTimeouts_00706D30.mZeroLow = 0;
    sTimeouts_00706D30.mZeroHigh = 0;
}

void initTimeouts_005B97C8()
{
    sTimeouts_00706DA0.mInfiniteLow = -1;
    sTimeouts_00706DA0.mInfiniteHigh = -1;
    sTimeouts_00706DA0.mZeroLow = 0;
    sTimeouts_00706DA0.mZeroHigh = 0;
}

void initTimeouts_005B97F4()
{
    sTimeouts_00706DB0.mInfiniteLow = -1;
    sTimeouts_00706DB0.mInfiniteHigh = -1;
    sTimeouts_00706DB0.mZeroLow = 0;
    sTimeouts_00706DB0.mZeroHigh = 0;
}

void initTimeouts_005B9820()
{
    sTimeouts_00706DE0.mInfiniteLow = -1;
    sTimeouts_00706DE0.mInfiniteHigh = -1;
    sTimeouts_00706DE0.mZeroLow = 0;
    sTimeouts_00706DE0.mZeroHigh = 0;
}

void initTimeouts_005B984C()
{
    sTimeouts_00706DF0.mInfiniteLow = -1;
    sTimeouts_00706DF0.mInfiniteHigh = -1;
    sTimeouts_00706DF0.mZeroLow = 0;
    sTimeouts_00706DF0.mZeroHigh = 0;
}

void initTimeouts_005B9878()
{
    sTimeouts_00708690.mInfiniteLow = -1;
    sTimeouts_00708690.mInfiniteHigh = -1;
    sTimeouts_00708690.mZeroLow = 0;
    sTimeouts_00708690.mZeroHigh = 0;
}

void initTimeouts_005B98A4()
{
    sTimeouts_007086A0.mInfiniteLow = -1;
    sTimeouts_007086A0.mInfiniteHigh = -1;
    sTimeouts_007086A0.mZeroLow = 0;
    sTimeouts_007086A0.mZeroHigh = 0;
}

void initTimeouts_005B98D0()
{
    sTimeouts_007086C0.mInfiniteLow = -1;
    sTimeouts_007086C0.mInfiniteHigh = -1;
    sTimeouts_007086C0.mZeroLow = 0;
    sTimeouts_007086C0.mZeroHigh = 0;
}

void initArrowPaneNames30()
{
    sArrowPanes30Timeouts.mInfiniteLow = -1;
    sArrowPanes30Timeouts.mInfiniteHigh = -1;
    sArrowPanes30Timeouts.mZeroLow = 0;
    sArrowPanes30Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames30) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0072AC6C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0072AC74) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0072AC7C) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initAreaEventTalkStatics()
{
    sAreaEventTalkTimeouts.mInfiniteLow = -1;
    sAreaEventTalkTimeouts.mInfiniteHigh = -1;
    sAreaEventTalkTimeouts.mZeroLow = 0;
    sAreaEventTalkTimeouts.mZeroHigh = 0;
    new ((void*)sAreaEventTalkArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0072DA9C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0072DAA4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0072DAAC) sead::SafeString("N_ArrowR_00");
    sAreaEventTalkActionSlotNames.mPtrNum = 0;
    sAreaEventTalkActionSlotNames.mPtrNumMax = 5;
    sAreaEventTalkActionSlotNames.mPtrs = (void**)data_0072D838;
    new ((void*)&sAreaEventTalkProfile) ActorProfile((s32)&createAreaEventTalk, cActorId_AreaEventTalk, "AreaEventTalk", (sead::PtrArrayImpl*)&sAreaEventTalkActionSlotNames, "\211\357\230\142\203\107\203\212\203\101" /* 会話エリア */, NULL);
}

void initAreaFirstSaveStatics()
{
    sAreaFirstSaveTimeouts.mInfiniteLow = -1;
    sAreaFirstSaveTimeouts.mInfiniteHigh = -1;
    sAreaFirstSaveTimeouts.mZeroLow = 0;
    sAreaFirstSaveTimeouts.mZeroHigh = 0;
    new ((void*)sAreaFirstSaveArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0072E704) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0072E70C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0072E714) sead::SafeString("N_ArrowR_00");
    sAreaFirstSaveActionSlotNames.mPtrNum = 0;
    sAreaFirstSaveActionSlotNames.mPtrNumMax = 5;
    sAreaFirstSaveActionSlotNames.mPtrs = (void**)data_0072E4A0;
    new ((void*)&sAreaFirstSaveProfile) ActorProfile((s32)&createAreaFirstSave, cActorId_AreaFirstSave, "AreaFirstSave", (sead::PtrArrayImpl*)&sAreaFirstSaveActionSlotNames, "\217\211\211\361\203\132\201\133\203\165\203\107\203\212\203\101" /* 初回セーブエリア */, NULL);
}

void initTimeouts_005B9C64()
{
    sTimeouts_007089D0.mInfiniteLow = -1;
    sTimeouts_007089D0.mInfiniteHigh = -1;
    sTimeouts_007089D0.mZeroLow = 0;
    sTimeouts_007089D0.mZeroHigh = 0;
}

void initReactionDamageStatics()
{
    sReactionDamageTimeouts.mInfiniteLow = -1;
    sReactionDamageTimeouts.mInfiniteHigh = -1;
    sReactionDamageTimeouts.mZeroLow = 0;
    sReactionDamageTimeouts.mZeroHigh = 0;
}

void initWallTracerStatics()
{
    sWallTracerTimeouts.mInfiniteLow = -1;
    sWallTracerTimeouts.mInfiniteHigh = -1;
    sWallTracerTimeouts.mZeroLow = 0;
    sWallTracerTimeouts.mZeroHigh = 0;
    data_00709C7C = 0;
}

void initKclShapeStatics()
{
    f32 x;
    sKclShapeTimeouts.mInfiniteLow = -1;
    sKclShapeTimeouts.mInfiniteHigh = -1;
    sKclShapeTimeouts.mZeroLow = 0;
    sKclShapeTimeouts.mZeroHigh = 0;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    sKclSphereCenter.x = sead::Vector3f::zero.x;
    sKclSphereCenter.y = y;
    sKclSphereCenter.z = z;
    sKclSphereRadius = 0.0f;
    x = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    sKclLineStart.z = sead::Vector3f::zero.z;
    sKclLineStart.x = x;
    sKclLineStart.y = y2;
    *&sKclLineEnd = *&sead::Vector3f::ex;
}

void initReactionWeaponNameStatics()
{
    sReactionWeaponNameTimeouts.mInfiniteLow = -1;
    sReactionWeaponNameTimeouts.mInfiniteHigh = -1;
    sReactionWeaponNameTimeouts.mZeroLow = 0;
    sReactionWeaponNameTimeouts.mZeroHigh = 0;
}

void initEnemyBiriStatics()
{
    s32 shapes[4];
    sEnemyBiriTimeouts.mInfiniteLow = -1;
    sEnemyBiriTimeouts.mInfiniteHigh = -1;
    sEnemyBiriTimeouts.mZeroLow = 0;
    sEnemyBiriTimeouts.mZeroHigh = 0;
    sEnemyBiriActionSlotNames.mPtrs = (void**)data_0073705C;
    sEnemyBiriActionSlotNames.mPtrNumMax = 5;
    sEnemyBiriActionSlotNames.mPtrNum = 0;
    f32* sEnemyBiriBaseScale2 = sEnemyBiriBaseScale;
    if (!sEnemyBiriBaseScale2) sEnemyBiriBaseScale2 = &sEnemyBiriDefaultBaseScale;
    new ((void*)&sEnemyBiriProfile) ActorProfile((s32)&createEnemyBiri, cActorId_EnemyBiri, "EnemyBiri", (sead::PtrArrayImpl*)&sEnemyBiriActionSlotNames, "\203\162\203\212" /* ビリ */, sEnemyBiriBaseScale2);
    sEnemyBariActionSlotNames.mPtrNumMax = 5;
    sEnemyBariActionSlotNames.mPtrs = (void**)data_007372C4;
    sEnemyBariActionSlotNames.mPtrNum = 0;
    f32* sEnemyBariBaseScale2 = sEnemyBariBaseScale;
    if (!sEnemyBariBaseScale2) sEnemyBariBaseScale2 = &sEnemyBariDefaultBaseScale;
    new ((void*)&sEnemyBariProfile) ActorProfile((s32)&createEnemyBari, cActorId_EnemyBari, "EnemyBari", (sead::PtrArrayImpl*)&sEnemyBariActionSlotNames, "\203\157\203\212" /* バリ */, sEnemyBariBaseScale2);
    sEnemyKatabariActionSlotNames.mPtrNumMax = 5;
    sEnemyKatabariActionSlotNames.mPtrs = (void**)data_0073752C;
    sEnemyKatabariActionSlotNames.mPtrNum = 0;
    f32* sEnemyKatabariBaseScale2 = sEnemyKatabariBaseScale;
    if (!sEnemyKatabariBaseScale2) sEnemyKatabariBaseScale2 = &sEnemyKatabariDefaultBaseScale;
    new ((void*)&sEnemyKatabariProfile) ActorProfile((s32)&createEnemyKatabari, cActorId_EnemyKatabari, "EnemyKatabari", (sead::PtrArrayImpl*)&sEnemyKatabariActionSlotNames, "\203\157\203\212\203\112\203\136" /* バリカタ */, sEnemyKatabariBaseScale2);
    sEnemyKatabiriActionSlotNames.mPtrs = (void**)data_00737794;
    sEnemyKatabiriActionSlotNames.mPtrNumMax = 5;
    sEnemyKatabiriActionSlotNames.mPtrNum = 0;
    f32* sEnemyKatabiriBaseScale2 = sEnemyKatabiriBaseScale;
    if (!sEnemyKatabiriBaseScale2) sEnemyKatabiriBaseScale2 = &sEnemyKatabiriDefaultBaseScale;
    new ((void*)&sEnemyKatabiriProfile) ActorProfile((s32)&createEnemyKatabiri, cActorId_EnemyKatabiri, "EnemyKatabiri", (sead::PtrArrayImpl*)&sEnemyKatabiriActionSlotNames, "\203\162\203\212\203\112\203\136" /* ビリカタ */, sEnemyKatabiriBaseScale2);
    sEnemyGigabariActionSlotNames.mPtrNumMax = 5;
    sEnemyGigabariActionSlotNames.mPtrs = (void**)data_007379FC;
    sEnemyGigabariActionSlotNames.mPtrNum = 0;
    f32* sEnemyGigabariBaseScale2 = sEnemyGigabariBaseScale;
    if (!sEnemyGigabariBaseScale2) sEnemyGigabariBaseScale2 = &sEnemyGigabariDefaultBaseScale;
    new ((void*)&sEnemyGigabariProfile) ActorProfile((s32)&createEnemyGigabari, cActorId_EnemyGigabari, "EnemyGigabari", (sead::PtrArrayImpl*)&sEnemyGigabariActionSlotNames, "\203\115\203\113\203\157\203\212" /* ギガバリ */, sEnemyGigabariBaseScale2);
    new ((void*)sEnemyBiriAnimNames) sead::SafeString("wait00");
    new ((void*)data_00737C60) sead::SafeString("spark_st");
    new ((void*)data_00737C68) sead::SafeString("spark_md");
    new ((void*)data_00737C70) sead::SafeString("spark_ed");
    new ((void*)data_00737C78) sead::SafeString("damage");
    new ((void*)data_00737C80) sead::SafeString("dead_st");
    new ((void*)data_00737C88) sead::SafeString("dead_ed");
    new ((void*)data_00737C90) sead::SafeString("piyopiyo");
    new ((void*)data_00737C98) sead::SafeString("appear");
    sEnemyBariExtraOffset.x = 0.0f;
    sEnemyBariExtraOffset.y = 0.65f;
    sEnemyBariExtraOffset.z = -0.65f;
    sEnemyGigabariExtraOffset.x = 0.0f;
    sEnemyGigabariExtraOffset.y = 0.9f;
    sEnemyGigabariExtraOffset.z = -0.9f;
    field<u8>(shapes, 0x0) = 0;
    field<u8>(shapes, 0x1) = 0;
    field<u8>(shapes, 0x2) = 0;
    field<u8>(shapes, 0x3) = -1;
    field<u8>(shapes, 0x4) = -1;
    new ((void*)&sEnemyKatabiriParam) EnemyParam(0, 1, 0, 0, (EnemyShapeIndices*)shapes, 0xB);
    field<u8>(shapes, 0x8) = 0;
    field<u8>(shapes, 0x9) = 0;
    field<u8>(shapes, 0xA) = 0;
    field<u8>(shapes, 0xC) = 1;
    field<u8>(shapes, 0xB) = -1;
    new ((void*)&sEnemyKatabariParam) EnemyParam(0, 1, 0, 0, (EnemyShapeIndices*)((s32)shapes + 8), 0xB);
}

void initEnemyBombZakoStatics()
{
    EnemyShapeIndices shapes;
    sEnemyBombZakoTimeouts.mInfiniteLow = -1;
    sEnemyBombZakoTimeouts.mInfiniteHigh = -1;
    sEnemyBombZakoTimeouts.mZeroLow = 0;
    sEnemyBombZakoTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyBombZakoAnimNames) sead::SafeString("wait00");
    new ((void*)data_0073846C) sead::SafeString("hit00");
    new ((void*)data_00738474) sead::SafeString("hit00");
    new ((void*)data_0073847C) sead::SafeString("hit00");
    sEnemyBombZakoFloatStep = degToAngle(5.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyBombZakoParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
    sEnemyBombZakoActionSlotNames.mPtrNumMax = 5;
    sEnemyBombZakoActionSlotNames.mPtrs = (void**)data_00738208;
    sEnemyBombZakoActionSlotNames.mPtrNum = 0;
    f32* sEnemyBombZakoBaseScale2 = sEnemyBombZakoBaseScale;
    if (!sEnemyBombZakoBaseScale2) sEnemyBombZakoBaseScale2 = &sEnemyBombZakoDefaultBaseScale;
    new ((void*)&sEnemyBombZakoProfile) ActorProfile((s32)&createEnemyBombZako, cActorId_EnemyBombZako, "EnemyBombZako", (sead::PtrArrayImpl*)&sEnemyBombZakoActionSlotNames, "\203\173\203\200\203\125\203\122" /* ボムザコ */, sEnemyBombZakoBaseScale2);
}

void initEnemyBuzzBlobStatics()
{
    EnemyShapeIndices shapes;
    sEnemyBuzzBlobTimeouts.mInfiniteLow = -1;
    sEnemyBuzzBlobTimeouts.mInfiniteHigh = -1;
    sEnemyBuzzBlobTimeouts.mZeroLow = 0;
    sEnemyBuzzBlobTimeouts.mZeroHigh = 0;
    sEnemyBuzzBlobActionSlotNames.mPtrs = (void**)data_007387D0;
    sEnemyBuzzBlobActionSlotNames.mPtrNumMax = 5;
    sEnemyBuzzBlobActionSlotNames.mPtrNum = 0;
    f32* sEnemyBuzzBlobBaseScale2 = sEnemyBuzzBlobBaseScale;
    if (!sEnemyBuzzBlobBaseScale2) sEnemyBuzzBlobBaseScale2 = &sEnemyBuzzBlobDefaultBaseScale;
    new ((void*)&sEnemyBuzzBlobProfile) ActorProfile((s32)&createEnemyBuzzBlob, cActorId_EnemyBuzzBlob, "EnemyBuzzBlob", (sead::PtrArrayImpl*)&sEnemyBuzzBlobActionSlotNames, "\203\157\203\131\203\165\203\215\203\165" /* バズブロブ */, sEnemyBuzzBlobBaseScale2);
    sEnemyBuzzBlobTurnMax = degToAngle(1.5f);
    sEnemyBuzzBlobExtraOffset.x = 0.0f;
    sEnemyBuzzBlobExtraOffset.y = 0.4f;
    sEnemyBuzzBlobExtraOffset.z = -0.4f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 1;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyBuzzBlobParam) EnemyParam(1, 1, 0, 0, &shapes, 0xB);
}

void initEnemyDeadRockStatics()
{
    EnemyShapeIndices shapes;
    sEnemyDeadRockTimeouts.mInfiniteLow = -1;
    sEnemyDeadRockTimeouts.mInfiniteHigh = -1;
    sEnemyDeadRockTimeouts.mZeroLow = 0;
    sEnemyDeadRockTimeouts.mZeroHigh = 0;
    sEnemyDeadRockActionSlotNames.mPtrNumMax = 5;
    sEnemyDeadRockActionSlotNames.mPtrs = (void**)data_00739B38;
    sEnemyDeadRockActionSlotNames.mPtrNum = 0;
    f32* sEnemyDeadRockBaseScale2 = sEnemyDeadRockBaseScale;
    if (!sEnemyDeadRockBaseScale2) sEnemyDeadRockBaseScale2 = &sEnemyDeadRockDefaultBaseScale;
    new ((void*)&sEnemyDeadRockProfile) ActorProfile((s32)&createEnemyDeadRock, cActorId_EnemyDeadRock, "EnemyDeadRock", (sead::PtrArrayImpl*)&sEnemyDeadRockActionSlotNames, "\203\146\203\142\203\150\203\215\203\142\203\116" /* デッドロック */, sEnemyDeadRockBaseScale2);
    new ((void*)sEnemyDeadRockAnimNames) sead::SafeString("wait");
    new ((void*)data_00739D9C) sead::SafeString("run");
    new ((void*)data_00739DA4) sead::SafeString("stop");
    new ((void*)data_00739DAC) sead::SafeString("kyorokyoro");
    new ((void*)data_00739DB4) sead::SafeString("rock");
    new ((void*)data_00739DBC) sead::SafeString("shake");
    new ((void*)data_00739DC4) sead::SafeString("revive");
    new ((void*)data_00739DCC) sead::SafeString("dead");
    new ((void*)data_00739DD4) sead::SafeString("jitabata");
    new ((void*)sEnemyDeadRockMaterialAnimNames) sead::SafeString("DeadRock");
    new ((void*)data_00739DE4) sead::SafeString("rock");
    new ((void*)data_00739DEC) sead::SafeString("dead");
    sEnemyDeadRockTurnStep = degToAngle(16.0f);
    sEnemyDeadRockSpinSpeed = degToAngle(35.0f);
    sEnemyDeadRockSpinDeceleration = degToAngle(3.5f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyDeadRockParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
}

void initEnemyDeguRockStatics()
{
    EnemyShapeIndices shapes;
    sEnemyDeguRockTimeouts.mInfiniteLow = -1;
    sEnemyDeguRockTimeouts.mInfiniteHigh = -1;
    sEnemyDeguRockTimeouts.mZeroLow = 0;
    sEnemyDeguRockTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyDeguRockArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0073A6C0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0073A6C8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0073A6D0) sead::SafeString("N_ArrowR_00");
    sEnemyDeguRockShadowScale.x = 1.1f;
    sEnemyDeguRockShadowScale.y = 3.0f;
    sEnemyDeguRockShadowScale.z = 1.1f;
    sEnemyDeguRockNeckShadowScale.x = 2.2f;
    sEnemyDeguRockNeckShadowScale.y = 5.0f;
    sEnemyDeguRockNeckShadowScale.z = 2.2f;
    data_0073A6F0 = 2.0f;
    data_0073A6F4 = 5.0f;
    data_0073A6F8 = 2.0f;
    sEnemyDeguRockJumpTilt = degToAngle(-15.0f);
    sEnemyDeguRockLandTilt = degToAngle(0.0f);
    sEnemyDeguRockOpeningCameraOffset.x = 0.0f;
    sEnemyDeguRockOpeningCameraOffset.y = -3.0f;
    sEnemyDeguRockOpeningCameraOffset.z = -0.0f;
    sEnemyDeguRockEruptCameraOffset.x = 0.0f;
    sEnemyDeguRockEruptCameraOffset.y = -0.5f;
    sEnemyDeguRockEruptCameraOffset.z = -0.5f;
    sEnemyDeguRockJumpCameraOffset.x = 0.0f;
    sEnemyDeguRockJumpCameraOffset.y = 5.0f;
    sEnemyDeguRockJumpCameraOffset.z = 1.2f;
    sEnemyDeguRockSwingMinSpeed = degToAngle(1.0f);
    s32 swingAngle = degToAngle(10.0f);
    sEnemyDeguRockSwingMaxSpeed = swingAngle;
    sEnemyDeguRockSwingAngle = swingAngle;
    sEnemyDeguRockSwingEndAngle = degToAngle(5.0f);
    new ((void*)sEnemyDeguRockAnimNames) sead::SafeString("swim_wait");
    new ((void*)data_0073A728) sead::SafeString("swim");
    new ((void*)data_0073A730) sead::SafeString("swim_eruption");
    new ((void*)data_0073A738) sead::SafeString("opening_swim_up");
    new ((void*)data_0073A740) sead::SafeString("opening_swim_explosion_st");
    new ((void*)data_0073A748) sead::SafeString("opening_swim_explosion_md");
    new ((void*)data_0073A750) sead::SafeString("opening_swim_explosion_ed");
    new ((void*)data_0073A758) sead::SafeString("transform_swim_down");
    new ((void*)data_0073A760) sead::SafeString("transform_fly");
    new ((void*)data_0073A768) sead::SafeString("transform_touchdown");
    new ((void*)data_0073A770) sead::SafeString("wait");
    new ((void*)data_0073A778) sead::SafeString("walk");
    new ((void*)data_0073A780) sead::SafeString("swim_damage");
    new ((void*)data_0073A788) sead::SafeString("jump_st");
    new ((void*)data_0073A790) sead::SafeString("jump_md");
    new ((void*)data_0073A798) sead::SafeString("jump_ed");
    new ((void*)data_0073A7A0) sead::SafeString("attack_shell_st");
    new ((void*)data_0073A7A8) sead::SafeString("attack_shell_md");
    new ((void*)data_0073A7B0) sead::SafeString("attack_shell_ed");
    new ((void*)data_0073A7B8) sead::SafeString("attack_st");
    new ((void*)data_0073A7C0) sead::SafeString("attack_md");
    new ((void*)data_0073A7C8) sead::SafeString("attack_ed");
    new ((void*)data_0073A7D0) sead::SafeString("explosion_st");
    new ((void*)data_0073A7D8) sead::SafeString("explosion_loop");
    new ((void*)data_0073A7E0) sead::SafeString("explosion_md");
    new ((void*)data_0073A7E8) sead::SafeString("explosion_ed");
    new ((void*)data_0073A7F0) sead::SafeString("piyopiyo_st");
    new ((void*)data_0073A7F8) sead::SafeString("piyopiyo_md");
    new ((void*)data_0073A800) sead::SafeString("piyopiyo_ed");
    new ((void*)data_0073A808) sead::SafeString("turn45_l");
    new ((void*)data_0073A810) sead::SafeString("turn45_r");
    new ((void*)data_0073A818) sead::SafeString("end_st");
    new ((void*)data_0073A820) sead::SafeString("end_ed");
    new ((void*)sEnemyDeguRockMaterialAnimNames) sead::SafeString("DeguRock");
    new ((void*)sEnemyDeguRockLavaMaterialAnimNames) sead::SafeString("lava_off");
    new ((void*)data_0073A830) sead::SafeString("lava_on");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mAttack2 = 3;
    shapes.mBody2 = 3;
    new ((void*)&sEnemyDeguRockParam) EnemyParam("DeguRock", 0, 1, 0, &shapes, 0xB);
    sEnemyDeguRockActionSlotNames.mPtrs = (void**)data_0073A45C;
    sEnemyDeguRockActionSlotNames.mPtrNumMax = 5;
    sEnemyDeguRockActionSlotNames.mPtrNum = 0;
    f32* sEnemyDeguRockBaseScale2 = sEnemyDeguRockBaseScale;
    if (!sEnemyDeguRockBaseScale2) sEnemyDeguRockBaseScale2 = &sEnemyDeguRockDefaultBaseScale;
    new ((void*)&sEnemyDeguRockProfile) ActorProfile((s32)&createEnemyDeguRock, cActorId_584, "EnemyDeguRock", (sead::PtrArrayImpl*)&sEnemyDeguRockActionSlotNames, "\203\146\203\117\203\215\203\142\203\116" /* デグロック */, sEnemyDeguRockBaseScale2);
}

void initEnemyDevilandStatics()
{
    EnemyShapeIndices shapes;
    sEnemyDevilandTimeouts.mInfiniteLow = -1;
    sEnemyDevilandTimeouts.mInfiniteHigh = -1;
    sEnemyDevilandTimeouts.mZeroLow = 0;
    sEnemyDevilandTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyDevilandItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0073A888) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_0073A890) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0073A898) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_0073A8A0) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0073A8A8) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_0073A8B0) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_0073A8B8) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_0073A8C0) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0073A8C8) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_0073A8D0) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_0073A8D8) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_0073A8E0) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_0073A8E8) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_0073A8F0) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0073A8F8) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_0073A900) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0073A908) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_0073A910) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0073A918) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_0073A920) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0073A928) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_0073A930) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0073A938) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_0073A940) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0073A948) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_0073A950) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0073A958) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_0073A960) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0073A968) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_0073A970) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0073A978) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    new ((void*)sEnemyDevilandAnimNames) sead::SafeString("up");
    new ((void*)data_0073ABF0) sead::SafeString("wait");
    new ((void*)data_0073ABF8) sead::SafeString("wait_down");
    new ((void*)data_0073AC00) sead::SafeString("fire");
    new ((void*)data_0073AC08) sead::SafeString("damage");
    new ((void*)data_0073AC10) sead::SafeString("struggle");
    new ((void*)data_0073AC18) sead::SafeString("struggle_down");
    new ((void*)data_0073AC20) sead::SafeString("panic");
    new ((void*)data_0073AC28) sead::SafeString("jitabata");
    new ((void*)data_0073AC30) sead::SafeString("dead");
    sEnemyDevilandTurnSpeed = degToAngle(2.5f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mAttack2 = -1;
    shapes.mBody2 = -1;
    new ((void*)&sEnemyDevilandParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyDevilandActionSlotNames.mPtrs = (void**)data_0073A98C;
    sEnemyDevilandActionSlotNames.mPtrNumMax = 5;
    sEnemyDevilandActionSlotNames.mPtrNum = 0;
    f32* sEnemyDevilandBaseScale2 = sEnemyDevilandBaseScale;
    if (!sEnemyDevilandBaseScale2) sEnemyDevilandBaseScale2 = &sEnemyDevilandDefaultBaseScale;
    new ((void*)&sEnemyDevilandProfile) ActorProfile((s32)&createEnemyDeviland, cActorId_EnemyDeviland, "EnemyDeviland", (sead::PtrArrayImpl*)&sEnemyDevilandActionSlotNames, "\203\146\203\162\203\211\203\223\203\150" /* デビランド */, sEnemyDevilandBaseScale2);
}

void initEnemyGueldManStatics()
{
    EnemyShapeIndices shapes;
    sEnemyGueldManTimeouts.mInfiniteLow = -1;
    sEnemyGueldManTimeouts.mInfiniteHigh = -1;
    sEnemyGueldManTimeouts.mZeroLow = 0;
    sEnemyGueldManTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyGueldManAnimNames) sead::SafeString("walk");
    new ((void*)data_0073CB5C) sead::SafeString("damage");
    new ((void*)data_0073CB64) sead::SafeString("dead");
    new ((void*)data_0073CB6C) sead::SafeString("jitabata");
    new ((void*)data_0073CB74) sead::SafeString("run_st");
    new ((void*)data_0073CB7C) sead::SafeString("run_ed");
    new ((void*)data_0073CB84) sead::SafeString("hit");
    new ((void*)data_0073CB8C) sead::SafeString("piyopiyo");
    new ((void*)sEnemyGueldManMaterialAnimNames) sead::SafeString("GueldMan");
    sEnemyGueldManAppearTurnMax = degToAngle(5.0f);
    sEnemyGueldManFallTurnMax = degToAngle(3.0f);
    sEnemyGueldManRunTurnMax = degToAngle(6.0f);
    sEnemyGueldManExtraOffset.x = 0.0f;
    sEnemyGueldManExtraOffset.y = 0.4f;
    sEnemyGueldManExtraOffset.z = -0.7f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyGueldManParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyGueldManActionSlotNames.mPtrNumMax = 5;
    sEnemyGueldManActionSlotNames.mPtrs = (void**)data_0073C8F8;
    sEnemyGueldManActionSlotNames.mPtrNum = 0;
    f32* sEnemyGueldManBaseScale2 = sEnemyGueldManBaseScale;
    if (!sEnemyGueldManBaseScale2) sEnemyGueldManBaseScale2 = &sEnemyGueldManDefaultBaseScale;
    new ((void*)&sEnemyGueldManProfile) ActorProfile((s32)&createEnemyGueldMan, cActorId_EnemyGueldMan, "EnemyGueldMan", (sead::PtrArrayImpl*)&sEnemyGueldManActionSlotNames, "\203\121\203\213\203\150\203\175\203\223" /* ゲルドマン */, sEnemyGueldManBaseScale2);
}

void initEnemyHockBockStatics()
{
    EnemyShapeIndices bulletShapes;
    EnemyShapeIndices shapes;
    sEnemyHockBockTimeouts.mInfiniteLow = -1;
    sEnemyHockBockTimeouts.mInfiniteHigh = -1;
    sEnemyHockBockTimeouts.mZeroLow = 0;
    sEnemyHockBockTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyHockBockAnimNames) sead::SafeString("wait");
    new ((void*)data_0073E6AC) sead::SafeString("jump");
    new ((void*)data_0073E6B4) sead::SafeString("dead");
    new ((void*)data_0073E6BC) sead::SafeString("piyopiyo");
    new ((void*)data_0073E6C4) sead::SafeString("jitabata");
    new ((void*)data_0073E6CC) sead::SafeString("lift");
    new ((void*)sEnemyHockBockBodyAnimNames) sead::SafeString("wait_body");
    new ((void*)data_0073E6DC) sead::SafeString("jump_body");
    new ((void*)data_0073E6E4) sead::SafeString("dead_body");
    new ((void*)data_0073E6EC) sead::SafeString("piyopiyo_body");
    new ((void*)data_0073E6F4) sead::SafeString("jitabata_body");
    new ((void*)data_0073E6FC) sead::SafeString("lift_body");
    new ((void*)data_0073E704) sead::SafeString("bound");
    data_0070AA70 = degToAngle(15.0f);
    sEnemyHockBockTurnMax = degToAngle(3.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mAttack2 = -1;
    shapes.mBody2 = -1;
    new ((void*)&sEnemyHockBockParam) EnemyParam("HockBock_Head", 0, 1, 0, &shapes, 0xB);
    sEnemyHockBockActionSlotNames.mPtrNumMax = 5;
    sEnemyHockBockActionSlotNames.mPtrs = (void**)data_0073E1E0;
    sEnemyHockBockActionSlotNames.mPtrNum = 0;
    f32* sEnemyHockBockBaseScale2 = sEnemyHockBockBaseScale;
    if (!sEnemyHockBockBaseScale2) sEnemyHockBockBaseScale2 = &sEnemyHockBockDefaultBaseScale;
    new ((void*)&sEnemyHockBockProfile) ActorProfile((s32)&createEnemyHockBock, cActorId_EnemyHockBock, "EnemyHockBock", (sead::PtrArrayImpl*)&sEnemyHockBockActionSlotNames, "\203\172\203\142\203\116\203\173\203\142\203\116" /* ホックボック */, sEnemyHockBockBaseScale2);
    sEnemyHockBockBulletActionSlotNames.mPtrNumMax = 5;
    sEnemyHockBockBulletActionSlotNames.mPtrs = (void**)data_0073E448;
    sEnemyHockBockBulletActionSlotNames.mPtrNum = 0;
    f32* sEnemyHockBockBulletBaseScale2 = sEnemyHockBockBulletBaseScale;
    if (!sEnemyHockBockBulletBaseScale2) sEnemyHockBockBulletBaseScale2 = &sEnemyHockBockBulletDefaultBaseScale;
    new ((void*)&sEnemyHockBockBulletProfile) ActorProfile((s32)&createEnemyHockBockBullet, cActorId_EnemyHockBockBullet, "EnemyHockBockBullet", (sead::PtrArrayImpl*)&sEnemyHockBockBulletActionSlotNames, "\203\172\203\142\203\116\203\173\203\142\203\116\222\145" /* ホックボック弾 */, sEnemyHockBockBulletBaseScale2);
    sEnemyHockBockBulletOffset.x = 0.0f;
    sEnemyHockBockBulletOffset.y = 0.0f;
    sEnemyHockBockBulletOffset.z = 0.0f;
    bulletShapes.mAttack = 0;
    bulletShapes.mBody = 0;
    bulletShapes.mCollision = 0;
    bulletShapes.mAttack2 = -1;
    bulletShapes.mBody2 = -1;
    new ((void*)&sEnemyHockBockBulletParam) EnemyParam("HockBock_Body", 1, 1, 0, &bulletShapes, 0xB);
}

void initEnemyIronBallStatics()
{
    EnemyShapeIndices shapes;
    sEnemyIronBallTimeouts.mInfiniteLow = -1;
    sEnemyIronBallTimeouts.mInfiniteHigh = -1;
    sEnemyIronBallTimeouts.mZeroLow = 0;
    sEnemyIronBallTimeouts.mZeroHigh = 0;
    sEnemyIronBallActionSlotNames.mPtrNumMax = 5;
    sEnemyIronBallActionSlotNames.mPtrs = (void**)data_0073ED84;
    sEnemyIronBallActionSlotNames.mPtrNum = 0;
    f32* sEnemyIronBallBaseScale2 = sEnemyIronBallBaseScale;
    if (!sEnemyIronBallBaseScale2) sEnemyIronBallBaseScale2 = &sEnemyIronBallDefaultBaseScale;
    new ((void*)&sEnemyIronBallProfile) ActorProfile((s32)&createEnemyIronBall, cActorId_EnemyIronBall, "EnemyIronBall", (sead::PtrArrayImpl*)&sEnemyIronBallActionSlotNames, "\223\123\213\205" /* 鉄球 */, sEnemyIronBallBaseScale2);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyIronBallParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
}

void initEnemyKyameronStatics()
{
    EnemyShapeIndices shapes;
    sEnemyKyameronTimeouts.mInfiniteLow = -1;
    sEnemyKyameronTimeouts.mInfiniteHigh = -1;
    sEnemyKyameronTimeouts.mZeroLow = 0;
    sEnemyKyameronTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyKyameronAnimNames) sead::SafeString("wait");
    new ((void*)data_007414A8) sead::SafeString("appear");
    new ((void*)sEnemyKyameronMaterialAnimNames) sead::SafeString("Kyameron");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyKyameronParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyKyameronActionSlotNames.mPtrs = (void**)data_00741244;
    sEnemyKyameronActionSlotNames.mPtrNumMax = 5;
    sEnemyKyameronActionSlotNames.mPtrNum = 0;
    f32* sEnemyKyameronBaseScale2 = sEnemyKyameronBaseScale;
    if (!sEnemyKyameronBaseScale2) sEnemyKyameronBaseScale2 = &sEnemyKyameronDefaultBaseScale;
    new ((void*)&sEnemyKyameronProfile) ActorProfile((s32)&createEnemyKyameron, cActorId_EnemyKyameron, "EnemyKyameron", (sead::PtrArrayImpl*)&sEnemyKyameronActionSlotNames, "\203\114\203\203\203\201\203\215\203\223" /* キャメロン */, sEnemyKyameronBaseScale2);
}

void initTimeouts_005BBE1C()
{
    sTimeouts_0070AC88.mInfiniteLow = -1;
    sTimeouts_0070AC88.mInfiniteHigh = -1;
    sTimeouts_0070AC88.mZeroLow = 0;
    sTimeouts_0070AC88.mZeroHigh = 0;
}

void initEnemyLikeLikeStatics()
{
    EnemyShapeIndices shapes;
    sEnemyLikeLikeTimeouts.mInfiniteLow = -1;
    sEnemyLikeLikeTimeouts.mInfiniteHigh = -1;
    sEnemyLikeLikeTimeouts.mZeroLow = 0;
    sEnemyLikeLikeTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyLikeLikeAnimNames) sead::SafeString("walk");
    new ((void*)data_00741A48) sead::SafeString("eat_st");
    new ((void*)data_00741A50) sead::SafeString("eat_ed");
    new ((void*)data_00741A58) sead::SafeString("spit");
    new ((void*)data_00741A60) sead::SafeString("run");
    new ((void*)data_00741A68) sead::SafeString("damage");
    new ((void*)data_00741A70) sead::SafeString("piyopiyo");
    new ((void*)data_00741A78) sead::SafeString("jitabata");
    new ((void*)data_00741A80) sead::SafeString("swallow_st");
    new ((void*)data_00741A88) sead::SafeString("swallow_ed");
    new ((void*)data_00741A90) sead::SafeString("belch");
    new ((void*)data_00741A98) sead::SafeString("dead");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyLikeLikeParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
    sEnemyLikeLikeActionSlotNames.mPtrNumMax = 5;
    sEnemyLikeLikeActionSlotNames.mPtrs = (void**)data_007417E4;
    sEnemyLikeLikeActionSlotNames.mPtrNum = 0;
    f32* sEnemyLikeLikeBaseScale2 = sEnemyLikeLikeBaseScale;
    if (!sEnemyLikeLikeBaseScale2) sEnemyLikeLikeBaseScale2 = &sEnemyLikeLikeDefaultBaseScale;
    new ((void*)&sEnemyLikeLikeProfile) ActorProfile((s32)&createEnemyLikeLike, cActorId_EnemyLikeLike, "EnemyLikeLike", (sead::PtrArrayImpl*)&sEnemyLikeLikeActionSlotNames, "\203\211\203\103\203\116\203\211\203\103\203\116" /* ライクライク */, sEnemyLikeLikeBaseScale2);
}

void initEnemyMoldwormStatics()
{
    EnemyShapeIndices shapes;
    sEnemyMoldwormTimeouts.mInfiniteLow = -1;
    sEnemyMoldwormTimeouts.mInfiniteHigh = -1;
    sEnemyMoldwormTimeouts.mZeroLow = 0;
    sEnemyMoldwormTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyMoldwormModelNames) sead::SafeString("Moldworm1");
    new ((void*)data_00742CEC) sead::SafeString("Moldworm2");
    new ((void*)data_00742CF4) sead::SafeString("Moldworm3");
    new ((void*)data_00742CFC) sead::SafeString("Moldworm4");
    new ((void*)sEnemyMoldwormAnimNames) sead::SafeString("wait_1");
    new ((void*)data_00742D0C) sead::SafeString("damage");
    new ((void*)data_00742D14) sead::SafeString("wait_1");
    new ((void*)data_00742D1C) sead::SafeString("piyopiyo");
    new ((void*)sEnemyMoldwormDamageAnimNames) sead::SafeString("damage2");
    sEnemyMoldwormRollStep = degToAngle(2.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyMoldwormParam) EnemyParam(sEnemyMoldwormModelNames[0], 0, 1, 0, &shapes, 0xB);
    sEnemyMoldwormActionSlotNames.mPtrNumMax = 5;
    sEnemyMoldwormActionSlotNames.mPtrs = (void**)data_00742820;
    sEnemyMoldwormActionSlotNames.mPtrNum = 0;
    f32* sEnemyMoldwormBaseScale2 = sEnemyMoldwormBaseScale;
    if (!sEnemyMoldwormBaseScale2) sEnemyMoldwormBaseScale2 = &sEnemyMoldwormDefaultBaseScale;
    new ((void*)&sEnemyMoldwormProfile) ActorProfile((s32)&createEnemyMoldworm, cActorId_EnemyMoldworm, "EnemyMoldworm", (sead::PtrArrayImpl*)&sEnemyMoldwormActionSlotNames, "\203\202\203\213\203\150\203\101\201\133\203\200" /* モルドアーム */, sEnemyMoldwormBaseScale2);
    sEnemyFireMoldwormActionSlotNames.mPtrNumMax = 5;
    sEnemyFireMoldwormActionSlotNames.mPtrs = (void**)data_00742A88;
    sEnemyFireMoldwormActionSlotNames.mPtrNum = 0;
    f32* sEnemyFireMoldwormBaseScale2 = sEnemyFireMoldwormBaseScale;
    if (!sEnemyFireMoldwormBaseScale2) sEnemyFireMoldwormBaseScale2 = &sEnemyFireMoldwormDefaultBaseScale;
    new ((void*)&sEnemyFireMoldwormProfile) ActorProfile((s32)&createEnemyMoldworm, cActorId_EnemyFireMoldworm, "EnemyFireMoldworm", (sead::PtrArrayImpl*)&sEnemyFireMoldwormActionSlotNames, "\203\164\203\100\203\103\203\101\203\202\203\213\203\150\203\101\201\133\203\200" /* ファイアモルドアーム */, sEnemyFireMoldwormBaseScale2);
}

void initEnemyNuranuruStatics()
{
    EnemyShapeIndices shapes;
    sEnemyNuranuruTimeouts.mInfiniteLow = -1;
    sEnemyNuranuruTimeouts.mInfiniteHigh = -1;
    sEnemyNuranuruTimeouts.mZeroLow = 0;
    sEnemyNuranuruTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyNuranuruAnimNames) sead::SafeString("wait");
    new ((void*)data_00742FDC) sead::SafeString("walk");
    new ((void*)data_00742FE4) sead::SafeString("bomb_st");
    new ((void*)data_00742FEC) sead::SafeString("bomb_end");
    new ((void*)data_00742FF4) sead::SafeString("damage");
    new ((void*)data_00742FFC) sead::SafeString("jitabata");
    new ((void*)data_00743004) sead::SafeString("piyopiyo");
    new ((void*)data_0074300C) sead::SafeString("dead");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyNuranuruParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyNuranuruActionSlotNames.mPtrs = (void**)data_00742D78;
    sEnemyNuranuruActionSlotNames.mPtrNumMax = 5;
    sEnemyNuranuruActionSlotNames.mPtrNum = 0;
    f32* sEnemyNuranuruBaseScale2 = sEnemyNuranuruBaseScale;
    if (!sEnemyNuranuruBaseScale2) sEnemyNuranuruBaseScale2 = &sEnemyNuranuruDefaultBaseScale;
    new ((void*)&sEnemyNuranuruProfile) ActorProfile((s32)&createEnemyNuranuru, cActorId_EnemyNuranuru, "EnemyNuranuru", (sead::PtrArrayImpl*)&sEnemyNuranuruActionSlotNames, "\203\153\203\211\203\153\201\133\203\213" /* ヌラヌール */, sEnemyNuranuruBaseScale2);
}

void initEnemySandBossStatics()
{
    EnemyShapeIndices shapes;
    sEnemySandBossTimeouts.mInfiniteLow = -1;
    sEnemySandBossTimeouts.mInfiniteHigh = -1;
    sEnemySandBossTimeouts.mZeroLow = 0;
    sEnemySandBossTimeouts.mZeroHigh = 0;
    new ((void*)sEnemySandBossAnimNames) sead::SafeString("up");
    new ((void*)data_00746718) sead::SafeString("up_ed");
    new ((void*)data_00746720) sead::SafeString("down_st");
    new ((void*)data_00746728) sead::SafeString("down");
    new ((void*)data_00746730) sead::SafeString("wait");
    new ((void*)data_00746738) sead::SafeString("charge_st");
    new ((void*)data_00746740) sead::SafeString("charge");
    new ((void*)data_00746748) sead::SafeString("beam_st");
    new ((void*)data_00746750) sead::SafeString("beam");
    new ((void*)data_00746758) sead::SafeString("beam_ed");
    new ((void*)data_00746760) sead::SafeString("bear_st");
    new ((void*)data_00746768) sead::SafeString("bear");
    new ((void*)data_00746770) sead::SafeString("bear_ed");
    new ((void*)data_00746778) sead::SafeString("damage");
    new ((void*)data_00746780) sead::SafeString("up_ed_bf");
    new ((void*)data_00746788) sead::SafeString("down_st_bf");
    new ((void*)data_00746790) sead::SafeString("wait_bf");
    new ((void*)data_00746798) sead::SafeString("damage_bf");
    new ((void*)data_007467A0) sead::SafeString("bear_st_bf");
    new ((void*)data_007467A8) sead::SafeString("bear_bf");
    new ((void*)data_007467B0) sead::SafeString("bear_ed_bf");
    new ((void*)data_007467B8) sead::SafeString("up_ed_demo");
    new ((void*)data_007467C0) sead::SafeString("end_st");
    new ((void*)data_007467C8) sead::SafeString("end_ed");
    new ((void*)data_007467D0) sead::SafeString("opening");
    new ((void*)data_007467D8) sead::SafeString("down_st_bf_1");
    new ((void*)data_007467E0) sead::SafeString("down_st_1");
    new ((void*)data_007467E8) sead::SafeString("down_1");
    new ((void*)sEnemySandBossMaterialAnimNames) sead::SafeString("end_st");
    sSandBossBeamTurnSpeed = degToAngle(0.45f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemySandBossParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemySandBossActionSlotNames.mPtrs = (void**)data_007464B4;
    sEnemySandBossActionSlotNames.mPtrNumMax = 5;
    sEnemySandBossActionSlotNames.mPtrNum = 0;
    f32* sEnemySandBossBaseScale2 = sEnemySandBossBaseScale;
    if (!sEnemySandBossBaseScale2) sEnemySandBossBaseScale2 = &sEnemySandBossDefaultBaseScale;
    new ((void*)&sEnemySandBossProfile) ActorProfile((s32)&createEnemySandBoss, cActorId_EnemySandBoss, "EnemySandBoss", (sead::PtrArrayImpl*)&sEnemySandBossActionSlotNames, "\215\273\224\231\202\314\220\137\223\141\203\173\203\130" /* 砂漠の神殿ボス */, sEnemySandBossBaseScale2);
}

void initEnemySubModelStatics()
{
    sEnemySubModelTimeouts.mInfiniteLow = -1;
    sEnemySubModelTimeouts.mInfiniteHigh = -1;
    sEnemySubModelTimeouts.mZeroLow = 0;
    sEnemySubModelTimeouts.mZeroHigh = 0;
}

void initEnemyTektightStatics()
{
    EnemyShapeIndices shapes;
    sEnemyTektightTimeouts.mInfiniteLow = -1;
    sEnemyTektightTimeouts.mInfiniteHigh = -1;
    sEnemyTektightTimeouts.mZeroLow = 0;
    sEnemyTektightTimeouts.mZeroHigh = 0;
    sEnemyTektightActionSlotNames.mPtrs = (void**)data_0074CB00;
    sEnemyTektightActionSlotNames.mPtrNumMax = 5;
    sEnemyTektightActionSlotNames.mPtrNum = 0;
    f32* sEnemyTektightBaseScale2 = sEnemyTektightBaseScale;
    if (!sEnemyTektightBaseScale2) sEnemyTektightBaseScale2 = &sEnemyTektightDefaultBaseScale;
    new ((void*)&sEnemyTektightProfile) ActorProfile((s32)&createEnemyTektight, cActorId_EnemyTektight, "EnemyTektight", (sead::PtrArrayImpl*)&sEnemyTektightActionSlotNames, "\203\145\203\116\203\136\203\103\203\147" /* テクタイト */, sEnemyTektightBaseScale2);
    new ((void*)sEnemyTektightAnimNames) sead::SafeString("run");
    new ((void*)data_0074CD64) sead::SafeString("jump_st");
    new ((void*)data_0074CD6C) sead::SafeString("jump");
    new ((void*)data_0074CD74) sead::SafeString("jump_ed");
    new ((void*)data_0074CD7C) sead::SafeString("dead");
    new ((void*)data_0074CD84) sead::SafeString("wait");
    new ((void*)data_0074CD8C) sead::SafeString("damage");
    new ((void*)data_0074CD94) sead::SafeString("jitabata");
    new ((void*)data_0074CD9C) sead::SafeString("piyopiyo");
    new ((void*)sEnemyTektightMaterialAnimNames) sead::SafeString("Tektight");
    sTektightEyeAngleMax = degToAngle(20.0f);
    sTektightEyeTurnSpeed = degToAngle(4.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyTektightParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
}

void initEnemyTogegomaStatics()
{
    s32 b2c[3];
    s32 label[3];
    sEnemyTogegomaTimeouts.mInfiniteLow = -1;
    sEnemyTogegomaTimeouts.mInfiniteHigh = -1;
    sEnemyTogegomaTimeouts.mZeroLow = 0;
    sEnemyTogegomaTimeouts.mZeroHigh = 0;
    sTogegomaShadowScale.x = 1.01f;
    sTogegomaShadowScale.y = 10.0f;
    sTogegomaShadowScale.z = 1.01f;
    sTogegomaOpeningCameraOffset.x = 0.0f;
    sTogegomaOpeningCameraOffset.y = 1.0f;
    sTogegomaOpeningCameraOffset.z = -0.6f;
    sTogegomaTransformCameraOffset1.x = 0.0f;
    sTogegomaTransformCameraOffset1.y = 2.5f;
    sTogegomaTransformCameraOffset1.z = -1.0f;
    sTogegomaTransformCameraOffset2.x = 0.0f;
    sTogegomaTransformCameraOffset2.y = 6.5f;
    sTogegomaTransformCameraOffset2.z = -1.4f;
    sTogegomaDieCameraOffset.x = 0.0f;
    sTogegomaDieCameraOffset.y = 2.0f;
    sTogegomaDieCameraOffset.z = -0.4f;
    new ((void*)sEnemyTogegomaAnimNames) sead::SafeString("wait");
    new ((void*)data_0074D3AC) sead::SafeString("damage01");
    new ((void*)data_0074D3B4) sead::SafeString("damage02");
    new ((void*)data_0074D3BC) sead::SafeString("damage03");
    new ((void*)data_0074D3C4) sead::SafeString("transform_01to03");
    new ((void*)data_0074D3CC) sead::SafeString("transform_01to05");
    new ((void*)data_0074D3D4) sead::SafeString("transform_down_05to04");
    new ((void*)data_0074D3DC) sead::SafeString("transform_down_04to03");
    new ((void*)data_0074D3E4) sead::SafeString("transform_down_03to02");
    new ((void*)data_0074D3EC) sead::SafeString("transform_down_02to01");
    new ((void*)data_0074D3F4) sead::SafeString("damage_large");
    new ((void*)data_0074D3FC) sead::SafeString("piyopiyo");
    new ((void*)data_0074D404) sead::SafeString("piyopiyo_eye");
    new ((void*)data_0074D40C) sead::SafeString("ride");
    new ((void*)data_0074D414) sead::SafeString("opening");
    new ((void*)data_0074D41C) sead::SafeString("spin");
    new ((void*)data_0074D424) sead::SafeString("end_st");
    new ((void*)data_0074D42C) sead::SafeString("end_ed");
    new ((void*)data_0074D434) sead::SafeString("jump_st");
    data_0074D43C = (s32)data_006F5988;
    data_0074D440 = "jump_ed";
    new ((void*)sEnemyTogegomaEyeAnimNames) sead::SafeString("eye_open");
    new ((void*)data_0074D44C) sead::SafeString("damage_large");
    new ((void*)sEnemyTogegomaMaterialAnimNames) sead::SafeString("end_st");
    sEnemyTogegomaActionSlotNames.mPtrNum = 0;
    sEnemyTogegomaActionSlotNames.mPtrNumMax = 5;
    sEnemyTogegomaActionSlotNames.mPtrs = (void**)data_0074D10C;
    new (((sead::SafeString*)label)) sead::SafeString("\203\147\203\121\203\123\203\175" /* トゲゴマ */);
    f32* sEnemyTogegomaBaseScale2 = sEnemyTogegomaBaseScale;
    if (!sEnemyTogegomaBaseScale2) sEnemyTogegomaBaseScale2 = &sEnemyTogegomaDefaultBaseScale;
    field<s32>(b2c, 0x8) = 0;
    field<s32>(b2c, 0x0) = (s32)((sead::SafeString*)label);
    field<s32>(b2c, 0x4) = (s32)sEnemyTogegomaBaseScale2;
    new ((void*)&sEnemyTogegomaProfile) ActorProfile((s32)&createEnemyTogegoma, cActorId_EnemyTogegoma, "EnemyTogegoma", (sead::PtrArrayImpl*)&sEnemyTogegomaActionSlotNames, *(sead::SafeString*)field<s32>(b2c, 0x0), (f32*)field<s32>(b2c, 0x4));
}

void initEnemyWirtBodyStatics()
{
    EnemyShapeIndices shapes;
    sEnemyWirtBodyTimeouts.mInfiniteLow = -1;
    sEnemyWirtBodyTimeouts.mInfiniteHigh = -1;
    sEnemyWirtBodyTimeouts.mZeroLow = 0;
    sEnemyWirtBodyTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyWirtBodyAnimNames) sead::SafeString("wait");
    new ((void*)data_0074D92C) sead::SafeString("beam_st");
    new ((void*)data_0074D934) sead::SafeString("beam_md");
    new ((void*)data_0074D93C) sead::SafeString("beam_ed");
    new ((void*)data_0074D944) sead::SafeString("jump_st");
    new ((void*)data_0074D94C) sead::SafeString("jump_md_up");
    new ((void*)data_0074D954) sead::SafeString("jump_md_wait");
    new ((void*)data_0074D95C) sead::SafeString("jump_md_down");
    new ((void*)data_0074D964) sead::SafeString("jump_ed");
    new ((void*)data_0074D96C) sead::SafeString("opening");
    new ((void*)data_0074D974) sead::SafeString("transform");
    new ((void*)data_0074D97C) sead::SafeString("end_st");
    new ((void*)data_0074D984) sead::SafeString("end_ed");
    new ((void*)sEnemyWirtBodyMaterialAnimNames) sead::SafeString("eye_scroll");
    sWirtAppearCameraOffset.x = 0.0f;
    sWirtAppearCameraOffset.y = -3.0f;
    sWirtAppearCameraOffset.z = -1.0f;
    sWirtToSecondCameraOffset.x = 0.0f;
    sWirtToSecondCameraOffset.y = -3.0f;
    sWirtToSecondCameraOffset.z = -1.0f;
    sWirtDieCameraOffset.x = 0.0f;
    sWirtDieCameraOffset.y = -2.0f;
    sWirtDieCameraOffset.z = -1.5f;
    sWirtHitOffset.x = 0.0f;
    sWirtHitOffset.y = 0.0f;
    sWirtHitOffset.z = 0.75f;
    sWirtHitOffsetSecond.x = 0.0f;
    sWirtHitOffsetSecond.y = 0.0f;
    sWirtHitOffsetSecond.z = -1.0f;
    sWirtRootShadowOffset.x = 0.0f;
    sWirtRootShadowOffset.y = -1.0f;
    sWirtRootShadowOffset.z = 0.5f;
    sWirtExtraSphereOffset.x = 0.0f;
    sWirtExtraSphereOffset.y = 0.5f;
    sWirtExtraSphereOffset.z = -1.5f;
    sLowerRingOffset.x = 0.0f;
    sLowerRingOffset.y = 0.5f;
    sLowerRingOffset.z = 0.25f;
    sMiddleRingOffset.x = 0.0f;
    sMiddleRingOffset.y = 1.5f;
    sMiddleRingOffset.z = -0.25f;
    sUpperRingOffset.x = 0.0f;
    sUpperRingOffset.y = 2.5f;
    sUpperRingOffset.z = -0.25f;
    sLowerRingAngleOffset = degToAngle(-90.0f);
    sLowerRingAngleStep = degToAngle(36.0f);
    sMiddleRingAngleOffset = degToAngle(60.0f);
    sMiddleRingAngleStep = degToAngle(-60.0f);
    sUpperRingAngleOffset = degToAngle(0.0f);
    sUpperRingAngleStep = degToAngle(90.0f);
    sWirtSunkenModelOffset.x = 0.0f;
    sWirtSunkenModelOffset.y = -1.75f;
    sWirtSunkenModelOffset.z = 1.75f;
    sWirtRaisedModelOffset.x = 0.0f;
    sWirtRaisedModelOffset.y = 0.0f;
    sWirtRaisedModelOffset.z = 0.0f;
    sUpperEyelidAngle = degToAngle(100.0f);
    sLowerEyelidAngle = degToAngle(-68.0f);
    sEyeAngleMax = degToAngle(30.0f);
    s32 v = degToAngle(10.0f);
    sEyeTurnSpeed = v;
    sEyeTurnSpeedSecond = v;
    s32 v2 = degToAngle(2.0f);
    sWirtTurnSpeed = v2;
    sWirtFullTurnAngle = v;
    s32 v3 = degToAngle(0.02f);
    sRoundAcceleration = v3;
    sRoundDeceleration = v3;
    sRoundSpeedMax = degToAngle(1.0f);
    sWirtTurnSpeedSecond = degToAngle(3.0f);
    sWirtFullTurnAngleSecond = v;
    s32 v4 = degToAngle(0.04f);
    sLaserRoundAcceleration = v4;
    sLaserRoundDeceleration = v4;
    sLaserRoundSpeedMax = v2;
    data_0070B5A4 = degToAngle(45.0f);
    data_0070B5A8 = v;
    shapes.mAttack = 0;
    shapes.mBody = 1;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyWirtBodyParam) EnemyParam(4, 1, 0, 0, &shapes, 0xB);
    sEnemyWirtBodyActionSlotNames.mPtrNumMax = 5;
    sEnemyWirtBodyActionSlotNames.mPtrs = (void**)data_0074D460;
    sEnemyWirtBodyActionSlotNames.mPtrNum = 0;
    f32* sEnemyWirtBodyBaseScale2 = sEnemyWirtBodyBaseScale;
    if (!sEnemyWirtBodyBaseScale2) sEnemyWirtBodyBaseScale2 = &sEnemyWirtBodyDefaultBaseScale;
    new ((void*)&sEnemyWirtBodyProfile) ActorProfile((s32)&createEnemyWirtBody, cActorId_EnemyWirtBody, "EnemyWirtBody", (sead::PtrArrayImpl*)&sEnemyWirtBodyActionSlotNames, "\203\217\201\133\203\147\226\173\221\314" /* ワート本体 */, sEnemyWirtBodyBaseScale2);
    sEnemyUraWirtBodyActionSlotNames.mPtrNumMax = 5;
    sEnemyUraWirtBodyActionSlotNames.mPtrs = (void**)data_0074D6C8;
    sEnemyUraWirtBodyActionSlotNames.mPtrNum = 0;
    f32* sEnemyUraWirtBodyBaseScale2 = sEnemyUraWirtBodyBaseScale;
    if (!sEnemyUraWirtBodyBaseScale2) sEnemyUraWirtBodyBaseScale2 = &sEnemyUraWirtBodyDefaultBaseScale;
    new ((void*)&sEnemyUraWirtBodyProfile) ActorProfile((s32)&createEnemyWirtBody, cActorId_EnemyUraWirtBody, "EnemyUraWirtBody", (sead::PtrArrayImpl*)&sEnemyUraWirtBodyActionSlotNames, "\203\215\203\105\203\211\203\213\227\160\203\217\201\133\203\147\226\173\221\314" /* ロウラル用ワート本体 */, sEnemyUraWirtBodyBaseScale2);
}
