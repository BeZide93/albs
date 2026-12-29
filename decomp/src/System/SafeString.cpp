#include "System/SafeStringFunctions.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorShapeTableGet.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MassYukaByun.hpp"
#include "Actor/Object/MassYukaByunGanon.hpp"
#include "Actor/Object/MassYukaByunHera.hpp"
#include "Actor/Object/MassYukaByunSand.hpp"
#include "Actor/Object/MassYukaPera.hpp"
#include "Actor/Object/MassYukaPeraDark.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Cutscene/DemoMgrRead5.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays14.hpp"
#include "System/StaticArrays5.hpp"
#include "Types.hpp"
#include <stdarg.h>

void func_00118528();
void func_00119A18();
void func_003A117C();
extern s32 data_007086E0;
extern s32 data_00709C90;
extern s32 sReactionWeaponNamesGuard;
extern s32 data_00709E18;
extern s32 data_0070D5B8;
extern u8 data_0072AB9C[];
extern u8 data_0072ABA4[];
extern u8 data_0072ABAC[];
extern u8 data_0072ABB4[];
extern u8 data_0072ABBC[];
extern u8 data_0072ABC4[];
extern u8 data_0072ABCC[];
extern u8 data_0072ABD4[];
extern u8 data_0072ABDC[];
extern u8 data_0072ABE4[];
extern u8 data_0072ABEC[];
extern u8 data_0072ABF4[];
extern u8 data_0072ABFC[];
extern u8 data_0072AC04[];
extern u8 data_0072AC0C[];
extern u8 data_0072AC14[];
extern u8 data_0072AC1C[];
extern u8 data_0072AC24[];
extern u8 data_0072AC2C[];
extern u8 data_0072AC34[];
extern u8 data_0072AC3C[];
extern u8 data_0072AC44[];
extern u8 data_0072AC4C[];
extern u8 data_0072AC54[];
extern u8 data_0072AC5C[];
extern u8 data_00730764[];
extern u8 data_0073076C[];
extern u8 data_00730774[];
extern u8 data_0073077C[];
extern u8 data_00730784[];
extern u8 data_0073078C[];
extern u8 data_00730794[];
extern u8 data_0073079C[];
extern u8 data_007307A4[];
extern u8 data_007307AC[];
extern u8 data_007307B4[];
extern u8 data_007307BC[];
extern u8 data_007307C4[];
extern u8 data_007307CC[];
extern u8 data_007307D4[];
extern const char* data_00734F90;
extern u8 data_00734F94[];
extern u8 data_00734F9C[];
extern u8 data_00734FA4[];
extern u8 data_00734FAC[];
extern u8 data_00734FB4[];
extern u8 data_00734FBC[];
extern u8 data_00734FC4[];
extern u8 data_00734FCC[];
extern u8 data_00734FD4[];
extern u8 data_00734FDC[];
extern u8 data_00734FE4[];
extern u8 data_00734FEC[];
extern u8 data_00734FF4[];
extern u8 data_00734FFC[];
extern u8 data_00735004[];
extern u8 data_0073500C[];
extern u8 data_00735014[];
extern u8 data_0073501C[];
extern u8 data_0073504C[];
extern u8 data_00735054[];
extern u8 data_0073505C[];
extern u8 data_00735064[];
extern u8 data_0073506C[];
extern u8 data_00735074[];
extern u8 data_0073507C[];
extern u8 data_00735084[];
extern u8 data_0073508C[];
extern u8 data_00735094[];
extern u8 data_0073509C[];
extern u8 data_007350A4[];
extern u8 data_007350AC[];
extern u8 data_007350B4[];
extern u8 data_007350BC[];
extern u8 data_007350C4[];
extern u8 data_007350CC[];
extern u8 data_007350D4[];
extern u8 data_007350DC[];
extern u8 data_007350E4[];
extern u8 data_007350EC[];
extern u8 data_007350F4[];
extern u8 data_007350FC[];
extern u8 data_00735104[];
extern u8 data_0073510C[];
extern u8 data_00735114[];
extern u8 data_0073511C[];
extern u8 data_00735124[];
extern u8 data_0073512C[];
extern u8 data_00735134[];
extern u8 data_0073513C[];
extern u8 data_00735144[];
extern u8 data_0073514C[];
extern u8 data_00735154[];
extern u8 data_0073515C[];
extern u8 data_00735164[];
extern u8 data_0073516C[];
extern u8 data_00735174[];
extern u8 data_0073517C[];
extern u8 data_00735184[];
extern u8 data_0073518C[];
extern u8 data_00735194[];
extern u8 data_0073519C[];
extern u8 data_007351A4[];
extern u8 data_007351AC[];
extern u8 data_007351B4[];
extern u8 data_007351BC[];
extern u8 data_007351C4[];
extern u8 data_007351CC[];
extern u8 data_007351D4[];
extern u8 data_007351DC[];
extern u8 data_007351E4[];
extern u8 data_007351EC[];
extern u8 data_007351F4[];
extern u8 data_007351FC[];
extern u8 data_00735204[];
extern u8 data_0073520C[];
extern u8 data_00735214[];
extern u8 data_0073521C[];
extern u8 data_00735224[];
extern u8 data_0073522C[];
extern u8 data_00735234[];
extern u8 data_0073523C[];
extern const char* data_0076EDCC;
extern u8 data_0076EDD0[];
extern u8 data_0076EDD8[];
extern u8 data_0076EDE0[];
extern u8 data_0076EDE8[];
extern u8 data_0076EDF0[];
extern u8 data_0076EDF8[];
extern u8 data_0076EE00[];
extern u8 data_0076EE08[];
extern u8 data_0076EE10[];
extern u8 data_0076EE18[];
extern u8 data_0076EE20[];
extern u8 data_0076EE28[];
extern u8 data_0076EE30[];
extern u8 data_0076EE38[];
extern u8 data_0076EE40[];
extern u8 data_0076EE48[];
extern u8 data_0076EE50[];
extern u8 data_0076EE58[];
extern u8 data_0076EE60[];
extern u8 data_0076EE68[];
extern u8 data_0076EE70[];
extern u8 data_0076EE78[];
extern u8 data_0076EE80[];
extern u8 data_0076EE88[];
extern u8 data_0076EE90[];
extern u8 data_0076EE98[];
extern u8 data_0076EEA0[];
extern u8 data_0076EEA8[];
extern u8 data_0076EEB0[];
extern u8 data_0076EEB8[];
extern u8 data_0076EEC0[];
extern u8 data_0076EEC8[];
extern u8 data_0076EED0[];
extern u8 data_0076EED8[];
extern u8 data_0076EEE0[];
extern u8 data_0076EEE8[];
extern u8 data_0076EEF0[];
extern u8 data_0076EEF8[];
extern u8 data_0076EF00[];
extern u8 data_0076EF08[];
extern u8 data_0076EF10[];
extern u8 data_0076EF18[];
extern u8 data_0076EF20[];
extern u8 data_0076EF28[];
extern u8 data_0076EF30[];
extern u8 data_0076EF38[];
extern u8 data_0076EF40[];
extern u8 data_0076EF48[];
extern u8 data_0076EF50[];
extern u8 data_0076EF58[];
extern u8 data_0076EF60[];
extern u8 data_0076EF68[];
extern u8 data_0076EF70[];
extern u8 data_0076EF78[];
extern u8 data_0076EF80[];
extern u8 data_0076EF88[];
extern u8 data_0076EF90[];
extern u8 data_0076EF98[];
extern u8 data_0076EFA0[];
extern u8 data_0076EFA8[];
extern u8 data_0076EFB0[];
extern u8 data_0076EFB8[];
extern u8 data_0076EFC0[];
extern u8 data_0076EFC8[];
extern u8 data_0076EFD0[];
extern u8 data_0076EFD8[];
extern u8 data_0076EFE0[];
extern u8 data_0076EFE8[];
extern u8 data_0076EFF0[];
extern u8 data_0076EFF8[];
extern u8 data_0076F000[];
extern u8 data_0076F008[];
extern u8 data_0076F010[];
extern u8 data_0076F018[];
extern u8 data_0076F020[];
extern u8 data_0076F028[];
extern u8 data_0076F030[];
extern u8 data_0076F038[];
extern u8 data_0076F040[];
extern u8 data_0076F048[];
extern u8 data_0076F050[];
extern u8 data_0076F058[];
extern u8 data_0076F060[];
extern u8 data_0076F068[];

void getReactionReleaseName(sead::SafeString* out, s32 index)
{
    if ((data_007086E0 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007086E0) != 0) {
        new ((void*)sReactionReleaseNames) sead::SafeString("Empty");
        new ((void*)data_0072AB9C) sead::SafeString("Normal_Low");
        new ((void*)data_0072ABA4) sead::SafeString("Normal");
        new ((void*)data_0072ABAC) sead::SafeString("Normal_High");
        new ((void*)data_0072ABB4) sead::SafeString("Rupee_Low");
        new ((void*)data_0072ABBC) sead::SafeString("Rupee");
        new ((void*)data_0072ABC4) sead::SafeString("Rupee_High");
        new ((void*)data_0072ABCC) sead::SafeString("Heart");
        new ((void*)data_0072ABD4) sead::SafeString("Rupee_1");
        new ((void*)data_0072ABDC) sead::SafeString("Rupee_5");
        new ((void*)data_0072ABE4) sead::SafeString("Rupee_20");
        new ((void*)data_0072ABEC) sead::SafeString("Rupee_50");
        new ((void*)data_0072ABF4) sead::SafeString("Rupee_100");
        new ((void*)data_0072ABFC) sead::SafeString("Rupee_300");
        new ((void*)data_0072AC04) sead::SafeString("Fairy");
        new ((void*)data_0072AC0C) sead::SafeString("Magic");
        new ((void*)data_0072AC14) sead::SafeString("Bee");
        new ((void*)data_0072AC1C) sead::SafeString("Grass");
        new ((void*)data_0072AC24) sead::SafeString("MediumSoldier");
        new ((void*)data_0072AC2C) sead::SafeString("LiverPurple");
        new ((void*)data_0072AC34) sead::SafeString("LiverBlue");
        new ((void*)data_0072AC3C) sead::SafeString("LiverYellow");
        new ((void*)data_0072AC44) sead::SafeString("Rare");
        new ((void*)data_0072AC4C) sead::SafeString("Grass_Giri_Light");
        new ((void*)data_0072AC54) sead::SafeString("Grass_Giri_Dark");
        new ((void*)data_0072AC5C) sead::SafeString("Max");
    }
    field<s32>(out, 0x0) = (s32)data_006F5988;
    out->mStringTop = sReactionReleaseNames[index].mStringTop;
}

// The player hangs a little below the middle of the body.
void makeEatenPlayerMatrix(sead::Matrix34f* out, sead::Matrix34f* bodyMatrix)
{
    if (out) {
        out->m[0][0] = bodyMatrix->m[0][0];
        out->m[0][1] = bodyMatrix->m[0][1];
        out->m[0][2] = bodyMatrix->m[0][2];
        out->m[0][3] = bodyMatrix->m[0][1] * -0.495f + bodyMatrix->m[0][2] * 0.0f + (bodyMatrix->m[0][3] + bodyMatrix->m[0][0] * 0.0f);
        out->m[1][0] = bodyMatrix->m[1][0];
        out->m[1][1] = bodyMatrix->m[1][1];
        out->m[1][2] = bodyMatrix->m[1][2];
        out->m[1][3] = bodyMatrix->m[1][1] * -0.495f + bodyMatrix->m[1][2] * 0.0f + (bodyMatrix->m[1][3] + bodyMatrix->m[1][0] * 0.0f);
        out->m[2][0] = bodyMatrix->m[2][0];
        out->m[2][1] = bodyMatrix->m[2][1];
        out->m[2][2] = bodyMatrix->m[2][2];
        out->m[2][3] = bodyMatrix->m[2][1] * -0.495f + bodyMatrix->m[2][2] * 0.0f + (bodyMatrix->m[2][3] + bodyMatrix->m[2][0] * 0.0f);
    }
}

void checkMedium(ActorBase* actor)
{
    if (!sMedium) {
        EnemyMedium* enemyMedium = sead::DynamicCast<EnemyMedium>(actor);
        if (enemyMedium) {
            s32 v = (u8)(u16)enemyMedium->mArgs[1];
            s32 v2 = (u32)v < 4 && (u32)v >= 2 ? v - 2 : -1;
            if ((v2 >> 0x1F) + 1 == 0) sMedium = enemyMedium;
        }
    }
}

// The names of the lights and fogs for each kind of place: fields, caves, each dungeon and so on.
void getEnvironmentName(sead::SafeString* out, s32 environment)
{
    if ((data_00709E18 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00709E18) != 0) {
        new ((void*)sSceneEnvNames) sead::SafeString("FieldLight");
        new ((void*)data_0073504C) sead::SafeString("FieldDark");
        new ((void*)data_00735054) sead::SafeString("IndoorLight");
        new ((void*)data_0073505C) sead::SafeString("IndoorDark");
        new ((void*)data_00735064) sead::SafeString("CaveLight");
        new ((void*)data_0073506C) sead::SafeString("CaveDark");
        new ((void*)data_00735074) sead::SafeString("Dummy7");
        new ((void*)data_0073507C) sead::SafeString("CrossBattle");
        new ((void*)data_00735084) sead::SafeString("Demo");
        new ((void*)data_0073508C) sead::SafeString("DungeonEast");
        new ((void*)data_00735094) sead::SafeString("DungeonWind");
        new ((void*)data_0073509C) sead::SafeString("DungeonHera");
        new ((void*)data_007350A4) sead::SafeString("DungeonCastle");
        new ((void*)data_007350AC) sead::SafeString("DungeonDark");
        new ((void*)data_007350B4) sead::SafeString("DungeonWater");
        new ((void*)data_007350BC) sead::SafeString("DungeonDokuro");
        new ((void*)data_007350C4) sead::SafeString("DungeonHagure");
        new ((void*)data_007350CC) sead::SafeString("DungeonIce");
        new ((void*)data_007350D4) sead::SafeString("DungeonSand");
        new ((void*)data_007350DC) sead::SafeString("DungeonKame");
        new ((void*)data_007350E4) sead::SafeString("DungeonGanon");
        new ((void*)data_007350EC) sead::SafeString("DungeonBoss");
        new ((void*)data_007350F4) sead::SafeString("AttractionLight");
        new ((void*)data_007350FC) sead::SafeString("AttractionDark");
        new ((void*)data_00735104) sead::SafeString("EnemyAttackS");
        new ((void*)data_0073510C) sead::SafeString("EnemyAttackM");
        new ((void*)data_00735114) sead::SafeString("EnemyAttackL");
        new ((void*)data_0073511C) sead::SafeString("Dummy28");
        new ((void*)data_00735124) sead::SafeString("Dummy29");
        new ((void*)data_0073512C) sead::SafeString("Dummy30");
        new ((void*)data_00735134) sead::SafeString("Dummy31");
        new ((void*)data_0073513C) sead::SafeString("Dummy32");
        new ((void*)data_00735144) sead::SafeString("E3Field");
        new ((void*)data_0073514C) sead::SafeString("Dummy34");
        new ((void*)data_00735154) sead::SafeString("Dummy35");
        new ((void*)data_0073515C) sead::SafeString("Dummy36");
        new ((void*)data_00735164) sead::SafeString("TestLocalize");
        new ((void*)data_0073516C) sead::SafeString("TestCrossBattle");
        new ((void*)data_00735174) sead::SafeString("TestDemo");
        new ((void*)data_0073517C) sead::SafeString("TestSystem");
        new ((void*)data_00735184) sead::SafeString("TestDesigner");
        new ((void*)data_0073518C) sead::SafeString("TestTominaga");
        new ((void*)data_00735194) sead::SafeString("TestYamada");
        new ((void*)data_0073519C) sead::SafeString("TestYamamura");
        new ((void*)data_007351A4) sead::SafeString("TestMouri");
        new ((void*)data_007351AC) sead::SafeString("TestNakamura");
        new ((void*)data_007351B4) sead::SafeString("TestSakuraba");
        new ((void*)data_007351BC) sead::SafeString("TestOkane");
        new ((void*)data_007351C4) sead::SafeString("TestIkkaku");
        new ((void*)data_007351CC) sead::SafeString("TestTakeuchi");
        new ((void*)data_007351D4) sead::SafeString("TestSakasai");
        new ((void*)data_007351DC) sead::SafeString("TestIwata");
        new ((void*)data_007351E4) sead::SafeString("TestShikata");
        new ((void*)data_007351EC) sead::SafeString("TestKanno");
        new ((void*)data_007351F4) sead::SafeString("TestImamura");
        new ((void*)data_007351FC) sead::SafeString("TestSRD");
        new ((void*)data_00735204) sead::SafeString("TestMinato");
        new ((void*)data_0073520C) sead::SafeString("TestYamashitaY");
        new ((void*)data_00735214) sead::SafeString("TestKiuchi");
        new ((void*)data_0073521C) sead::SafeString("TestNarita");
        new ((void*)data_00735224) sead::SafeString("TestShirakawa");
        new ((void*)data_0073522C) sead::SafeString("TestAkama");
        new ((void*)data_00735234) sead::SafeString("Dummy63");
        new ((void*)data_0073523C) sead::SafeString("Dummy64");
    }
    field<s32>(out, 0x0) = (s32)data_006F5988;
    out->mStringTop = sSceneEnvNames[environment].mStringTop;
}

ModelCreateArg::ModelCreateArg(ModelData* modelData)
    : mPath((const char*)data_006C57E0), mName((const char*)data_006C57E0)
{
    mModelData = modelData;
    mSource = NULL;
    mFlags = 0;
    mSharesMaterials = true;
    mModelKind = 0;
    unk1D = 0;
    mSkeletonState = NULL;
    mMaterialStates = NULL;
    mCommandHeap = NULL;
    mMaterialHeap = NULL;
    unk2C = 0;
    unk28 = 0;
    unk39 = 0xC4;
}

void getActorName(sead::SafeString* out, s32 id)
{
    field<s32>(out, 0x0) = (s32)data_006F5988;
    out->mStringTop = (u32)id < 0x280 ? sActorNames[id].mStringTop : NULL;
}

ActorShapeTable* ActorShapeTable::init(const sead::SafeString& name)
{
    field<s32>(this, 0x0) = (s32)data_006F5988;
    mName.mStringTop = name.mStringTop;
    mIsValid = true;
    mSpawnKind = 1;
    mLightType = 0;
    mGroundMaterialMode = 0;
    mExtraName = -1;
    mMassByteSize = 4;
    mTiltBackRate = 0.0f;
    mTiltFrontRate = 0.5f;
    mExecutableDistance = 400.0f;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mShapes, (void*)&func_00118528, 16, 4);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mShadows, (void*)&func_00119A18, 0x1C, 4);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mHitAttrs, (void*)&func_003A117C, 0x38, 4);
    return this;
}

GetItemParam::GetItemParam()
{

}

void getReactionWeaponName(sead::SafeString* name, s32 index)
{
    const char* p;
    if (index == -1) {
        new (name) sead::SafeString("Unknown");
        return;
    }
    if (index == 0x1F) {
        p = "None";
        field<s32>(name, 0x0) = (s32)data_006F5988;
    } else {
        if ((sReactionWeaponNamesGuard & 1) == 0 && __cxa_guard_acquire(&sReactionWeaponNamesGuard) != 0) {
            new ((void*)sReactionWeaponNames) sead::SafeString("Object");
            new ((void*)data_00734F94) sead::SafeString("FirePillar");
            new ((void*)data_00734F9C) sead::SafeString("IcePillar");
            new ((void*)data_00734FA4) sead::SafeString("Magic");
            new ((void*)data_00734FAC) sead::SafeString("Shield");
            new ((void*)data_00734FB4) sead::SafeString("Sword");
            new ((void*)data_00734FBC) sead::SafeString("SwordBeam");
            new ((void*)data_00734FC4) sead::SafeString("Arrow");
            new ((void*)data_00734FCC) sead::SafeString("Hammer");
            new ((void*)data_00734FD4) sead::SafeString("Hookshot");
            new ((void*)data_00734FDC) sead::SafeString("Boomerang");
            new ((void*)data_00734FE4) sead::SafeString("Tornade");
            new ((void*)data_00734FEC) sead::SafeString("ShockWave");
            new ((void*)data_00734FF4) sead::SafeString("Kandelaar");
            new ((void*)data_00734FFC) sead::SafeString("Insectnet");
            new ((void*)data_00735004) sead::SafeString("Bomb");
            new ((void*)data_0073500C) sead::SafeString("Bomber");
            new ((void*)data_00735014) sead::SafeString("Body");
            new ((void*)data_0073501C) sead::SafeString("Max");
        }
        field<s32>(name, 0x0) = (s32)data_006F5988;
        p = (const char*)((s32*)&data_00734F90)[index * 2];
    }
    name->mStringTop = p;
}

void getReactionGroupName(sead::SafeString* name, s32 index)
{
    if ((data_00709C90 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00709C90) != 0) {
        new ((void*)sReactionGroupNames) sead::SafeString("Unknown");
        new ((void*)data_00730764) sead::SafeString("MapObj");
        new ((void*)data_0073076C) sead::SafeString("Enemy");
        new ((void*)data_00730774) sead::SafeString("EnemyItem");
        new ((void*)data_0073077C) sead::SafeString("Npc");
        new ((void*)data_00730784) sead::SafeString("Object");
        new ((void*)data_0073078C) sead::SafeString("Tag");
        new ((void*)data_00730794) sead::SafeString("Area");
        new ((void*)data_0073079C) sead::SafeString("PlayerBody");
        new ((void*)data_007307A4) sead::SafeString("PlayerSword");
        new ((void*)data_007307AC) sead::SafeString("PlayerHammer");
        new ((void*)data_007307B4) sead::SafeString("PlayerShield");
        new ((void*)data_007307BC) sead::SafeString("PlayerItem");
        new ((void*)data_007307C4) sead::SafeString("DoAction");
        new ((void*)data_007307CC) sead::SafeString("PlayerFlatBody");
        new ((void*)data_007307D4) sead::SafeString("Max");
    }
    field<s32>(name, 0x0) = (s32)data_006F5988;
    name->mStringTop = sReactionGroupNames[index].mStringTop;
}

void getActorExtraName(sead::SafeString* name, s32 index)
{
    const char* p;
    if ((u32)index >= 0x55) {
        p = "Unknown";
        field<s32>(name, 0x0) = (s32)data_006F5988;
    } else {
        if ((data_0070D5B8 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070D5B8) != 0) {
            new ((void*)sExtraNames) sead::SafeString("ShopManItem");
            new ((void*)data_0076EDD0) sead::SafeString("ShopManItemUra");
            new ((void*)data_0076EDD8) sead::SafeString("ItemHusband");
            new ((void*)data_0076EDE0) sead::SafeString("ShopManFortune");
            new ((void*)data_0076EDE8) sead::SafeString("ShopManFortuneUra");
            new ((void*)data_0076EDF0) sead::SafeString("NPCOctorok");
            new ((void*)data_0076EDF8) sead::SafeString("MiddleMan");
            new ((void*)data_0076EE00) sead::SafeString("DressWoman");
            new ((void*)data_0076EE08) sead::SafeString("OldLady");
            new ((void*)data_0076EE10) sead::SafeString("KakarikoBoy");
            new ((void*)data_0076EE18) sead::SafeString("NpcGameStadiumBoy");
            new ((void*)data_0076EE20) sead::SafeString("MobWoman");
            new ((void*)data_0076EE28) sead::SafeString("MiddleLady");
            new ((void*)data_0076EE30) sead::SafeString("KakarikoGirl");
            new ((void*)data_0076EE38) sead::SafeString("NpcGameStadiumGirl");
            new ((void*)data_0076EE40) sead::SafeString("Dwarf");
            new ((void*)data_0076EE48) sead::SafeString("DwarfUra");
            new ((void*)data_0076EE50) sead::SafeString("BlacksmithWife");
            new ((void*)data_0076EE58) sead::SafeString("BlacksmithWifeUra");
            new ((void*)data_0076EE60) sead::SafeString("Blacksmith");
            new ((void*)data_0076EE68) sead::SafeString("BlacksmithUra");
            new ((void*)data_0076EE70) sead::SafeString("OldLadyUra");
            new ((void*)data_0076EE78) sead::SafeString("MaskPriest");
            new ((void*)data_0076EE80) sead::SafeString("MaskWoman");
            new ((void*)data_0076EE88) sead::SafeString("GuardMan");
            new ((void*)data_0076EE90) sead::SafeString("MaskMan");
            new ((void*)data_0076EE98) sead::SafeString("NpcGameGiriGiriUra");
            new ((void*)data_0076EEA0) sead::SafeString("NpcGameGiriGiri");
            new ((void*)data_0076EEA8) sead::SafeString("NpcGameTower");
            new ((void*)data_0076EEB0) sead::SafeString("GossipMan");
            new ((void*)data_0076EEB8) sead::SafeString("MiniGameKokko");
            new ((void*)data_0076EEC0) sead::SafeString("CustomerUra");
            new ((void*)data_0076EEC8) sead::SafeString("Customer");
            new ((void*)data_0076EED0) sead::SafeString("BirdLift");
            new ((void*)data_0076EED8) sead::SafeString("Priest");
            new ((void*)data_0076EEE0) sead::SafeString("PriestUra");
            new ((void*)data_0076EEE8) sead::SafeString("CrossOldMan");
            new ((void*)data_0076EEF0) sead::SafeString("ZoraAttendant");
            new ((void*)data_0076EEF8) sead::SafeString("ShopManBomb");
            new ((void*)data_0076EF00) sead::SafeString("NpcGameTreasure");
            new ((void*)data_0076EF08) sead::SafeString("NpcGameTreasureUra");
            new ((void*)data_0076EF10) sead::SafeString("DungeonStart");
            new ((void*)data_0076EF18) sead::SafeString("DungeonGoal");
            new ((void*)data_0076EF20) sead::SafeString("Danpei");
            new ((void*)data_0076EF28) sead::SafeString("DanpeiUra");
            new ((void*)data_0076EF30) sead::SafeString("Thief");
            new ((void*)data_0076EF38) sead::SafeString("ThiefGirl");
            new ((void*)data_0076EF40) sead::SafeString("Climber");
            new ((void*)data_0076EF48) sead::SafeString("BridgeMan");
            new ((void*)data_0076EF50) sead::SafeString("BridgeManUra");
            new ((void*)data_0076EF58) sead::SafeString("TreasureHunter");
            new ((void*)data_0076EF60) sead::SafeString("TreasureHunterUra");
            new ((void*)data_0076EF68) sead::SafeString("MilkBarMaster");
            new ((void*)data_0076EF70) sead::SafeString("MilkBarMasterUra");
            new ((void*)data_0076EF78) sead::SafeString("NpcSoldier");
            new ((void*)data_0076EF80) sead::SafeString("BugMan");
            new ((void*)data_0076EF88) sead::SafeString("NPCHinox");
            new ((void*)data_0076EF90) sead::SafeString("BardFlute");
            new ((void*)data_0076EF98) sead::SafeString("MiddleManUra");
            new ((void*)data_0076EFA0) sead::SafeString("Scholar");
            new ((void*)data_0076EFA8) sead::SafeString("Commander");
            new ((void*)data_0076EFB0) sead::SafeString("NpcKinSta");
            new ((void*)data_0076EFB8) sead::SafeString("ShopManKinSta");
            new ((void*)data_0076EFC0) sead::SafeString("ShopManMagic");
            new ((void*)data_0076EFC8) sead::SafeString("ShopManMagicUra");
            new ((void*)data_0076EFD0) sead::SafeString("ShopManGoldenBee");
            new ((void*)data_0076EFD8) sead::SafeString("ShopManItemLake");
            new ((void*)data_0076EFE0) sead::SafeString("ShopManItemLakeUra");
            new ((void*)data_0076EFE8) sead::SafeString("LakeMan");
            new ((void*)data_0076EFF0) sead::SafeString("Bard");
            new ((void*)data_0076EFF8) sead::SafeString("FairyBigRupee");
            new ((void*)data_0076F000) sead::SafeString("NpcGameRaceStart");
            new ((void*)data_0076F008) sead::SafeString("NpcGameRaceGoal");
            new ((void*)data_0076F010) sead::SafeString("ShopManStallkeeper");
            new ((void*)data_0076F018) sead::SafeString("FairyBig");
            new ((void*)data_0076F020) sead::SafeString("BardFluteUra");
            new ((void*)data_0076F028) sead::SafeString("MiddleLadyUra");
            new ((void*)data_0076F030) sead::SafeString("TurtleMother");
            new ((void*)data_0076F038) sead::SafeString("TurtleWall");
            new ((void*)data_0076F040) sead::SafeString("TurtleBullied");
            new ((void*)data_0076F048) sead::SafeString("TurtleTurn");
            new ((void*)data_0076F050) sead::SafeString("CommanderUra");
            new ((void*)data_0076F058) sead::SafeString("MobWomanUra");
            new ((void*)data_0076F060) sead::SafeString("ShadowLink");
            new ((void*)data_0076F068) sead::SafeString("BirdUra");
        }
        field<s32>(name, 0x0) = (s32)data_006F5988;
        p = (const char*)((s32*)&data_0076EDCC)[index * 2];
    }
    name->mStringTop = p;
}

void func_00491180()
{

}

void func_00491184()
{

}

sead::BufferedSafeString* func_00491188(sead::BufferedSafeString* a0, const sead::SafeString& a1)
{
    a0->mStringTop = (const char*)((u8*)a0 + 0xC);
    a0->mBufferSize = 32;
    field<s32>(a0, 0x0) = (s32)data_006F7088;
    ((char*)a0->mStringTop)[31] = 0;
    field<s32>(a0, 0x0) = (s32)data_006F6BB8;
    a0->copy(a1);
    field<s32>(a0, 0x0) = (s32)data_006F5BF8;
    return a0;
}

void func_00491254()
{

}

void func_00491258()
{

}

void func_0049125C()
{

}

s32 sead::WBufferedSafeString::formatV(const char16* format, va_list args)
{
    const char16* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    s32 v = vswprintf((char16*)stringTop, bufferSize, format, args);
    if (v < 0 || v >= bufferSize) {
        v = bufferSize - 1;
        ((char16*)stringTop)[bufferSize - 1] = 0;
    }
    return v;
}

void getGetItemModelName(sead::SafeString* out, GetItem item)
{
    field<s32>(out, 0x0) = (s32)data_006F5988;
    out->mStringTop = sGetItemModelNames[item].mStringTop;
}

ModelLoadArg::ModelLoadArg(const sead::SafeString& name)
{
    mPath.mStringTop = (const char*)data_006C57E0;
    mInstanceHeap = NULL;
    mLoadDataHeap = NULL;
    mInstanceAlignment = 32;
    mLoadDataAlignment = 0;
    mLoadDataBuffer = NULL;
    mLoadDataBufferSize = 0;
    mFactory = NULL;
    mDevice = NULL;
    mDivSize = 0;
    new (&mFolder) sead::SafeString("World");
    mLevel = 7;
    mArchive = 4;
    unk36 = 0;
    mCopiesData = false;
    mIsUnlisted = false;
    mName.mStringTop = name.mStringTop;
    mHeap = NULL;
    mModelDevice = NULL;
    mLoadsToVram = true;
}

// Not a destructor: returns the name of the material animation. So does 00549E80.
sead::SafeString MassYukaByun::getMaterialAnimName()
{
    sead::SafeString result;
    new (&result) sead::SafeString("YukaByun");
    return result;
}

sead::SafeString MassYukaByunHera::getMaterialAnimName()
{
    sead::SafeString result;
    new (&result) sead::SafeString("YukaByunHera");
    return result;
}

sead::SafeString MassYukaByunSand::getMaterialAnimName()
{
    sead::SafeString result;
    new (&result) sead::SafeString("YukaByunSand");
    return result;
}

sead::SafeString MassYukaPera::getMaterialAnimName()
{
    sead::SafeString result;
    new (&result) sead::SafeString("YukaPera");
    return result;
}

sead::SafeString MassYukaPeraDark::getMaterialAnimName()
{
    sead::SafeString result;
    new (&result) sead::SafeString("YukaPeraDark");
    return result;
}

sead::SafeString MassYukaByunGanon::getMaterialAnimName()
{
    sead::SafeString result;
    new (&result) sead::SafeString("YukaByunGanon");
    return result;
}

void func_00688DDC(sead::BufferedSafeString* a0)
{
    new (a0) sead::BufferedSafeString((char*)((u8*)a0 + 0xC), 16);
    *((char*)a0->mStringTop) = 0;
    field<s32>(a0, 0x0) = (s32)data_006F5B94;
}

sead::BufferedSafeString* func_00688E10(sead::BufferedSafeString* a0, const sead::SafeString& a1)
{
    a0->mStringTop = (const char*)((u8*)a0 + 0xC);
    a0->mBufferSize = 0x100;
    field<s32>(a0, 0x0) = (s32)data_006F7088;
    ((char*)a0->mStringTop)[255] = 0;
    field<s32>(a0, 0x0) = (s32)data_006F6B90;
    a0->copy(a1);
    field<s32>(a0, 0x0) = (s32)data_006F5BD0;
    return a0;
}

void func_00688EDC(sead::BufferedSafeString* a0)
{
    new (a0) sead::BufferedSafeString((char*)((u8*)a0 + 0xC), 0x1E);
    *((char*)a0->mStringTop) = 0;
    field<s32>(a0, 0x0) = (s32)data_006F5BE4;
}

void func_00688F10(sead::BufferedSafeString* a0)
{
    a0->mStringTop = (const char*)((u8*)a0 + 0xC);
    a0->mBufferSize = 32;
    ((char*)a0->mStringTop)[31] = 0;
    *((char*)a0->mStringTop) = 0;
    field<s32>(a0, 0x0) = (s32)data_006F5BF8;
}

void sead::SafeString::assureTermination() const
{

}

void sead::WSafeString::assureTermination() const
{

}

void sead::BufferedSafeString::assureTermination() const
{
    ((char*)mStringTop)[mBufferSize - 1] = 0;
}
