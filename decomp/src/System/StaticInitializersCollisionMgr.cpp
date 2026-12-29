#include "System/StaticInitializersCollisionMgr.hpp"

#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Object/MojFanBase.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjSwordBeam.hpp"
#include "Cutscene/DemoChangeLightParamCommand.hpp"
#include "Event/EventSoundCommands.hpp"
#include "Library/Applet.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/GxCommands.hpp"
#include "Net/BoxName.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays19.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern S_001020C4* data_006A6D14;
extern u8 data_006A6D30[];
extern u8 data_006EFD90[];
extern s32 data_00709D54;
extern s32 data_00709D58;
extern s32 data_00709D5C;
extern TimeoutConstants sCollisionMgrTimeouts;
extern TimeoutConstants sDemoMgrTimeouts;
extern TimeoutConstants sPauseMenuMgrTimeouts;
extern TimeoutConstants sMojFanTimeouts;
extern TimeoutConstants sMapMgrTimeouts;
extern TimeoutConstants sMessageMgrTimeouts;
extern TimeoutConstants sTimeouts_0070D800;
extern TimeoutConstants sObjPotTimeouts;
extern TimeoutConstants sTimeouts_00712900;
extern DemoLightParam sDemo0LightParams[3];
extern DemoLightParam sDemo1LightParams[9];
extern DemoLightParam sDemo2LightParams[6];
extern DemoLightParam sDemo3LightParams[12];
extern DemoLightParam sDemo4LightParams[7];
extern DemoLightParam sDemo5LightParams[4];
extern DemoLightParam sDemo6LightParams[11];
extern DemoLightParam sDemo7LightParams[22];
extern DemoLightParam sDemo8LightParams[8];
extern sead::Color4f sDemo0ActorLights[3];
extern sead::Color4f sDemo1ActorLights[2];
extern sead::Color4f sDemo2ActorLights[3];
extern sead::Color4f sDemo3ActorLights[5];
extern sead::Color4f sDemo4ActorLights[3];
extern sead::Color4f sDemo5ActorLights[1];
extern sead::Color4f sDemo6ActorLights[1];
extern sead::Color4f sDemo7ActorLights[1];
extern sead::Color4f sDemo8ActorLights[4];
extern ActionSlotNames sMojFanLActionSlotNames;
extern u8 data_007566C4[];
extern ActorProfile sMojFanLProfile;
extern ActionSlotNames sMojFanSActionSlotNames;
extern u8 data_0075692C[];
extern ActorProfile sMojFanSProfile;
extern ActionSlotNames sMojOutFanLActionSlotNames;
extern u8 data_00756B94[];
extern ActorProfile sMojOutFanLProfile;
extern ActionSlotNames sMojOutFanSActionSlotNames;
extern u8 data_00756DFC[];
extern ActorProfile sMojOutFanSProfile;
extern ActionSlotNames sObjPotLightActionSlotNames;
extern u8 data_0078F220[];
extern ActorProfile sObjPotLightProfile;
extern ActionSlotNames sObjPotSkullActionSlotNames;
extern u8 data_0078F488[];
extern ActorProfile sObjPotSkullProfile;
extern s32 data_0079CD34;
extern s32 data_0079CD38;
extern s32 data_0079CD3C;
extern s32 data_0079CD40;
extern s32 data_0079CD44;
extern s32 data_0079CD48;
extern s32 data_0079CD4C;
extern s32 data_0079CD50;
extern s32 data_0079CD54;
extern s32 data_0079CD58;
extern s32 data_0079CD5C;
extern s32 data_0079CD60;
extern s32 data_0079CD64;
extern s32 data_0079CD68;
extern s32 data_0079CD6C;
extern s32 data_0079CD70;
extern s32 data_0079CD74;
extern s32 data_0079CD78;
extern s32 data_0079CD7C;
extern s32 data_0079CD80;
extern s32 data_0079CD84;
extern s32 data_0079CD88;
extern s32 data_0079CD8C;
extern s32 data_0079CD90;

void initCollisionMgrStatics()
{
    sCollisionMgrTimeouts.mInfiniteLow = -1;
    sCollisionMgrTimeouts.mInfiniteHigh = -1;
    sCollisionMgrTimeouts.mZeroLow = 0;
    sCollisionMgrTimeouts.mZeroHigh = 0;
    data_00709D54 = 0;
    data_00709D58 = 0;
    data_00709D5C = 0;
}

// The compiler makes an initializer for every source file: it sets the file's constants and tables before the game starts. The files stand here by the length of their names and by the alphabet.
void initPauseMenuMgrStatics()
{
    sPauseMenuMgrTimeouts.mInfiniteLow = -1;
    sPauseMenuMgrTimeouts.mInfiniteHigh = -1;
    sPauseMenuMgrTimeouts.mZeroLow = 0;
    sPauseMenuMgrTimeouts.mZeroHigh = 0;
}

void initMapMgrStatics()
{
    sMapMgrTimeouts.mInfiniteLow = -1;
    sMapMgrTimeouts.mInfiniteHigh = -1;
    sMapMgrTimeouts.mZeroLow = 0;
    sMapMgrTimeouts.mZeroHigh = 0;
}

void initMojFanStatics()
{
    sMojFanTimeouts.mInfiniteLow = -1;
    sMojFanTimeouts.mInfiniteHigh = -1;
    sMojFanTimeouts.mZeroLow = 0;
    sMojFanTimeouts.mZeroHigh = 0;
    sMojFanLActionSlotNames.mPtrNumMax = 5;
    sMojFanLActionSlotNames.mPtrs = (void**)data_007566C4;
    sMojFanLActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojFanLProfile) ActorProfile((s32)&createMojFanL, cActorId_MojFanL, "MojFanL", (sead::PtrArrayImpl*)&sMojFanLActionSlotNames, "\220\356\225\227\213\100(\221\345)" /* 扇風機(大) */, NULL);
    sMojFanSActionSlotNames.mPtrNumMax = 5;
    sMojFanSActionSlotNames.mPtrs = (void**)data_0075692C;
    sMojFanSActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojFanSProfile) ActorProfile((s32)&createMojFanS, cActorId_MojFanS, "MojFanS", (sead::PtrArrayImpl*)&sMojFanSActionSlotNames, "\220\356\225\227\213\100(\217\254)" /* 扇風機(小) */, NULL);
    sMojOutFanLActionSlotNames.mPtrNumMax = 5;
    sMojOutFanLActionSlotNames.mPtrs = (void**)data_00756B94;
    sMojOutFanLActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojOutFanLProfile) ActorProfile((s32)&createMojOutFanL, cActorId_MojOutFanL, "MojOutFanL", (sead::PtrArrayImpl*)&sMojOutFanLActionSlotNames, "\212\117\212\317\227\160\220\356\225\227\213\100(\221\345)" /* 外観用扇風機(大) */, NULL);
    sMojOutFanSActionSlotNames.mPtrNumMax = 5;
    sMojOutFanSActionSlotNames.mPtrs = (void**)data_00756DFC;
    sMojOutFanSActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojOutFanSProfile) ActorProfile((s32)&createMojOutFanS, cActorId_MojOutFanS, "MojOutFanS", (sead::PtrArrayImpl*)&sMojOutFanSActionSlotNames, "\212\117\212\317\227\160\220\356\225\227\213\100(\217\254)" /* 外観用扇風機(小) */, NULL);
}

void initMessageMgrStatics()
{
    sMessageMgrTimeouts.mInfiniteLow = -1;
    sMessageMgrTimeouts.mInfiniteHigh = -1;
    sMessageMgrTimeouts.mZeroLow = 0;
    sMessageMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_00593500()
{
    sTimeouts_0070D800.mInfiniteLow = -1;
    sTimeouts_0070D800.mInfiniteHigh = -1;
    sTimeouts_0070D800.mZeroLow = 0;
    sTimeouts_0070D800.mZeroHigh = 0;
}

void initObjPotStatics()
{
    sObjPotTimeouts.mInfiniteLow = -1;
    sObjPotTimeouts.mInfiniteHigh = -1;
    sObjPotTimeouts.mZeroLow = 0;
    sObjPotTimeouts.mZeroHigh = 0;
    sObjPotLightActionSlotNames.mPtrNumMax = 5;
    sObjPotLightActionSlotNames.mPtrs = (void**)data_0078F220;
    sObjPotLightActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPotLightProfile) ActorProfile((s32)&createObjPot, cActorId_ObjPotLight, "ObjPotLight", (sead::PtrArrayImpl*)&sObjPotLightActionSlotNames, "\232\342(\214\365)ObjPot" /* 壺(光)ObjPot */, NULL);
    sObjPotSkullActionSlotNames.mPtrNumMax = 5;
    sObjPotSkullActionSlotNames.mPtrs = (void**)data_0078F488;
    sObjPotSkullActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPotSkullProfile) ActorProfile((s32)&createObjPot, cActorId_ObjPotSkull, "ObjPotSkull", (sead::PtrArrayImpl*)&sObjPotSkullActionSlotNames, "\232\342\201\151\202\307\202\255\202\353\201\152ObjPot" /* 壺（どくろ）ObjPot */, NULL);
}

void initTimeouts_005936A0()
{
    sTimeouts_00712900.mInfiniteLow = -1;
    sTimeouts_00712900.mInfiniteHigh = -1;
    sTimeouts_00712900.mZeroLow = 0;
    sTimeouts_00712900.mZeroHigh = 0;
}

void initFileSystemStatics()
{
    sFsUserSession = (s32)data_006A6D14;
    data_00714990 = 0;
    data_0079CD38 = 0;
    data_0079CD3C = 0;
    data_0079CD40 = 0;
    data_0079CD34 = (s32)data_006EFD90;
    data_0079CD44 = 0;
    data_0079CD4C = 0;
    data_0079CD50 = 0;
    data_0079CD54 = 0;
    data_0079CD48 = (s32)data_006EFD90;
    data_0079CD58 = 0;
    data_0079CD60 = 0;
    data_0079CD64 = 0;
    data_0079CD68 = 0;
    data_0079CD5C = (s32)data_006EFD90;
    data_0079CD6C = 0;
    data_0079CD74 = 0;
    data_0079CD78 = 0;
    data_0079CD7C = 0;
    data_0079CD70 = (s32)data_006EFD90;
    data_0079CD80 = 0;
    data_0079CD88 = 0;
    data_0079CD8C = 0;
    data_0079CD84 = (s32)data_006A6D30;
    data_0079CD90 = 0;
    __aeabi_atexit();
}

// The lights of the cutscenes, by the number of the cutscene: DemoChangeLightParamCommand and DemoChangeGAParamCommand choose among them.
// The colors from the highest byte: red, green, blue, alpha.
static void set(DemoLightParam* param, u32 diffuse, u32 ambient, u32 specular0, u32 specular1, f32 near, f32 far)
{
    (u32&)param->mDiffuse = diffuse;
    (u32&)param->mAmbient = ambient;
    (u32&)param->mSpecular0 = specular0;
    (u32&)param->mSpecular1 = specular1;
    param->mNear = near;
    param->mFar = far;
}

void initDemoMgrStatics()
{
    sDemoMgrTimeouts.mInfiniteLow = -1;
    sDemoMgrTimeouts.mInfiniteHigh = -1;
    sDemoMgrTimeouts.mZeroLow = 0;
    sDemoMgrTimeouts.mZeroHigh = 0;

    new (&sArrowPaneNames50[0]) sead::SafeString("N_ArrowT_00");
    new (&sArrowPaneNames50[1]) sead::SafeString("N_ArrowB_00");
    new (&sArrowPaneNames50[2]) sead::SafeString("N_ArrowL_00");
    new (&sArrowPaneNames50[3]) sead::SafeString("N_ArrowR_00");

    set(&sDemo0LightParams[0], 0xC88E25FF, 0x200E2D00, 0xE76A6AFF, 0x783668FF, 27.0f, 6.0f);
    set(&sDemo0LightParams[1], 0xFF9A9AFF, 0x00000000, 0xFF0606FF, 0xF8392EFF, 70.0f, 40.0f);
    set(&sDemo0LightParams[2], 0xDC735AFF, 0x00000000, 0xFF0000FF, 0xDC9619FF, 27.0f, 6.0f);

    set(&sDemo1LightParams[0], 0x8C8056FF, 0x00000000, 0x926C4CFF, 0xB2804CFF, 40.0f, 10.0f);
    set(&sDemo1LightParams[1], 0x804000FF, 0x00000000, 0xD89E6AFF, 0x026C64FF, 30.0f, 10.0f);
    set(&sDemo1LightParams[2], 0x1F1A4FFF, 0x00000000, 0xEABCE5FF, 0xB2804CFF, 40.0f, 10.0f);
    set(&sDemo1LightParams[3], 0xAC7DA0FF, 0x00000000, 0x7E4378FF, 0xB2804CFF, 40.0f, 10.0f);
    set(&sDemo1LightParams[4], 0x716746FF, 0x00000000, 0x926C4CFF, 0xB2804CFF, 7.0f, 4.5f);
    set(&sDemo1LightParams[5], 0x716746FF, 0x00000000, 0x926C4CFF, 0xB2804CFF, 7.5f, 6.0f);
    set(&sDemo1LightParams[6], 0x804000FF, 0x00000000, 0xD89E6AFF, 0x026C64FF, 10.0f, 8.0f);
    set(&sDemo1LightParams[7], 0xAA9B68FF, 0x00000000, 0xB6855CFF, 0xB2804CFF, 40.0f, 10.0f);
    set(&sDemo1LightParams[8], 0x887639FF, 0x1F141400, 0xEFD2BAFF, 0xFED2A5FF, 40.0f, 10.0f);

    set(&sDemo2LightParams[0], 0x6E6952FF, 0x00000000, 0x887089FF, 0x708CAAFF, 27.0f, 6.0f);
    set(&sDemo2LightParams[1], 0x524A46FF, 0x00000000, 0x548476FF, 0x686A33FF, 7.5f, 6.0f);
    set(&sDemo2LightParams[2], 0xBF4CC2FF, 0x0C0B0D00, 0xDC47E4FF, 0x3A1984FF, 3.0f, 2.0f);
    set(&sDemo2LightParams[3], 0x5B5246FF, 0x09080800, 0xF350E4FF, 0x58336AFF, 4.0f, 2.8f);
    set(&sDemo2LightParams[4], 0x524A46FF, 0x00000000, 0x548476FF, 0x686A33FF, 4.0f, 3.3f);
    set(&sDemo2LightParams[5], 0x6E6952FF, 0x00000000, 0xEB31F3FF, 0xD418E0FF, 27.0f, 6.0f);

    set(&sDemo3LightParams[0], 0xC8BB25FF, 0x0E2D1500, 0x6A77E7FF, 0x643578FF, 27.0f, 6.0f);
    set(&sDemo3LightParams[1], 0x338AA8FF, 0x28080800, 0x06FFF4FF, 0xF82D89FF, 70.0f, 40.0f);
    set(&sDemo3LightParams[2], 0x338AA8FF, 0x28080800, 0x06FFF4FF, 0xF82D89FF, 18.0f, 12.0f);
    set(&sDemo3LightParams[3], 0xA0C7FAFF, 0x3A17A200, 0x00CDFFFF, 0x19DC38FF, 27.0f, 6.0f);
    set(&sDemo3LightParams[4], 0x6E7270FF, 0x00000000, 0x99948EFF, 0x999288FF, 27.0f, 6.0f);
    set(&sDemo3LightParams[5], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 27.0f, 6.0f);
    set(&sDemo3LightParams[6], 0x201327FF, 0x00000000, 0x1A4D33FF, 0x1E4C32FF, 27.0f, 6.0f);
    set(&sDemo3LightParams[7], 0x797F7CFF, 0x0C001600, 0x8380B0FF, 0x4C527BFF, 40.0f, 30.0f);
    set(&sDemo3LightParams[8], 0x8B9293FF, 0x180F1300, 0x99948EFF, 0x999288FF, 40.0f, 34.0f);
    set(&sDemo3LightParams[9], 0x5A4C33FF, 0x39001400, 0x808066FF, 0x664C33FF, 15.0f, 1.0f);
    set(&sDemo3LightParams[10], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 17.0f, 6.0f);
    set(&sDemo3LightParams[11], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 20.0f, 6.0f);

    set(&sDemo4LightParams[0], 0x906230FF, 0x00000000, 0x7C5852FF, 0x666652FF, 0.0f, 0.0f);
    set(&sDemo4LightParams[1], 0x5E2D1CFF, 0x00000000, 0x646A52FF, 0x666A4EFF, 0.0f, 0.0f);
    set(&sDemo4LightParams[2], 0x2C2219FF, 0x00000000, 0x16251FFF, 0x20331FFF, 0.0f, 0.0f);
    set(&sDemo4LightParams[3], 0xD37E33FF, 0x00000000, 0x7C581FFF, 0x66661FFF, 0.0f, 0.0f);
    set(&sDemo4LightParams[4], 0xA48C69FF, 0x00000000, 0x495852FF, 0x536652FF, 0.0f, 0.0f);
    set(&sDemo4LightParams[5], 0x2A2F17FF, 0x00000000, 0x49251FFF, 0x33331FFF, 0.0f, 0.0f);
    set(&sDemo4LightParams[6], 0x26141BFF, 0x1C0E1500, 0x7E6954FF, 0x663352CC, 0.0f, 0.0f);

    set(&sDemo5LightParams[0], 0x6E7270FF, 0x09040400, 0x99948EFF, 0x999288FF, 20.0f, 6.0f);
    set(&sDemo5LightParams[1], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 12.0f, 6.0f);
    set(&sDemo5LightParams[2], 0x6E7270FF, 0x08040400, 0x99948EFF, 0x999288FF, 29.0f, 17.0f);
    set(&sDemo5LightParams[3], 0x352A15FF, 0x00000000, 0x808066FF, 0x664C33FF, 47.0f, 10.0f);

    set(&sDemo6LightParams[0], 0x6E7270FF, 0x00000000, 0x99948EFF, 0x999288FF, 100.0f, 86.0f);
    set(&sDemo6LightParams[1], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 100.0f, 86.0f);
    set(&sDemo6LightParams[2], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 50.0f, 40.0f);
    set(&sDemo6LightParams[3], 0x241D10FF, 0x00000000, 0x808066FF, 0x664C33FF, 60.0f, 50.0f);
    set(&sDemo6LightParams[4], 0x818C87FF, 0x11060600, 0xF9CE9CFF, 0xECC68FFF, 100.0f, 86.0f);
    set(&sDemo6LightParams[5], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 90.0f, 80.0f);
    set(&sDemo6LightParams[6], 0x6E7270FF, 0x120A1000, 0x99948EFF, 0x999288FF, 70.0f, 54.0f);
    set(&sDemo6LightParams[7], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 70.0f, 60.0f);
    set(&sDemo6LightParams[8], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 50.0f, 40.0f);
    set(&sDemo6LightParams[9], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 100.0f, 65.0f);
    set(&sDemo6LightParams[10], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 80.0f, 10.0f);

    set(&sDemo7LightParams[0], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 22.0f, 6.0f);
    set(&sDemo7LightParams[1], 0x697270FF, 0x06000000, 0x99948EFF, 0x999288FF, 10.1f, 7.0f);
    set(&sDemo7LightParams[2], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 25.0f, 6.0f);
    set(&sDemo7LightParams[3], 0x6E7270FF, 0x18101300, 0x99948EFF, 0x999288FF, 27.0f, 4.0f);
    set(&sDemo7LightParams[4], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 27.0f, 6.0f);
    set(&sDemo7LightParams[5], 0x6E7270FF, 0x0A000000, 0x716C66FF, 0x999288FF, 27.0f, 6.0f);
    set(&sDemo7LightParams[6], 0x6E7270FF, 0x00000000, 0x99948EFF, 0x999288FF, 14.3f, 4.9f);
    set(&sDemo7LightParams[7], 0x6E7250FF, 0x150C1500, 0x99948EFF, 0x999288FF, 20.0f, 4.0f);
    set(&sDemo7LightParams[8], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 18.0f, 7.0f);
    set(&sDemo7LightParams[9], 0x6E725AFF, 0x170F1200, 0x99948EFF, 0x999288FF, 20.0f, 1.0f);
    set(&sDemo7LightParams[10], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 16.0f, 10.0f);
    set(&sDemo7LightParams[11], 0x81795EFF, 0x190C1700, 0x99948EFF, 0x999288FF, 20.0f, 5.5f);
    set(&sDemo7LightParams[12], 0x5A4C41FF, 0x00000000, 0x808066FF, 0x664C33FF, 15.0f, 10.0f);
    set(&sDemo7LightParams[13], 0x6E725AFF, 0x1A101000, 0x66594BFF, 0x999288FF, 3.0f, 1.0f);
    set(&sDemo7LightParams[14], 0x6A6E66FF, 0x08000600, 0x99948EFF, 0x999288FF, 8.0f, 7.0f);
    set(&sDemo7LightParams[15], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 17.0f, 6.5f);
    set(&sDemo7LightParams[16], 0x66685BFF, 0x0E0A0D00, 0x66615BFF, 0x999288FF, 30.0f, 9.0f);
    set(&sDemo7LightParams[17], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 14.5f, 11.0f);
    set(&sDemo7LightParams[18], 0x69725BFF, 0x0A090900, 0x665D52FF, 0x695E4FFF, 20.0f, 6.0f);
    set(&sDemo7LightParams[19], 0x697270FF, 0x140A1400, 0x99948EFF, 0x999288FF, 10.1f, 8.0f);
    set(&sDemo7LightParams[20], 0x8A7E6AFF, 0x12080800, 0x99948EFF, 0x999288FF, 20.0f, 0.0f);
    set(&sDemo7LightParams[21], 0x5A4C33FF, 0x00000000, 0x808066FF, 0x664C33FF, 22.0f, 3.0f);

    set(&sDemo8LightParams[0], 0x2A2F17FF, 0x00000000, 0x49251FFF, 0x33331FFF, 0.0f, 0.0f);
    set(&sDemo8LightParams[1], 0x0F130AFF, 0x00000000, 0x33331FFF, 0x33331FFF, 0.0f, 0.0f);
    set(&sDemo8LightParams[2], 0x796752FF, 0x00000000, 0x666652FF, 0x666652FF, 0.0f, 0.0f);
    set(&sDemo8LightParams[3], 0x754E3DFF, 0x00000000, 0x33331FFF, 0x33331FFF, 0.0f, 0.0f);
    set(&sDemo8LightParams[4], 0xA0BEC8FF, 0x00000000, 0x999985FF, 0x666652FF, 0.0f, 0.0f);
    set(&sDemo8LightParams[5], 0x272119FF, 0x00000000, 0x33331FFF, 0x666652FF, 0.0f, 0.0f);
    set(&sDemo8LightParams[6], 0x2A1B0FFF, 0x00000000, 0x33331FFF, 0x33331FFF, 0.0f, 0.0f);
    set(&sDemo8LightParams[7], 0x585443FF, 0x00000000, 0x646A52FF, 0x666A4EFF, 0.0f, 0.0f);

    new (&sDemo0ActorLights[0]) sead::Color4f(0.1176471f, 0.1019608f, 0.09019608f);
    new (&sDemo0ActorLights[1]) sead::Color4f(0.2f, 0.1333333f, 0.2352941f);
    new (&sDemo0ActorLights[2]) sead::Color4f(0.28f, 0.23f, 0.3f);
    new (&sDemo1ActorLights[0]) sead::Color4f(0.0824f, 0.1686f, 0.2078f);
    new (&sDemo1ActorLights[1]) sead::Color4f(0.1254902f, 0.1058824f, 0.03137255f);
    new (&sDemo2ActorLights[0]) sead::Color4f(0.25f, 0.248f, 0.109f);
    new (&sDemo2ActorLights[1]) sead::Color4f(0.2588235f, 0.2509804f, 0.1058824f);
    new (&sDemo2ActorLights[2]) sead::Color4f(0.372549f, 0.3647059f, 0.1568628f);
    new (&sDemo3ActorLights[0]) sead::Color4f(0.1176471f, 0.1019608f, 0.09019608f);
    new (&sDemo3ActorLights[1]) sead::Color4f(0.1019608f, 0.1764706f, 0.1882353f);
    new (&sDemo3ActorLights[2]) sead::Color4f(0.1607843f, 0.1882353f, 0.1019608f);
    new (&sDemo3ActorLights[3]) sead::Color4f(0.04705882f, 0.1529412f, 0.2509804f);
    new (&sDemo3ActorLights[4]) sead::Color4f(0.15f, 0.08f, 0.175f);
    new (&sDemo4ActorLights[0]) sead::Color4f(0.368f, 0.3098f, 0.263f);
    new (&sDemo4ActorLights[1]) sead::Color4f(0.218f, 0.171f, 0.208f);
    new (&sDemo4ActorLights[2]) sead::Color4f(0.114f, 0.049f, 0.075f);
    new (&sDemo5ActorLights[0]) sead::Color4f(0.15f, 0.08f, 0.175f);
    new (&sDemo6ActorLights[0]) sead::Color4f(0.15f, 0.08f, 0.175f);
    new (&sDemo7ActorLights[0]) sead::Color4f(0.15f, 0.08f, 0.175f);
    new (&sDemo8ActorLights[0]) sead::Color4f(0.329f, 0.334f, 0.334f);
    new (&sDemo8ActorLights[1]) sead::Color4f(0.171f, 0.11f, 0.143f);
    new (&sDemo8ActorLights[2]) sead::Color4f(0.114f, 0.049f, 0.075f);
    new (&sDemo8ActorLights[3]) sead::Color4f(0.223f, 0.171f, 0.18f);
}
