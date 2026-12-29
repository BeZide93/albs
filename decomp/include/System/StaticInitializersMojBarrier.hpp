#pragma once

#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace nn { namespace os { class AutoStackManager; } }
namespace nn { namespace srv { class NotificationHandler; } }
namespace sead { class Matrix33f; }
namespace sead { class Matrix44f; }

void initMojBarrierStatics(); // 005A5E68
void initMojCurtainStatics(); // 005A5FF8
void initMojDoorKeyStatics(); // 005A6160
void initMojIceCubeStatics(); // 005A6260
void initMojLiftIceStatics(); // 005A6338
void initMojMokuzouStatics(); // 005A6408
void initFontMgrStatics(); // 005A64D4
void initNpcClimberStatics(); // 005A6500
void initNpcSoldierStatics(); // 005A686C
void initObjCrystalStatics(); // 005A6B28
void initObjEyeBallStatics(); // 005A6BF8
void initObjGoroIwaStatics(); // 005A6CC4
void initObjJavelinStatics(); // 005A6EFC
void initObjPendantStatics(); // 005A7010
void initObjPictureStatics(); // 005A71C8
void initObjSandRodStatics(); // 005A77E4
void initObjTornadeStatics(); // 005A7BC4
void initTimeouts_005A7C94(); // 005A7C94
void initGameAudio3DMgrStatics(); // 005A7CC0
void initFaderMgrStatics(); // 005A7CEC
void initTimeouts_005A7E14(); // 005A7E14
void initTimeouts_005A7E40(); // 005A7E40
void initTimeouts_005A7E6C(); // 005A7E6C
void initTimeouts_005A7E98(); // 005A7E98
void initTaskRenderStatics(); // 005A7EC4
void initTimeouts_005A7EF0(); // 005A7EF0
void initTimeouts_005A7F1C(); // 005A7F1C
void initTimeouts_005A7F48(); // 005A7F48
void initTimeouts_005A7F74(); // 005A7F74
void initTimeouts_005A7FA0(); // 005A7FA0
void initTimeouts_005A7FCC(); // 005A7FCC
void initArrowPaneNames27(); // 005A7FF8
void initAppletStatics(); // 005A80A8
void initTimeouts_005A811C(); // 005A811C
void initAppletSessionStatics(); // 005A8148
void initCecSystemSession(); // 005A8174
void initCfgSystemSession(); // 005A8188
void initEffectRandom(); // 005A819C
void initTimeouts_005A81C8(); // 005A81C8
void initTimeouts_005A81F4(); // 005A81F4
void initTimeouts_005A8220(); // 005A8220
void initStereoCameraStatics(); // 005A824C
void initTimeouts_005A8278(); // 005A8278
s32 func_005A82A4(); // 005A82A4
void initLayoutTypeInfo(); // 005A8508
void initWindowTypeInfo(); // 005A851C
void initDefaultAutoStackManager(); // 005A8534
void initPtmSession(); // 005A8568
void initTimeouts_005A857C(); // 005A857C
void initTimeouts_005A85A8(); // 005A85A8
void initHostEndian(); // 005A85D4
void initMatrixConstants(); // 005A8630
void initTimeouts_005A89BC(); // 005A89BC
void initTimeouts_005A89E8(); // 005A89E8
void func_005A8A14(); // 005A8A14
void initTimeouts_005A8A74(); // 005A8A74
void initTimeouts_005A8AA0(); // 005A8AA0
void initVectorConstants(); // 005A8AD0
void initTimeouts_005A9070(); // 005A9070

extern u8 data_006B4948[];
extern s32 sLayoutTypeInfo;
extern s32 sWindowTypeInfo;
extern f32 data_00725984;
extern sead::SafeString sArrowPaneNames27[4];
extern nn::srv::NotificationHandler sAppletNotificationHandler;
extern nn::os::AutoStackManager sDefaultAutoStackManager;
extern sead::Random sEffectRandom;
extern sead::Matrix33f sIdentityMatrix33;
extern sead::Matrix44f sIdentityMatrix44;
