#include "System/StaticInitializersShadowLinkBoomerang.hpp"

#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Menu/DigitalTimer.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays10.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays3.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern TimeoutConstants sMadeUpEntryTimeouts;
extern TimeoutConstants sShadowLinkPracticeTimeouts;
extern TimeoutConstants sShadowLinkRoomsTimeouts;
extern u8 data_00709FCC[];
extern u8 data_00709FDC[];
extern u8 data_00709FEC[];
extern u8 data_00709FFC[];
extern u8 data_0070A00C[];
extern u8 data_0070A01C[];
extern u8 data_0070A02C[];
extern u8 data_0070A03C[];
extern u8 data_0070A04C[];
extern u8 data_0070A05C[];
extern u8 data_0070A06C[];
extern u8 data_0070A07C[];
extern u8 data_0070A08C[];
extern u8 data_0070A09C[];
extern u8 data_0070A0AC[];
extern u8 data_0070A0BC[];
extern u8 data_0070A0CC[];
extern u8 data_0070A0DC[];
extern u8 data_0070A0EC[];
extern u8 data_0070A0FC[];
extern u8 data_0070A10C[];
extern u8 data_0070A11C[];
extern u8 data_0070A12C[];
extern u8 data_0070A13C[];
extern u8 data_0070A14C[];
extern u8 data_0070A15C[];
extern u8 data_0070A16C[];
extern u8 data_0070A17C[];
extern u8 data_0070A18C[];
extern TimeoutConstants sShadowLinkBoomerangTimeouts;
extern TimeoutConstants sShadowLinkHintGlassesTimeouts;
extern s32 data_0070B0A8;
extern TimeoutConstants sShadowLinkKandelaarTimeouts;
extern TimeoutConstants sShadowLinkStateArrowTimeouts;
extern TimeoutConstants sShadowLinkStateTimeouts;
extern TimeoutConstants sShadowLinkStateBombTimeouts;
extern TimeoutConstants sShadowLinkStateDashTimeouts;
extern TimeoutConstants sShadowLinkStateFireRodTimeouts;
extern TimeoutConstants sShadowLinkStateHammerTimeouts;
extern TimeoutConstants sShadowLinkStateIceRodTimeouts;
extern TimeoutConstants sShadowLinkStateInsectTimeouts;
extern TimeoutConstants sShadowLinkStateItemTimeouts;
extern TimeoutConstants sShadowLinkStateShieldTimeouts;
extern TimeoutConstants sShadowLinkStateSwordTimeouts;
extern TimeoutConstants sShadowLinkTornadeRodTimeouts;
extern TimeoutConstants sTimeouts_0070BD38;
extern TimeoutConstants sTimeouts_00712F18;
extern TimeoutConstants sTimeouts_00712F48;
extern TimeoutConstants sTimeouts_007131A0;
extern TimeoutConstants sTimeouts_007131E0;
extern TimeoutConstants sTimeouts_00713250;
extern TimeoutConstants sItemSlotTimeouts;
extern TimeoutConstants sSRCMedalWindowTimeouts;
extern TimeoutConstants sSRCRecordListWindowTimeouts;
extern TimeoutConstants sAreaMapArrowTimeouts;
extern TimeoutConstants sAnalogTimerTimeouts;
extern TimeoutConstants sDigitalTimerTimeouts;
extern s32 sTypeInfo_00714C64;
extern s32 sTypeInfo_00714C68;
extern TimeoutConstants sTimeouts_00714DB0;
extern TimeoutConstants sTimeouts_00714DC0;
extern TimeoutConstants sTimeouts_00714E38;
extern TimeoutConstants sTimeouts_00714F10;
extern TimeoutConstants sGraphicsMemoryMgrTimeouts;
extern TimeoutConstants sTimeouts_007151B8;
extern TimeoutConstants sAppletStartTimeouts;
extern TimeoutConstants sTimeouts_00715988;
extern TimeoutConstants sTimeouts_00716668;
extern TimeoutConstants sTimeouts_00722A28;
extern TimeoutConstants sTimeouts_00722A50;
extern TimeoutConstants sTimeouts_007256A0;
extern TimeoutConstants sTimeouts_007256C0;
extern TimeoutConstants sTimeouts_00725888;
extern TimeoutConstants sTimeouts_007258B8;
extern u8 data_007470E4[];
extern u8 data_007470EC[];
extern u8 data_007470F4[];
extern u8 data_007470FC[];
extern u8 data_00747104[];
extern u8 data_0074710C[];
extern u8 data_00747114[];
extern u8 data_0074711C[];
extern u8 data_00747124[];
extern u8 data_0074712C[];
extern u8 data_00747134[];
extern u8 data_0074713C[];
extern u8 data_00747144[];
extern u8 data_0074714C[];
extern u8 data_00747154[];
extern u8 data_0074715C[];
extern u8 data_00747164[];
extern u8 data_0074716C[];
extern u8 data_00747174[];
extern u8 data_0074717C[];
extern u8 data_00747184[];
extern u8 data_0074718C[];
extern u8 data_00747194[];
extern u8 data_0074719C[];
extern u8 data_007471A4[];
extern u8 data_007471AC[];
extern u8 data_007471B4[];
extern u8 data_007471BC[];
extern u8 data_007471C4[];
extern u8 data_007471CC[];
extern u8 data_007471D4[];
extern sead::Vector3f sShadowLinkBoomerangOffset;
extern sead::Vector3f sShadowLinkBoomerangShift;
extern u8 data_0074762C[];
extern u8 data_00747634[];
extern u8 data_0074763C[];
extern u8 data_00747644[];
extern u8 data_0074764C[];
extern u8 data_00747654[];
extern u8 data_0074765C[];
extern u8 data_00747664[];
extern u8 data_0074766C[];
extern u8 data_00747674[];
extern u8 data_0074767C[];
extern u8 data_00747684[];
extern u8 data_0074768C[];
extern u8 data_00747694[];
extern u8 data_0074769C[];
extern u8 data_007476A4[];
extern u8 data_007476AC[];
extern u8 data_007476B4[];
extern u8 data_007476BC[];
extern u8 data_007476C4[];
extern u8 data_007476CC[];
extern u8 data_007476D4[];
extern u8 data_007476DC[];
extern u8 data_007476E4[];
extern u8 data_007476EC[];
extern u8 data_007476F4[];
extern u8 data_007476FC[];
extern u8 data_00747704[];
extern u8 data_0074770C[];
extern u8 data_00747714[];
extern u8 data_0074771C[];
extern u8 data_00747C74[];
extern u8 data_00747C7C[];
extern u8 data_00747C84[];
extern u8 data_00747C8C[];
extern u8 data_00747C94[];
extern u8 data_00747C9C[];
extern u8 data_00747CA4[];
extern u8 data_00747CAC[];
extern u8 data_00747CB4[];
extern u8 data_00747CBC[];
extern u8 data_00747CC4[];
extern u8 data_00747CCC[];
extern u8 data_00747CD4[];
extern u8 data_00747CDC[];
extern u8 data_00747CE4[];
extern u8 data_00747CEC[];
extern u8 data_00747CF4[];
extern u8 data_00747CFC[];
extern u8 data_00747D04[];
extern u8 data_00747D0C[];
extern u8 data_00747D14[];
extern u8 data_00747D1C[];
extern u8 data_00747D24[];
extern u8 data_00747D2C[];
extern u8 data_00747D34[];
extern u8 data_00747D3C[];
extern u8 data_00747D44[];
extern u8 data_00747D4C[];
extern u8 data_00747D54[];
extern u8 data_00747D5C[];
extern u8 data_00747D64[];
extern u8 data_0074819C[];
extern u8 data_007481A4[];
extern u8 data_007481AC[];
extern u8 data_007481B4[];
extern u8 data_007481BC[];
extern u8 data_007481C4[];
extern u8 data_007481CC[];
extern u8 data_007481D4[];
extern u8 data_007481DC[];
extern u8 data_007481E4[];
extern u8 data_007481EC[];
extern u8 data_007481F4[];
extern u8 data_007481FC[];
extern u8 data_00748204[];
extern u8 data_0074820C[];
extern u8 data_00748214[];
extern u8 data_0074821C[];
extern u8 data_00748224[];
extern u8 data_0074822C[];
extern u8 data_00748234[];
extern u8 data_0074823C[];
extern u8 data_00748244[];
extern u8 data_0074824C[];
extern u8 data_00748254[];
extern u8 data_0074825C[];
extern u8 data_00748264[];
extern u8 data_0074826C[];
extern u8 data_00748274[];
extern u8 data_0074827C[];
extern u8 data_00748284[];
extern u8 data_0074828C[];
extern u8 data_0074829C[];
extern u8 data_007482A4[];
extern u8 data_007482AC[];
extern u8 data_007482B4[];
extern u8 data_007482BC[];
extern u8 data_007482C4[];
extern u8 data_007482CC[];
extern u8 data_007482D4[];
extern u8 data_007482DC[];
extern u8 data_007482E4[];
extern u8 data_007482EC[];
extern u8 data_007482F4[];
extern u8 data_007482FC[];
extern u8 data_00748304[];
extern u8 data_0074830C[];
extern u8 data_00748314[];
extern u8 data_0074831C[];
extern u8 data_00748324[];
extern u8 data_0074832C[];
extern u8 data_00748334[];
extern u8 data_0074833C[];
extern u8 data_00748344[];
extern u8 data_0074834C[];
extern u8 data_00748354[];
extern u8 data_0074835C[];
extern u8 data_00748364[];
extern u8 data_0074836C[];
extern u8 data_00748374[];
extern u8 data_0074837C[];
extern u8 data_00748384[];
extern u8 data_0074838C[];
extern u8 data_0074839C[];
extern u8 data_007483A4[];
extern u8 data_007483AC[];
extern u8 data_007483B4[];
extern u8 data_007483BC[];
extern u8 data_007483C4[];
extern u8 data_007483CC[];
extern u8 data_007483D4[];
extern u8 data_007483DC[];
extern u8 data_007483E4[];
extern u8 data_007483EC[];
extern u8 data_007483F4[];
extern u8 data_007483FC[];
extern u8 data_00748404[];
extern u8 data_0074840C[];
extern u8 data_00748414[];
extern u8 data_0074841C[];
extern u8 data_00748424[];
extern u8 data_0074842C[];
extern u8 data_00748434[];
extern u8 data_0074843C[];
extern u8 data_00748444[];
extern u8 data_0074844C[];
extern u8 data_00748454[];
extern u8 data_0074845C[];
extern u8 data_00748464[];
extern u8 data_0074846C[];
extern u8 data_00748474[];
extern u8 data_0074847C[];
extern u8 data_00748484[];
extern u8 data_0074848C[];
extern u8 data_0074859C[];
extern u8 data_007485A4[];
extern u8 data_007485AC[];
extern u8 data_007485B4[];
extern u8 data_007485BC[];
extern u8 data_007485C4[];
extern u8 data_007485CC[];
extern u8 data_007485D4[];
extern u8 data_007485DC[];
extern u8 data_007485E4[];
extern u8 data_007485EC[];
extern u8 data_007485F4[];
extern u8 data_007485FC[];
extern u8 data_00748604[];
extern u8 data_0074860C[];
extern u8 data_00748614[];
extern u8 data_0074861C[];
extern u8 data_00748624[];
extern u8 data_0074862C[];
extern u8 data_00748634[];
extern u8 data_0074863C[];
extern u8 data_00748644[];
extern u8 data_0074864C[];
extern u8 data_00748654[];
extern u8 data_0074865C[];
extern u8 data_00748664[];
extern u8 data_0074866C[];
extern u8 data_00748674[];
extern u8 data_0074867C[];
extern u8 data_00748684[];
extern u8 data_0074868C[];
extern u8 data_0074869C[];
extern u8 data_007486A4[];
extern u8 data_007486AC[];
extern u8 data_007486B4[];
extern u8 data_007486BC[];
extern u8 data_007486C4[];
extern u8 data_007486CC[];
extern u8 data_007486D4[];
extern u8 data_007486DC[];
extern u8 data_007486E4[];
extern u8 data_007486EC[];
extern u8 data_007486F4[];
extern u8 data_007486FC[];
extern u8 data_00748704[];
extern u8 data_0074870C[];
extern u8 data_00748714[];
extern u8 data_0074871C[];
extern u8 data_00748724[];
extern u8 data_0074872C[];
extern u8 data_00748734[];
extern u8 data_0074873C[];
extern u8 data_00748744[];
extern u8 data_0074874C[];
extern u8 data_00748754[];
extern u8 data_0074875C[];
extern u8 data_00748764[];
extern u8 data_0074876C[];
extern u8 data_00748774[];
extern u8 data_0074877C[];
extern u8 data_00748784[];
extern u8 data_0074878C[];
extern u8 data_0074879C[];
extern u8 data_007487A4[];
extern u8 data_007487AC[];
extern u8 data_007487B4[];
extern u8 data_007487BC[];
extern u8 data_007487C4[];
extern u8 data_007487CC[];
extern u8 data_007487D4[];
extern u8 data_007487DC[];
extern u8 data_007487E4[];
extern u8 data_007487EC[];
extern u8 data_007487F4[];
extern u8 data_007487FC[];
extern u8 data_00748804[];
extern u8 data_0074880C[];
extern u8 data_00748814[];
extern u8 data_0074881C[];
extern u8 data_00748824[];
extern u8 data_0074882C[];
extern u8 data_00748834[];
extern u8 data_0074883C[];
extern u8 data_00748844[];
extern u8 data_0074884C[];
extern u8 data_00748854[];
extern u8 data_0074885C[];
extern u8 data_00748864[];
extern u8 data_0074886C[];
extern u8 data_00748874[];
extern u8 data_0074887C[];
extern u8 data_00748884[];
extern u8 data_0074888C[];
extern u8 data_0074899C[];
extern u8 data_007489A4[];
extern u8 data_007489AC[];
extern u8 data_007489B4[];
extern u8 data_007489BC[];
extern u8 data_007489C4[];
extern u8 data_007489CC[];
extern u8 data_007489D4[];
extern u8 data_007489DC[];
extern u8 data_007489E4[];
extern u8 data_007489EC[];
extern u8 data_007489F4[];
extern u8 data_007489FC[];
extern u8 data_00748A04[];
extern u8 data_00748A0C[];
extern u8 data_00748A14[];
extern u8 data_00748A1C[];
extern u8 data_00748A24[];
extern u8 data_00748A2C[];
extern u8 data_00748A34[];
extern u8 data_00748A3C[];
extern u8 data_00748A44[];
extern u8 data_00748A4C[];
extern u8 data_00748A54[];
extern u8 data_00748A5C[];
extern u8 data_00748A64[];
extern u8 data_00748A6C[];
extern u8 data_00748A74[];
extern u8 data_00748A7C[];
extern u8 data_00748A84[];
extern u8 data_00748A8C[];
extern u8 data_00748A9C[];
extern u8 data_00748AA4[];
extern u8 data_00748AAC[];
extern u8 data_00748AB4[];
extern u8 data_00748ABC[];
extern u8 data_00748AC4[];
extern u8 data_00748ACC[];
extern u8 data_00748AD4[];
extern u8 data_00748ADC[];
extern u8 data_00748AE4[];
extern u8 data_00748AEC[];
extern u8 data_00748AF4[];
extern u8 data_00748AFC[];
extern u8 data_00748B04[];
extern u8 data_00748B0C[];
extern u8 data_00748B14[];
extern u8 data_00748B1C[];
extern u8 data_00748B24[];
extern u8 data_00748B2C[];
extern u8 data_00748B34[];
extern u8 data_00748B3C[];
extern u8 data_00748B44[];
extern u8 data_00748B4C[];
extern u8 data_00748B54[];
extern u8 data_00748B5C[];
extern u8 data_00748B64[];
extern u8 data_00748B6C[];
extern u8 data_00748B74[];
extern u8 data_00748B7C[];
extern u8 data_00748B84[];
extern u8 data_00748B8C[];
extern u8 data_00748B9C[];
extern u8 data_00748BA4[];
extern u8 data_00748BAC[];
extern u8 data_00748BB4[];
extern u8 data_00748BBC[];
extern u8 data_00748BC4[];
extern u8 data_00748BCC[];
extern u8 data_00748BD4[];
extern u8 data_00748BDC[];
extern u8 data_00748BE4[];
extern u8 data_00748BEC[];
extern u8 data_00748BF4[];
extern u8 data_00748BFC[];
extern u8 data_00748C04[];
extern u8 data_00748C0C[];
extern u8 data_00748C14[];
extern u8 data_00748C1C[];
extern u8 data_00748C24[];
extern u8 data_00748C2C[];
extern u8 data_00748C34[];
extern u8 data_00748C3C[];
extern u8 data_00748C44[];
extern u8 data_00748C4C[];
extern u8 data_00748C54[];
extern u8 data_00748C5C[];
extern u8 data_00748C64[];
extern u8 data_00748C6C[];
extern u8 data_00748C74[];
extern u8 data_00748C7C[];
extern u8 data_00748C84[];
extern u8 data_00748C8C[];
extern u8 data_00748E9C[];
extern u8 data_00748EA4[];
extern u8 data_00748EAC[];
extern u8 data_00748EB4[];
extern u8 data_00748EBC[];
extern u8 data_00748EC4[];
extern u8 data_00748ECC[];
extern u8 data_00748ED4[];
extern u8 data_00748EDC[];
extern u8 data_00748EE4[];
extern u8 data_00748EEC[];
extern u8 data_00748EF4[];
extern u8 data_00748EFC[];
extern u8 data_00748F04[];
extern u8 data_00748F0C[];
extern u8 data_00748F14[];
extern u8 data_00748F1C[];
extern u8 data_00748F24[];
extern u8 data_00748F2C[];
extern u8 data_00748F34[];
extern u8 data_00748F3C[];
extern u8 data_00748F44[];
extern u8 data_00748F4C[];
extern u8 data_00748F54[];
extern u8 data_00748F5C[];
extern u8 data_00748F64[];
extern u8 data_00748F6C[];
extern u8 data_00748F74[];
extern u8 data_00748F7C[];
extern u8 data_00748F84[];
extern u8 data_00748F8C[];
extern u8 data_00748F9C[];
extern u8 data_00748FA4[];
extern u8 data_00748FAC[];
extern u8 data_00748FB4[];
extern u8 data_00748FBC[];
extern u8 data_00748FC4[];
extern u8 data_00748FCC[];
extern u8 data_00748FD4[];
extern u8 data_00748FDC[];
extern u8 data_00748FE4[];
extern u8 data_00748FEC[];
extern u8 data_00748FF4[];
extern u8 data_00748FFC[];
extern u8 data_00749004[];
extern u8 data_0074900C[];
extern u8 data_00749014[];
extern u8 data_0074901C[];
extern u8 data_00749024[];
extern u8 data_0074902C[];
extern u8 data_00749034[];
extern u8 data_0074903C[];
extern u8 data_00749044[];
extern u8 data_0074904C[];
extern u8 data_00749054[];
extern u8 data_0074905C[];
extern u8 data_00749064[];
extern u8 data_0074906C[];
extern u8 data_00749074[];
extern u8 data_0074907C[];
extern u8 data_00749084[];
extern u8 data_0074908C[];
extern u8 data_0074929C[];
extern u8 data_007492A4[];
extern u8 data_007492AC[];
extern u8 data_007492B4[];
extern u8 data_007492BC[];
extern u8 data_007492C4[];
extern u8 data_007492CC[];
extern u8 data_007492D4[];
extern u8 data_007492DC[];
extern u8 data_007492E4[];
extern u8 data_007492EC[];
extern u8 data_007492F4[];
extern u8 data_007492FC[];
extern u8 data_00749304[];
extern u8 data_0074930C[];
extern u8 data_00749314[];
extern u8 data_0074931C[];
extern u8 data_00749324[];
extern u8 data_0074932C[];
extern u8 data_00749334[];
extern u8 data_0074933C[];
extern u8 data_00749344[];
extern u8 data_0074934C[];
extern u8 data_00749354[];
extern u8 data_0074935C[];
extern u8 data_00749364[];
extern u8 data_0074936C[];
extern u8 data_00749374[];
extern u8 data_0074937C[];
extern u8 data_00749384[];
extern u8 data_0074938C[];
extern sead::Vector3f sShadowLinkTornadeRodOffset;
extern sead::Vector3f sShadowLinkTornadeRodShift;
extern u8 data_0079B9D8[];
extern u8 data_0079B9E0[];
extern u8 data_0079B9E8[];
extern u8 data_0079B9F0[];
extern u8 data_0079B9F8[];
extern u8 data_0079BA00[];
extern u8 data_0079C044[];
extern u8 data_0079C04C[];
extern u8 data_0079C054[];
extern u8 data_0079C064[];
extern u8 data_0079C14C[];
extern u8 data_0079C154[];
extern u8 data_0079C15C[];
extern u8 data_0079C16C[];
extern u8 data_0079C32C[];
extern u8 data_0079C334[];
extern u8 data_0079C33C[];
extern u8 data_0079C34C[];
extern u8 data_0079C354[];
extern u8 data_0079C35C[];
extern u8 data_0079C36C[];
extern u8 data_0079C374[];
extern u8 data_0079C37C[];
extern u8 data_0079C44C[];
extern u8 data_0079C454[];
extern u8 data_0079C45C[];
extern u8 data_0079C46C[];
extern u8 data_0079C474[];
extern u8 data_0079C47C[];
extern u8 data_0079C48C[];
extern u8 data_0079C494[];

void initTimeouts_005F8E9C()
{
    sTimeouts_00722A28.mInfiniteLow = -1;
    sTimeouts_00722A28.mInfiniteHigh = -1;
    sTimeouts_00722A28.mZeroLow = 0;
    sTimeouts_00722A28.mZeroHigh = 0;
}

void initTimeouts_005F8EC8()
{
    sTimeouts_00722A50.mInfiniteLow = -1;
    sTimeouts_00722A50.mInfiniteHigh = -1;
    sTimeouts_00722A50.mZeroLow = 0;
    sTimeouts_00722A50.mZeroHigh = 0;
}

void initTypeInfos_005F8EF4()
{
    sTypeInfo_00714C64 = (s32)&sTypeInfo_00714C98;
    sTypeInfo_00714C68 = (s32)&sTypeInfo_00714C98;
}

void initTimeouts_005F8F18()
{
    sTimeouts_00715988.mInfiniteLow = -1;
    sTimeouts_00715988.mInfiniteHigh = -1;
    sTimeouts_00715988.mZeroLow = 0;
    sTimeouts_00715988.mZeroHigh = 0;
}

void initTimeouts_005F8F44()
{
    sTimeouts_007258B8.mInfiniteLow = -1;
    sTimeouts_007258B8.mInfiniteHigh = -1;
    sTimeouts_007258B8.mZeroLow = 0;
    sTimeouts_007258B8.mZeroHigh = 0;
}

void initTimeouts_005F8F70()
{
    sTimeouts_007151B8.mInfiniteLow = -1;
    sTimeouts_007151B8.mInfiniteHigh = -1;
    sTimeouts_007151B8.mZeroLow = 0;
    sTimeouts_007151B8.mZeroHigh = 0;
}

void initShadowLinkBoomerangStatics()
{
    sShadowLinkBoomerangTimeouts.mInfiniteLow = -1;
    sShadowLinkBoomerangTimeouts.mInfiniteHigh = -1;
    sShadowLinkBoomerangTimeouts.mZeroLow = 0;
    sShadowLinkBoomerangTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames24) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_007470E4) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007470EC) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007470F4) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007470FC) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00747104) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_0074710C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00747114) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_0074711C) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00747124) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_0074712C) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00747134) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_0074713C) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00747144) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_0074714C) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00747154) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_0074715C) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00747164) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_0074716C) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00747174) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_0074717C) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00747184) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_0074718C) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00747194) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_0074719C) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_007471A4) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_007471AC) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_007471B4) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_007471BC) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_007471C4) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_007471CC) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_007471D4) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sShadowLinkBoomerangOffset.x = 0.0f;
    sShadowLinkBoomerangOffset.y = 0.6f;
    sShadowLinkBoomerangOffset.z = 0.5f;
    sShadowLinkBoomerangShift.x = 0.0f;
    sShadowLinkBoomerangShift.y = 0.0f;
    sShadowLinkBoomerangShift.z = -0.3f;
}

void initShadowLinkKandelaarStatics()
{
    sShadowLinkKandelaarTimeouts.mInfiniteLow = -1;
    sShadowLinkKandelaarTimeouts.mInfiniteHigh = -1;
    sShadowLinkKandelaarTimeouts.mZeroLow = 0;
    sShadowLinkKandelaarTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames4) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00747C74) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747C7C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00747C84) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747C8C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00747C94) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747C9C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00747CA4) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747CAC) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00747CB4) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747CBC) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00747CC4) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747CCC) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00747CD4) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747CDC) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00747CE4) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00747CEC) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00747CF4) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00747CFC) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00747D04) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00747D0C) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00747D14) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00747D1C) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00747D24) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00747D2C) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00747D34) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00747D3C) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00747D44) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00747D4C) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00747D54) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00747D5C) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00747D64) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    data_0070B0A8 = degToAngle(0.0f);
}

void initShadowLinkStateStatics()
{
    sShadowLinkStateTimeouts.mInfiniteLow = -1;
    sShadowLinkStateTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateTimeouts.mZeroLow = 0;
    sShadowLinkStateTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames1) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074829C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007482A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007482AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007482B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007482BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007482C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007482CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007482D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007482DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007482E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007482EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007482F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007482FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748304) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074830C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748314) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074831C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748324) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074832C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748334) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074833C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748344) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074834C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748354) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074835C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748364) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074836C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748374) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074837C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748384) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074838C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkStateBombStatics()
{
    sShadowLinkStateBombTimeouts.mInfiniteLow = -1;
    sShadowLinkStateBombTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateBombTimeouts.mZeroLow = 0;
    sShadowLinkStateBombTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames9) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074839C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007483A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007483AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007483B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007483BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007483C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007483CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007483D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007483DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007483E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007483EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007483F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007483FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748404) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074840C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748414) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074841C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748424) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074842C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748434) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074843C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748444) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074844C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748454) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074845C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748464) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074846C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748474) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074847C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748484) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074848C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkStateDashStatics()
{
    sShadowLinkStateDashTimeouts.mInfiniteLow = -1;
    sShadowLinkStateDashTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateDashTimeouts.mZeroLow = 0;
    sShadowLinkStateDashTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames7) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074859C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007485A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007485AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007485B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007485BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007485C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007485CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007485D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007485DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007485E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007485EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007485F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007485FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748604) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074860C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748614) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074861C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748624) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074862C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748634) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074863C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748644) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074864C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748654) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074865C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748664) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074866C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748674) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074867C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748684) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074868C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkStateItemStatics()
{
    sShadowLinkStateItemTimeouts.mInfiniteLow = -1;
    sShadowLinkStateItemTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateItemTimeouts.mZeroLow = 0;
    sShadowLinkStateItemTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames8) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00748B9C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00748BA4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00748BAC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00748BB4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00748BBC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00748BC4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00748BCC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00748BD4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00748BDC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00748BE4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00748BEC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00748BF4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00748BFC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748C04) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00748C0C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748C14) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00748C1C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748C24) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00748C2C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748C34) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00748C3C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748C44) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00748C4C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748C54) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00748C5C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748C64) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00748C6C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748C74) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00748C7C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748C84) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00748C8C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initTimeouts_005FA38C()
{
    sTimeouts_007131E0.mInfiniteLow = -1;
    sTimeouts_007131E0.mInfiniteHigh = -1;
    sTimeouts_007131E0.mZeroLow = 0;
    sTimeouts_007131E0.mZeroHigh = 0;
}

void initItemSlotStatics()
{
    sItemSlotTimeouts.mInfiniteLow = -1;
    sItemSlotTimeouts.mInfiniteHigh = -1;
    sItemSlotTimeouts.mZeroLow = 0;
    sItemSlotTimeouts.mZeroHigh = 0;
    new ((void*)sItemSlotAnimNames) sead::SafeString("Loop");
    new ((void*)data_0079B9D8) sead::SafeString("OnOff");
    new ((void*)data_0079B9E0) sead::SafeString("OnOff");
    new ((void*)data_0079B9E8) sead::SafeString("Decide");
    new ((void*)data_0079B9F0) sead::SafeString("SelectItem");
    new ((void*)data_0079B9F8) sead::SafeString("ScrollR");
    new ((void*)data_0079BA00) sead::SafeString("ScrollL");
    __aeabi_atexit();
}

void initSRCRecordListWindowStatics()
{
    sSRCRecordListWindowTimeouts.mInfiniteLow = -1;
    sSRCRecordListWindowTimeouts.mInfiniteHigh = -1;
    sSRCRecordListWindowTimeouts.mZeroLow = 0;
    sSRCRecordListWindowTimeouts.mZeroHigh = 0;
    new ((void*)sSRCRecordListScrollTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C14C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C154) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C15C) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSRCRecordListWindowName) sead::SafeString("Gm_SRCRecordListT");
    new ((void*)&sSRCRecordListIndexWindowName) sead::SafeString("Gm_SRCRecordListIndexT");
    new ((void*)sSRCRecordListScrollTAnimNames) sead::SafeString("In");
    new ((void*)data_0079C16C) sead::SafeString("Out");
    __aeabi_atexit();
}

void initAnalogTimerStatics()
{
    sAnalogTimerTimeouts.mInfiniteLow = -1;
    sAnalogTimerTimeouts.mInfiniteHigh = -1;
    sAnalogTimerTimeouts.mZeroLow = 0;
    sAnalogTimerTimeouts.mZeroHigh = 0;
    new ((void*)sAnalogTimerTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C44C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C454) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C45C) sead::SafeString("N_ArrowR_00");
    new ((void*)&sAnalogTimerTLayoutName) sead::SafeString("Gm_AnalogTimerT");
    new ((void*)sAnalogTimerTAnimNames) sead::SafeString("In");
    new ((void*)data_0079C46C) sead::SafeString("Out");
    new ((void*)data_0079C474) sead::SafeString("Meter");
    new ((void*)data_0079C47C) sead::SafeString("Attention");
    __aeabi_atexit();
}

void initAppletStartStatics()
{
    sAppletStartTimeouts.mInfiniteLow = -1;
    sAppletStartTimeouts.mInfiniteHigh = -1;
    sAppletStartTimeouts.mZeroLow = 0;
    sAppletStartTimeouts.mZeroHigh = 0;
}

void initTimeouts_005FA770()
{
    sTimeouts_00714DC0.mInfiniteLow = -1;
    sTimeouts_00714DC0.mInfiniteHigh = -1;
    sTimeouts_00714DC0.mZeroLow = 0;
    sTimeouts_00714DC0.mZeroHigh = 0;
}

void initGraphicsMemoryMgrStatics()
{
    sGraphicsMemoryMgrTimeouts.mInfiniteLow = -1;
    sGraphicsMemoryMgrTimeouts.mInfiniteHigh = -1;
    sGraphicsMemoryMgrTimeouts.mZeroLow = 0;
    sGraphicsMemoryMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_005FA7C8()
{
    sTimeouts_00716668.mInfiniteLow = -1;
    sTimeouts_00716668.mInfiniteHigh = -1;
    sTimeouts_00716668.mZeroLow = 0;
    sTimeouts_00716668.mZeroHigh = 0;
}

void initShadowLinkPracticeStatics()
{
    sShadowLinkPracticeTimeouts.mInfiniteLow = -1;
    sShadowLinkPracticeTimeouts.mInfiniteHigh = -1;
    sShadowLinkPracticeTimeouts.mZeroLow = 0;
    sShadowLinkPracticeTimeouts.mZeroHigh = 0;
    new ((void*)&sPracticeMessageFile) sead::SafeString("DefaultShadowLink");
    new ((void*)&sPracticePlayerNameLabel) sead::SafeString("dsl_cross_old_man");
    new ((void*)&sPracticeUserNameLabel) sead::SafeString("dsl_user_name_00");
    __aeabi_atexit();
}

void initShadowLinkRoomsStatics()
{
    sShadowLinkRoomsTimeouts.mInfiniteLow = -1;
    sShadowLinkRoomsTimeouts.mInfiniteHigh = -1;
    sShadowLinkRoomsTimeouts.mZeroLow = 0;
    sShadowLinkRoomsTimeouts.mZeroHigh = 0;
    new ((void*)&sCrossBoardMessageName) sead::SafeString("CrossBoard");
    new ((void*)data_00709FCC) sead::SafeString("cross_board_hint_light_13");
    new ((void*)data_00709FDC) sead::SafeString("cross_board_hint_light_2C");
    new ((void*)data_00709FEC) sead::SafeString("cross_board_hint_light_2B");
    new ((void*)data_00709FFC) sead::SafeString("cross_board_hint_light_23");
    new ((void*)data_0070A00C) sead::SafeString("cross_board_hint_light_14");
    new ((void*)data_0070A01C) sead::SafeString("cross_board_hint_light_03");
    new ((void*)data_0070A02C) sead::SafeString("cross_board_hint_light_08");
    new ((void*)data_0070A03C) sead::SafeString("cross_board_hint_light_0A");
    new ((void*)data_0070A04C) sead::SafeString("cross_board_hint_light_11");
    new ((void*)data_0070A05C) sead::SafeString("cross_board_hint_light_12");
    new ((void*)data_0070A06C) sead::SafeString("cross_board_hint_light_16");
    new ((void*)data_0070A07C) sead::SafeString("cross_board_hint_light_22");
    new ((void*)data_0070A08C) sead::SafeString("cross_board_hint_light_27");
    new ((void*)data_0070A09C) sead::SafeString("cross_board_hint_light_2A");
    new ((void*)data_0070A0AC) sead::SafeString("cross_board_hint_light_2D");
    new ((void*)data_0070A0BC) sead::SafeString("cross_board_hint_light_36");
    new ((void*)data_0070A0CC) sead::SafeString("cross_board_hint_light_37");
    new ((void*)data_0070A0DC) sead::SafeString("cross_board_hint_light_39");
    new ((void*)data_0070A0EC) sead::SafeString("cross_board_hint_dark_01");
    new ((void*)data_0070A0FC) sead::SafeString("cross_board_hint_dark_07");
    new ((void*)data_0070A10C) sead::SafeString("cross_board_hint_dark_18");
    new ((void*)data_0070A11C) sead::SafeString("cross_board_hint_dark_23");
    new ((void*)data_0070A12C) sead::SafeString("cross_board_hint_dark_26");
    new ((void*)data_0070A13C) sead::SafeString("cross_board_hint_dark_36");
    new ((void*)data_0070A14C) sead::SafeString("cross_board_hint_dark_38");
    new ((void*)data_0070A15C) sead::SafeString("cross_board_hint_dark_3B");
    new ((void*)data_0070A16C) sead::SafeString("cross_board_hint_dark_2C");
    new ((void*)data_0070A17C) sead::SafeString("cross_board_hint_dark_03");
    new ((void*)data_0070A18C) sead::SafeString("cross_board_hint_dark_14");
    __aeabi_atexit();
}

void initShadowLinkStateArrowStatics()
{
    sShadowLinkStateArrowTimeouts.mInfiniteLow = -1;
    sShadowLinkStateArrowTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateArrowTimeouts.mZeroLow = 0;
    sShadowLinkStateArrowTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames35) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074819C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007481A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007481AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007481B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007481BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007481C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007481CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007481D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007481DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007481E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007481EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007481F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007481FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748204) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074820C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748214) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074821C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748224) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074822C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748234) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074823C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748244) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074824C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748254) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074825C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748264) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074826C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748274) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074827C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748284) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074828C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkStateSwordStatics()
{
    sShadowLinkStateSwordTimeouts.mInfiniteLow = -1;
    sShadowLinkStateSwordTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateSwordTimeouts.mZeroLow = 0;
    sShadowLinkStateSwordTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames15) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00748F9C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00748FA4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00748FAC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00748FB4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00748FBC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00748FC4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00748FCC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00748FD4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00748FDC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00748FE4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00748FEC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00748FF4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00748FFC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00749004) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074900C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00749014) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074901C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00749024) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074902C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00749034) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074903C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00749044) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074904C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00749054) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074905C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00749064) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074906C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00749074) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074907C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00749084) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074908C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkTornadeRodStatics()
{
    sShadowLinkTornadeRodTimeouts.mInfiniteLow = -1;
    sShadowLinkTornadeRodTimeouts.mInfiniteHigh = -1;
    sShadowLinkTornadeRodTimeouts.mZeroLow = 0;
    sShadowLinkTornadeRodTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames25) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074929C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007492A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007492AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007492B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007492BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007492C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007492CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007492D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007492DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007492E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007492EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007492F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007492FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00749304) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074930C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00749314) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074931C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00749324) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074932C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00749334) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074933C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00749344) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074934C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00749354) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074935C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00749364) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074936C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00749374) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074937C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00749384) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074938C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sShadowLinkTornadeRodOffset.x = 0.0f;
    sShadowLinkTornadeRodOffset.y = 0.6f;
    sShadowLinkTornadeRodOffset.z = 0.5f;
    sShadowLinkTornadeRodShift.x = 0.0f;
    sShadowLinkTornadeRodShift.y = 0.0f;
    sShadowLinkTornadeRodShift.z = -0.3f;
}

void initTimeouts_005FB7E4()
{
    sTimeouts_00712F18.mInfiniteLow = -1;
    sTimeouts_00712F18.mInfiniteHigh = -1;
    sTimeouts_00712F18.mZeroLow = 0;
    sTimeouts_00712F18.mZeroHigh = 0;
}

void initTimeouts_005FB810()
{
    sTimeouts_00712F48.mInfiniteLow = -1;
    sTimeouts_00712F48.mInfiniteHigh = -1;
    sTimeouts_00712F48.mZeroLow = 0;
    sTimeouts_00712F48.mZeroHigh = 0;
}

void initSRCMedalWindowStatics()
{
    sSRCMedalWindowTimeouts.mInfiniteLow = -1;
    sSRCMedalWindowTimeouts.mInfiniteHigh = -1;
    sSRCMedalWindowTimeouts.mZeroLow = 0;
    sSRCMedalWindowTimeouts.mZeroHigh = 0;
    new ((void*)sSRCRecordListTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C044) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C04C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C054) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSRCRecordListLayoutName) sead::SafeString("Gm_SRCRecordListT");
    new ((void*)&sSRCRecordListIndexLayoutName) sead::SafeString("Gm_SRCRecordListIndexT");
    new ((void*)sSRCRecordListTAnimNames) sead::SafeString("In");
    new ((void*)data_0079C064) sead::SafeString("Out");
    __aeabi_atexit();
}

void initAreaMapArrowStatics()
{
    sAreaMapArrowTimeouts.mInfiniteLow = -1;
    sAreaMapArrowTimeouts.mInfiniteHigh = -1;
    sAreaMapArrowTimeouts.mZeroLow = 0;
    sAreaMapArrowTimeouts.mZeroHigh = 0;
    new ((void*)sAreaMapArrowArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C32C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C334) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C33C) sead::SafeString("N_ArrowR_00");
    new ((void*)&sAreaMapArrowLayoutName) sead::SafeString("Gm_AreaMapArrow");
    new ((void*)sAreaMapArrowInAnimNames) sead::SafeString("InT");
    new ((void*)data_0079C34C) sead::SafeString("InB");
    new ((void*)data_0079C354) sead::SafeString("InL");
    new ((void*)data_0079C35C) sead::SafeString("InR");
    new ((void*)sAreaMapArrowOutAnimNames) sead::SafeString("OutT");
    new ((void*)data_0079C36C) sead::SafeString("OutB");
    new ((void*)data_0079C374) sead::SafeString("OutL");
    new ((void*)data_0079C37C) sead::SafeString("OutR");
    __aeabi_atexit();
}

void initDigitalTimerStatics()
{
    sDigitalTimerTimeouts.mInfiniteLow = -1;
    sDigitalTimerTimeouts.mInfiniteHigh = -1;
    sDigitalTimerTimeouts.mZeroLow = 0;
    sDigitalTimerTimeouts.mZeroHigh = 0;
    new ((void*)&sDigitalTimerLayoutName) sead::SafeString("Gm_DigitalTimerT");
    new ((void*)sDigitalTimerTAnimNames) sead::SafeString("InOut");
    new ((void*)data_0079C48C) sead::SafeString("InOut");
    new ((void*)data_0079C494) sead::SafeString("Count");
    __aeabi_atexit();
}

void initTimeouts_005FBC18()
{
    sTimeouts_00725888.mInfiniteLow = -1;
    sTimeouts_00725888.mInfiniteHigh = -1;
    sTimeouts_00725888.mZeroLow = 0;
    sTimeouts_00725888.mZeroHigh = 0;
}

void initTimeouts_005FBC44()
{
    sTimeouts_007256A0.mInfiniteLow = -1;
    sTimeouts_007256A0.mInfiniteHigh = -1;
    sTimeouts_007256A0.mZeroLow = 0;
    sTimeouts_007256A0.mZeroHigh = 0;
}

void initTimeouts_005FBC70()
{
    sTimeouts_00714E38.mInfiniteLow = -1;
    sTimeouts_00714E38.mInfiniteHigh = -1;
    sTimeouts_00714E38.mZeroLow = 0;
    sTimeouts_00714E38.mZeroHigh = 0;
}

void initTimeouts_005FBC9C()
{
    sTimeouts_00714F10.mInfiniteLow = -1;
    sTimeouts_00714F10.mInfiniteHigh = -1;
    sTimeouts_00714F10.mZeroLow = 0;
    sTimeouts_00714F10.mZeroHigh = 0;
}

void initTimeouts_005FBCC8()
{
    sTimeouts_0070BD38.mInfiniteLow = -1;
    sTimeouts_0070BD38.mInfiniteHigh = -1;
    sTimeouts_0070BD38.mZeroLow = 0;
    sTimeouts_0070BD38.mZeroHigh = 0;
}

void initShadowLinkHintGlassesStatics()
{
    sShadowLinkHintGlassesTimeouts.mInfiniteLow = -1;
    sShadowLinkHintGlassesTimeouts.mInfiniteHigh = -1;
    sShadowLinkHintGlassesTimeouts.mZeroLow = 0;
    sShadowLinkHintGlassesTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames16) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074762C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747634) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0074763C) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747644) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0074764C) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747654) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_0074765C) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747664) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0074766C) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747674) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_0074767C) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747684) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_0074768C) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747694) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074769C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_007476A4) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_007476AC) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_007476B4) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_007476BC) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_007476C4) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_007476CC) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_007476D4) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_007476DC) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_007476E4) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_007476EC) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_007476F4) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_007476FC) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00747704) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074770C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00747714) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074771C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkStateHammerStatics()
{
    sShadowLinkStateHammerTimeouts.mInfiniteLow = -1;
    sShadowLinkStateHammerTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateHammerTimeouts.mZeroLow = 0;
    sShadowLinkStateHammerTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames36) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074879C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007487A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007487AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007487B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007487BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007487C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007487CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007487D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007487DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007487E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007487EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007487F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007487FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748804) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074880C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748814) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074881C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748824) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074882C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748834) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074883C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748844) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074884C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748854) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074885C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748864) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074886C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748874) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074887C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748884) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074888C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkStateIceRodStatics()
{
    sShadowLinkStateIceRodTimeouts.mInfiniteLow = -1;
    sShadowLinkStateIceRodTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateIceRodTimeouts.mZeroLow = 0;
    sShadowLinkStateIceRodTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames33) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074899C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007489A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007489AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007489B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007489BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007489C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007489CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007489D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007489DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007489E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007489EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007489F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007489FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748A04) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00748A0C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748A14) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00748A1C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748A24) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00748A2C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748A34) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00748A3C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748A44) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00748A4C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748A54) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00748A5C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748A64) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00748A6C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748A74) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00748A7C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748A84) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00748A8C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkStateInsectStatics()
{
    sShadowLinkStateInsectTimeouts.mInfiniteLow = -1;
    sShadowLinkStateInsectTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateInsectTimeouts.mZeroLow = 0;
    sShadowLinkStateInsectTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames30) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00748A9C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00748AA4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00748AAC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00748AB4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00748ABC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00748AC4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00748ACC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00748AD4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00748ADC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00748AE4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00748AEC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00748AF4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00748AFC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748B04) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00748B0C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748B14) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00748B1C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748B24) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00748B2C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748B34) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00748B3C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748B44) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00748B4C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748B54) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00748B5C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748B64) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00748B6C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748B74) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00748B7C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748B84) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00748B8C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkStateShieldStatics()
{
    sShadowLinkStateShieldTimeouts.mInfiniteLow = -1;
    sShadowLinkStateShieldTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateShieldTimeouts.mZeroLow = 0;
    sShadowLinkStateShieldTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames6) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00748E9C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00748EA4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00748EAC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00748EB4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00748EBC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00748EC4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00748ECC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00748ED4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00748EDC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00748EE4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00748EEC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00748EF4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00748EFC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748F04) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00748F0C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748F14) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00748F1C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748F24) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00748F2C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748F34) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00748F3C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748F44) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00748F4C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748F54) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00748F5C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748F64) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00748F6C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748F74) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00748F7C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748F84) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00748F8C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initTimeouts_005FCD48()
{
    sTimeouts_007131A0.mInfiniteLow = -1;
    sTimeouts_007131A0.mInfiniteHigh = -1;
    sTimeouts_007131A0.mZeroLow = 0;
    sTimeouts_007131A0.mZeroHigh = 0;
}

void initTimeouts_005FCD74()
{
    sTimeouts_00713250.mInfiniteLow = -1;
    sTimeouts_00713250.mInfiniteHigh = -1;
    sTimeouts_00713250.mZeroLow = 0;
    sTimeouts_00713250.mZeroHigh = 0;
}

void initTimeouts_005FCDA0()
{
    sTimeouts_007256C0.mInfiniteLow = -1;
    sTimeouts_007256C0.mInfiniteHigh = -1;
    sTimeouts_007256C0.mZeroLow = 0;
    sTimeouts_007256C0.mZeroHigh = 0;
}

void initTimeouts_005FCDCC()
{
    sTimeouts_00714DB0.mInfiniteLow = -1;
    sTimeouts_00714DB0.mInfiniteHigh = -1;
    sTimeouts_00714DB0.mZeroLow = 0;
    sTimeouts_00714DB0.mZeroHigh = 0;
}

void initMadeUpEntryStatics()
{
    sMadeUpEntryTimeouts.mInfiniteLow = -1;
    sMadeUpEntryTimeouts.mInfiniteHigh = -1;
    sMadeUpEntryTimeouts.mZeroLow = 0;
    sMadeUpEntryTimeouts.mZeroHigh = 0;
    new ((void*)&sMadeUpMessageFile) sead::SafeString("DefaultShadowLink");
    new ((void*)&sMadeUpPlayerNamePrefix) sead::SafeString("dsl_player_");
    new ((void*)&sMadeUpUserNameLabel) sead::SafeString("dsl_user_name");
    __aeabi_atexit();
}

void initShadowLinkStateFireRodStatics()
{
    sShadowLinkStateFireRodTimeouts.mInfiniteLow = -1;
    sShadowLinkStateFireRodTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateFireRodTimeouts.mZeroLow = 0;
    sShadowLinkStateFireRodTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames37) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074869C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007486A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007486AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007486B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007486BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007486C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007486CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007486D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007486DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007486E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007486EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007486F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007486FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748704) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074870C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748714) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074871C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748724) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074872C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748734) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074873C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748744) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074874C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748754) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074875C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748764) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074876C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748774) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074877C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748784) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074878C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}
