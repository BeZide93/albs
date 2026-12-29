#include "System/StaticInitializersShadowLinkStateSandRod.hpp"

#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorProfileKinds.hpp"
#include "Field/MapVRSky.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Menu/GiriGiriResultParts.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays19.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern TimeoutConstants sTimeouts_00709FA0;
extern TimeoutConstants sShadowLinkStateBoomerangTimeouts;
extern TimeoutConstants sShadowLinkStateHookShotTimeouts;
extern TimeoutConstants sShadowLinkStateSandRodTimeouts;
extern TimeoutConstants sShadowLinkStateTornadeRodTimeouts;
extern TimeoutConstants sMapVRTimeouts;
extern TimeoutConstants sTimeouts_007125C8;
extern TimeoutConstants sTimeouts_007131B0;
extern TimeoutConstants sTimeouts_007131C0;
extern TimeoutConstants sSRCResultTimeUpTimeouts;
extern TimeoutConstants sGiriGiriResultTimeouts;
extern TimeoutConstants sTimeouts_00714F50;
extern TimeoutConstants sGameFrameworkCtrTripleTimeouts;
extern TimeoutConstants sTimeouts_00714FD8;
extern TimeoutConstants sTimeouts_00714FF8;
extern TimeoutConstants sTimeouts_00715998;
extern TimeoutConstants sTimeouts_007165C8;
extern TimeoutConstants sTimeouts_007256B0;
extern TimeoutConstants sTimeouts_00725858;
extern TimeoutConstants sTimeouts_00725868;
extern TimeoutConstants sTimeouts_007258A8;
extern u8 data_0074849C[];
extern u8 data_007484A4[];
extern u8 data_007484AC[];
extern u8 data_007484B4[];
extern u8 data_007484BC[];
extern u8 data_007484C4[];
extern u8 data_007484CC[];
extern u8 data_007484D4[];
extern u8 data_007484DC[];
extern u8 data_007484E4[];
extern u8 data_007484EC[];
extern u8 data_007484F4[];
extern u8 data_007484FC[];
extern u8 data_00748504[];
extern u8 data_0074850C[];
extern u8 data_00748514[];
extern u8 data_0074851C[];
extern u8 data_00748524[];
extern u8 data_0074852C[];
extern u8 data_00748534[];
extern u8 data_0074853C[];
extern u8 data_00748544[];
extern u8 data_0074854C[];
extern u8 data_00748554[];
extern u8 data_0074855C[];
extern u8 data_00748564[];
extern u8 data_0074856C[];
extern u8 data_00748574[];
extern u8 data_0074857C[];
extern u8 data_00748584[];
extern u8 data_0074858C[];
extern u8 data_0074889C[];
extern u8 data_007488A4[];
extern u8 data_007488AC[];
extern u8 data_007488B4[];
extern u8 data_007488BC[];
extern u8 data_007488C4[];
extern u8 data_007488CC[];
extern u8 data_007488D4[];
extern u8 data_007488DC[];
extern u8 data_007488E4[];
extern u8 data_007488EC[];
extern u8 data_007488F4[];
extern u8 data_007488FC[];
extern u8 data_00748904[];
extern u8 data_0074890C[];
extern u8 data_00748914[];
extern u8 data_0074891C[];
extern u8 data_00748924[];
extern u8 data_0074892C[];
extern u8 data_00748934[];
extern u8 data_0074893C[];
extern u8 data_00748944[];
extern u8 data_0074894C[];
extern u8 data_00748954[];
extern u8 data_0074895C[];
extern u8 data_00748964[];
extern u8 data_0074896C[];
extern u8 data_00748974[];
extern u8 data_0074897C[];
extern u8 data_00748984[];
extern u8 data_0074898C[];
extern u8 data_00748D9C[];
extern u8 data_00748DA4[];
extern u8 data_00748DAC[];
extern u8 data_00748DB4[];
extern u8 data_00748DBC[];
extern u8 data_00748DC4[];
extern u8 data_00748DCC[];
extern u8 data_00748DD4[];
extern u8 data_00748DDC[];
extern u8 data_00748DE4[];
extern u8 data_00748DEC[];
extern u8 data_00748DF4[];
extern u8 data_00748DFC[];
extern u8 data_00748E04[];
extern u8 data_00748E0C[];
extern u8 data_00748E14[];
extern u8 data_00748E1C[];
extern u8 data_00748E24[];
extern u8 data_00748E2C[];
extern u8 data_00748E34[];
extern u8 data_00748E3C[];
extern u8 data_00748E44[];
extern u8 data_00748E4C[];
extern u8 data_00748E54[];
extern u8 data_00748E5C[];
extern u8 data_00748E64[];
extern u8 data_00748E6C[];
extern u8 data_00748E74[];
extern u8 data_00748E7C[];
extern u8 data_00748E84[];
extern u8 data_00748E8C[];
extern u8 data_0074909C[];
extern u8 data_007490A4[];
extern u8 data_007490AC[];
extern u8 data_007490B4[];
extern u8 data_007490BC[];
extern u8 data_007490C4[];
extern u8 data_007490CC[];
extern u8 data_007490D4[];
extern u8 data_007490DC[];
extern u8 data_007490E4[];
extern u8 data_007490EC[];
extern u8 data_007490F4[];
extern u8 data_007490FC[];
extern u8 data_00749104[];
extern u8 data_0074910C[];
extern u8 data_00749114[];
extern u8 data_0074911C[];
extern u8 data_00749124[];
extern u8 data_0074912C[];
extern u8 data_00749134[];
extern u8 data_0074913C[];
extern u8 data_00749144[];
extern u8 data_0074914C[];
extern u8 data_00749154[];
extern u8 data_0074915C[];
extern u8 data_00749164[];
extern u8 data_0074916C[];
extern u8 data_00749174[];
extern u8 data_0074917C[];
extern u8 data_00749184[];
extern u8 data_0074918C[];
extern ActionSlotNames sMapVRSimpleActionSlotNames;
extern u8 data_007687D4[];
extern ActorProfile sMapVRSimpleProfile;
extern ActionSlotNames sMapVRHeraActionSlotNames;
extern u8 data_00768A3C[];
extern ActorProfile sMapVRHeraProfile;
extern ActionSlotNames sMapVRSkyActionSlotNames;
extern u8 data_00768CA4[];
extern ActorProfile sMapVRSkyProfile;
extern u8 data_0079BF24[];
extern u8 data_0079BF2C[];
extern u8 data_0079BF34[];
extern u8 data_0079BF44[];
extern u8 data_0079BF4C[];
extern u8 data_0079BF54[];
extern u8 data_0079BF5C[];
extern u8 data_0079BF64[];
extern u8 data_0079BF6C[];
extern u8 data_0079BF7C[];
extern u8 data_0079BF84[];
extern u8 data_0079BF8C[];
extern u8 data_0079BF94[];
extern u8 data_0079BF9C[];
extern u8 data_0079BFA4[];
extern u8 data_0079BFB4[];
extern u8 data_0079BFBC[];
extern u8 data_0079BFC4[];
extern u8 data_0079BFD4[];
extern u8 data_0079C4A4[];
extern u8 data_0079C4AC[];
extern u8 data_0079C4B4[];
extern u8 data_0079C4C4[];
extern u8 data_0079C4CC[];
extern u8 data_0079C4D4[];
extern u8 data_0079C4DC[];
extern u8 data_0079C4E4[];

void initShadowLinkStateSandRodStatics()
{
    sShadowLinkStateSandRodTimeouts.mInfiniteLow = -1;
    sShadowLinkStateSandRodTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateSandRodTimeouts.mZeroLow = 0;
    sShadowLinkStateSandRodTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames34) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00748D9C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00748DA4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00748DAC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00748DB4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00748DBC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00748DC4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00748DCC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00748DD4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00748DDC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00748DE4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00748DEC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00748DF4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00748DFC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748E04) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00748E0C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748E14) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00748E1C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748E24) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00748E2C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748E34) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00748E3C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748E44) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00748E4C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748E54) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00748E5C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748E64) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00748E6C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748E74) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00748E7C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748E84) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00748E8C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initTimeouts_005FD54C()
{
    sTimeouts_007131C0.mInfiniteLow = -1;
    sTimeouts_007131C0.mInfiniteHigh = -1;
    sTimeouts_007131C0.mZeroLow = 0;
    sTimeouts_007131C0.mZeroHigh = 0;
}

void initGiriGiriResultStatics()
{
    sGiriGiriResultTimeouts.mInfiniteLow = -1;
    sGiriGiriResultTimeouts.mInfiniteHigh = -1;
    sGiriGiriResultTimeouts.mZeroLow = 0;
    sGiriGiriResultTimeouts.mZeroHigh = 0;
    new ((void*)sGiriGiriResultTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C4A4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C4AC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C4B4) sead::SafeString("N_ArrowR_00");
    new ((void*)&sGiriGiriResultTLayoutName) sead::SafeString("Gm_GiriGiriResultT");
    new ((void*)sGiriGiriResultTAnimNames) sead::SafeString("In");
    new ((void*)data_0079C4C4) sead::SafeString("Out");
    new ((void*)data_0079C4CC) sead::SafeString("CountEnd");
    new ((void*)data_0079C4D4) sead::SafeString("Pos");
    new ((void*)data_0079C4DC) sead::SafeString("Bonus");
    new ((void*)data_0079C4E4) sead::SafeString("LinkColor");
    new ((void*)&sGiriGiriResultLabel) sead::SafeString("T_Result_00");
    new ((void*)&sGiriGiriBonusLabel) sead::SafeString("T_Result_01");
    new ((void*)&sGiriGiriBonusLabel2) sead::SafeString("T_Result_02");
    new ((void*)&sGiriGiriResultTextPaneName) sead::SafeString("T_Result_00");
    __aeabi_atexit();
}

void initTimeouts_005FD79C()
{
    sTimeouts_00725868.mInfiniteLow = -1;
    sTimeouts_00725868.mInfiniteHigh = -1;
    sTimeouts_00725868.mZeroLow = 0;
    sTimeouts_00725868.mZeroHigh = 0;
}

void initTimeouts_005FD7C8()
{
    sTimeouts_00714FF8.mInfiniteLow = -1;
    sTimeouts_00714FF8.mInfiniteHigh = -1;
    sTimeouts_00714FF8.mZeroLow = 0;
    sTimeouts_00714FF8.mZeroHigh = 0;
}

void initShadowLinkStateHookShotStatics()
{
    sShadowLinkStateHookShotTimeouts.mInfiniteLow = -1;
    sShadowLinkStateHookShotTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateHookShotTimeouts.mZeroLow = 0;
    sShadowLinkStateHookShotTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames5) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074889C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007488A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007488AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007488B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007488BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007488C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007488CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007488D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007488DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007488E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007488EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007488F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007488FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748904) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074890C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748914) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074891C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748924) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074892C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748934) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074893C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748944) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074894C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748954) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074895C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748964) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074896C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748974) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074897C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748984) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074898C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initTimeouts_005FDB38()
{
    sTimeouts_00725858.mInfiniteLow = -1;
    sTimeouts_00725858.mInfiniteHigh = -1;
    sTimeouts_00725858.mZeroLow = 0;
    sTimeouts_00725858.mZeroHigh = 0;
}

void initTimeouts_005FDB64()
{
    sTimeouts_007258A8.mInfiniteLow = -1;
    sTimeouts_007258A8.mInfiniteHigh = -1;
    sTimeouts_007258A8.mZeroLow = 0;
    sTimeouts_007258A8.mZeroHigh = 0;
}

void initTimeouts_005FDB90()
{
    sTimeouts_007256B0.mInfiniteLow = -1;
    sTimeouts_007256B0.mInfiniteHigh = -1;
    sTimeouts_007256B0.mZeroLow = 0;
    sTimeouts_007256B0.mZeroHigh = 0;
}

void initTimeouts_005FDBBC()
{
    sTimeouts_007165C8.mInfiniteLow = -1;
    sTimeouts_007165C8.mInfiniteHigh = -1;
    sTimeouts_007165C8.mZeroLow = 0;
    sTimeouts_007165C8.mZeroHigh = 0;
}

void initTimeouts_005FDBE8()
{
    sTimeouts_00709FA0.mInfiniteLow = -1;
    sTimeouts_00709FA0.mInfiniteHigh = -1;
    sTimeouts_00709FA0.mZeroLow = 0;
    sTimeouts_00709FA0.mZeroHigh = 0;
}

void initShadowLinkStateBoomerangStatics()
{
    sShadowLinkStateBoomerangTimeouts.mInfiniteLow = -1;
    sShadowLinkStateBoomerangTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateBoomerangTimeouts.mZeroLow = 0;
    sShadowLinkStateBoomerangTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames32) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074849C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007484A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007484AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007484B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007484BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007484C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007484CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007484D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007484DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007484E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007484EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007484F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007484FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748504) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074850C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748514) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074851C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748524) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074852C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748534) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074853C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748544) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074854C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748554) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074855C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748564) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074856C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748574) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074857C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748584) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074858C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initSRCResultTimeUpStatics()
{
    sSRCResultTimeUpTimeouts.mInfiniteLow = -1;
    sSRCResultTimeUpTimeouts.mInfiniteHigh = -1;
    sSRCResultTimeUpTimeouts.mZeroLow = 0;
    sSRCResultTimeUpTimeouts.mZeroHigh = 0;
    new ((void*)sSRCResultTimeUpTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BF24) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BF2C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BF34) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSRCResultTimeUpLayoutName) sead::SafeString("Gm_SRCResultTimeUpT");
    new ((void*)sSRCResultTimeUpTAnimNames) sead::SafeString("Meter");
    new ((void*)data_0079BF44) sead::SafeString("Stop");
    new ((void*)data_0079BF4C) sead::SafeString("Meter");
    new ((void*)data_0079BF54) sead::SafeString("Stop");
    new ((void*)data_0079BF5C) sead::SafeString("In");
    new ((void*)data_0079BF64) sead::SafeString("Out");
    new ((void*)data_0079BF6C) sead::SafeString("LinkColor");
    new ((void*)sSRCResultTimeUpTPaneNames) sead::SafeString("G_MeterS_00");
    new ((void*)data_0079BF7C) sead::SafeString("G_MeterNumS_00");
    new ((void*)data_0079BF84) sead::SafeString("G_MeterL_00");
    new ((void*)data_0079BF8C) sead::SafeString("G_MeterNumL_00");
    new ((void*)data_0079BF94) sead::SafeString("");
    new ((void*)data_0079BF9C) sead::SafeString("");
    new ((void*)data_0079BFA4) sead::SafeString("");
    new ((void*)sSRCResultTimeUpTLevelAnimNames) sead::SafeString("Lv1");
    new ((void*)data_0079BFB4) sead::SafeString("Lv2");
    new ((void*)data_0079BFBC) sead::SafeString("Lv3");
    new ((void*)data_0079BFC4) sead::SafeString("Lv4");
    new ((void*)sSRCResultTimeUpTTextPaneNames) sead::SafeString("T_MeterNumS_00");
    new ((void*)data_0079BFD4) sead::SafeString("T_MeterNumL_00");
    __aeabi_atexit();
}

void initShadowLinkStateTornadeRodStatics()
{
    sShadowLinkStateTornadeRodTimeouts.mInfiniteLow = -1;
    sShadowLinkStateTornadeRodTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateTornadeRodTimeouts.mZeroLow = 0;
    sShadowLinkStateTornadeRodTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames2) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074909C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007490A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007490AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007490B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007490BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007490C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007490CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007490D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007490DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007490E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007490EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007490F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007490FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00749104) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074910C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00749114) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074911C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00749124) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074912C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00749134) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074913C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00749144) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074914C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00749154) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074915C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00749164) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074916C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00749174) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074917C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00749184) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074918C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initTimeouts_005FE578()
{
    sTimeouts_007131B0.mInfiniteLow = -1;
    sTimeouts_007131B0.mInfiniteHigh = -1;
    sTimeouts_007131B0.mZeroLow = 0;
    sTimeouts_007131B0.mZeroHigh = 0;
}

void initTimeouts_005FE5A4()
{
    sTimeouts_00714F50.mInfiniteLow = -1;
    sTimeouts_00714F50.mInfiniteHigh = -1;
    sTimeouts_00714F50.mZeroLow = 0;
    sTimeouts_00714F50.mZeroHigh = 0;
}

void initTimeouts_005FE5D0()
{
    sTimeouts_00715998.mInfiniteLow = -1;
    sTimeouts_00715998.mInfiniteHigh = -1;
    sTimeouts_00715998.mZeroLow = 0;
    sTimeouts_00715998.mZeroHigh = 0;
}

void initGameFrameworkCtrTripleStatics()
{
    sGameFrameworkCtrTripleTimeouts.mInfiniteLow = -1;
    sGameFrameworkCtrTripleTimeouts.mInfiniteHigh = -1;
    sGameFrameworkCtrTripleTimeouts.mZeroLow = 0;
    sGameFrameworkCtrTripleTimeouts.mZeroHigh = 0;
}

void initTimeouts_005FE628()
{
    sTimeouts_00714FD8.mInfiniteLow = -1;
    sTimeouts_00714FD8.mInfiniteHigh = -1;
    sTimeouts_00714FD8.mZeroLow = 0;
    sTimeouts_00714FD8.mZeroHigh = 0;
}

void initTimeouts_005FE654()
{
    sTimeouts_007125C8.mInfiniteLow = -1;
    sTimeouts_007125C8.mInfiniteHigh = -1;
    sTimeouts_007125C8.mZeroLow = 0;
    sTimeouts_007125C8.mZeroHigh = 0;
}

void initMapVRStatics()
{
    sMapVRTimeouts.mInfiniteLow = -1;
    sMapVRTimeouts.mInfiniteHigh = -1;
    sMapVRTimeouts.mZeroLow = 0;
    sMapVRTimeouts.mZeroHigh = 0;
    sMapVRSimpleActionSlotNames.mPtrNumMax = 5;
    sMapVRSimpleActionSlotNames.mPtrs = (void**)data_007687D4;
    sMapVRSimpleActionSlotNames.mPtrNum = 0;
    new ((void*)&sMapVRSimpleProfile) ActorProfile((s32)&createMapVRSimple, cActorId_MapVRSimple, "MapVRSimple", (sead::PtrArrayImpl*)&sMapVRSimpleActionSlotNames, "\202\165\202\161\201\151\212\356\226\173\201\152" /* ＶＲ（基本） */, NULL);
    sMapVRHeraActionSlotNames.mPtrNumMax = 5;
    sMapVRHeraActionSlotNames.mPtrs = (void**)data_00768A3C;
    sMapVRHeraActionSlotNames.mPtrNum = 0;
    new ((void*)&sMapVRHeraProfile) ActorProfile((s32)&createMapVRHera, cActorId_MapVRHera, "MapVRHera", (sead::PtrArrayImpl*)&sMapVRHeraActionSlotNames, "\202\165\202\161\201\151\203\167\203\211\202\314\223\203\201\152" /* ＶＲ（ヘラの塔） */, NULL);
    sMapVRSkyActionSlotNames.mPtrNumMax = 5;
    sMapVRSkyActionSlotNames.mPtrs = (void**)data_00768CA4;
    sMapVRSkyActionSlotNames.mPtrNum = 0;
    new ((void*)&sMapVRSkyProfile) ActorProfile((s32)&createMapVRSky, cActorId_MapVRSky, "MapVRSky", (sead::PtrArrayImpl*)&sMapVRSkyActionSlotNames, "\202\165\202\161\201\151\213\363\201\105\211\176\223\233\201\152" /* ＶＲ（空・円筒） */, NULL);
    s32 turnSpeed = degToAngle(0.05f);
    sMapVRHeraCloudRotateSpeed = turnSpeed;
    sMapVRHeraTowerRotateSpeed = degToAngle(0.02f);
    sMapVRSkyTurnSpeed = turnSpeed;
}
