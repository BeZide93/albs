#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Field/Course.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/SharedMessageSlot.hpp"
#include "Layout/SharedWindowSlot.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/KenjaKind.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/SpeakerKind.hpp"
#include "Minigame/Stadium.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void MenuMgr::openKinStaWindow()
{
    Course course = sStageMgr->mLocation.mCourse;
    LayoutWindow* window = mBottomSlot.mWindow;
    if (course != cCourse_DungeonWind) {
        if (course >= cCourse_DungeonWind) {
            if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L2A;
        } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
            goto L2A;
        }
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
            window->requestClose();
            mBottomSlot.mWindow->skipOut();
        }
        if ((u16)mBottomSlot.mIndex == 5) goto L3B;
        mBottomSlot.SharedWindowSlot::create(5);
        goto L3B;
    }
L2A:;
    if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
        window->requestClose();
        mBottomSlot.mWindow->skipOut();
    }
    if ((u16)mBottomSlot.mIndex != 4) mBottomSlot.SharedWindowSlot::create(4);
L3B:;
    mBottomSlot.mWindow->mNextState = 1;
}

void MenuMgr::showMessage(MessageInfo* message)
{
    s32 label[3];
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        MessageWindow* window = mMessageSlot.mWindow;
        if (window) {
            s8 state = window->mState;
            if (state != 0 || (u8)window->mNextState != 0) {
                if (state != 3 || (u8)window->mNextState != 3) return;
                window->setNextMessage(message);
                return;
            }
        }
        if (isDemo10Stage()) {
            mSpeakerKind = cSpeakerKind_Demo10;
        } else if (mSpeakerKind == cSpeakerKind_None) {
            mSpeakerKind = cSpeakerKind_Default;
        }
        MessageWindow* messageWindow = NULL;
        switch (mSpeakerKind) {
        case cSpeakerKind_Default: case cSpeakerKind_Sahasrahla:
            messageWindow = mMessageSlot.SharedMessageSlot::create(0);
            break;
        case cSpeakerKind_Zelda:
            messageWindow = mMessageSlot.SharedMessageSlot::create(1);
            break;
        case cSpeakerKind_Hilda:
            messageWindow = mMessageSlot.SharedMessageSlot::create(2);
            break;
        case cSpeakerKind_Medium:
            messageWindow = mMessageSlot.SharedMessageSlot::create(3);
            break;
        case cSpeakerKind_ShopManRental: case cSpeakerKind_Inpa: case cSpeakerKind_Maple: case cSpeakerKind_PriestGirl: case cSpeakerKind_WoodGirl: case cSpeakerKind_SahasGirl: case cSpeakerKind_ZoraQueen: case cSpeakerKind_Mountaineer:
            messageWindow = mMessageSlot.SharedMessageSlot::create(4);
            break;
        case cSpeakerKind_ShadowLink:
            messageWindow = mMessageSlot.SharedMessageSlot::create(5);
            break;
        case cSpeakerKind_Telephone:
            messageWindow = mMessageSlot.SharedMessageSlot::create(9);
            break;
        case cSpeakerKind_Signboard:
            messageWindow = mMessageSlot.SharedMessageSlot::create(0xA);
            break;
        case cSpeakerKind_SignboardStone:
            messageWindow = mMessageSlot.SharedMessageSlot::create(0xB);
            break;
        case cSpeakerKind_HintGhost:
            messageWindow = mMessageSlot.SharedMessageSlot::create(6);
            break;
        case cSpeakerKind_FairyBig:
            messageWindow = mMessageSlot.SharedMessageSlot::create(7);
            break;
        case cSpeakerKind_HildaTelepathy: case cSpeakerKind_MapleTelepathy: case cSpeakerKind_SahasrahlaTelepathy: case cSpeakerKind_ZeldaTelepathy: case cSpeakerKind_Telepathy:
            messageWindow = mMessageSlot.SharedMessageSlot::create(8);
            break;
        case cSpeakerKind_SignboardRental:
            messageWindow = mMessageSlot.SharedMessageSlot::create(0xC);
            break;
        case cSpeakerKind_Demo10:
            messageWindow = mMessageSlot.SharedMessageSlot::create(16);
            break;
        default:
            break;
        }
        if (messageWindow) {
            messageWindow->setMessage(message);
            messageWindow->requestIn();
            switch (mSpeakerKind - 4) {
            case 0:
                messageWindow->setKenja(cKenjaKind_ShopManRental);
                return;
            case 5:
                messageWindow->setKenja(cKenjaKind_Inpa);
                return;
            case 8:
                new (((sead::SafeString*)label)) sead::SafeString("npc_name_darkzelda");
                messageWindow->setNameByLabel((*(sead::SafeString*)label));
                return;
            case 9:
                messageWindow->setKenja(cKenjaKind_Maple);
                return;
            case 10:
                messageWindow->setKenja(cKenjaKind_PriestGirl);
                return;
            case 11:
                messageWindow->setKenja(cKenjaKind_WoodGirl);
                return;
            case 12:
                messageWindow->setKenja(cKenjaKind_SahasGirl);
                return;
            case 13:
                messageWindow->setKenja(cKenjaKind_ZoraQueen);
                return;
            case 14:
                messageWindow->setKenja(cKenjaKind_Mountaineer);
                return;
            case 15: case 17:
                new (((sead::SafeString*)label)) sead::SafeString("npc_name_sahas");
                messageWindow->setNameByLabel((*(sead::SafeString*)label));
                return;
            case 16:
                new (((sead::SafeString*)label)) sead::SafeString("npc_name_maple");
                messageWindow->setNameByLabel((*(sead::SafeString*)label));
                return;
            case 19:
                new (((sead::SafeString*)label)) sead::SafeString("npc_name_zelda");
                messageWindow->setNameByLabel((*(sead::SafeString*)label));
                break;
            case 1: case 2: case 3: case 4: case 6: case 7: case 18: default:
                break;
            }
        }
    }
}

void MenuMgr::openStadium()
{
    Stadium* stadium = mStadium;
    if (stadium && (u8)stadium->mState == 0 && (u8)stadium->mNextState == 0) stadium->mNextState = 1;
}
