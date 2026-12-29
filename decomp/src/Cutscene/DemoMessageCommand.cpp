#include "Cutscene/DemoMessageCommand.hpp"

#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMessagePosition.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapMgrFlags.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/CompareText.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Message/SpeakerKind.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void DemoMgr::showMessage(const sead::SafeString& file, const sead::SafeString& label, s32 speaker, DemoMessagePosition position, s32 frameNum, bool isPausing)
{
    MessageInfo speakerName;
    MessageInfo message;
    message.mText = NULL;
    message.mFile = NULL;
    message.mSize = 0;
    message.mIndex = -1;
    if (sMessageMgr->getMessage(&message, file, label)) {
        sMenuMgr->setSpeakerKind((SpeakerKind)(s8)speaker);
        sMenuMgr->showMessage(&message);
        if (speaker == 0) {
            speakerName.mText = NULL;
            speakerName.mFile = NULL;
            speakerName.mSize = 0;
            speakerName.mIndex = -1;
            if (sMessageMgr->getMessage(&speakerName, "ExtraName", "Priest")) sMenuMgr->setSpeakerName(&speakerName);
        }
        if (position == cDemoMessagePosition_Upper) {
            sMenuMgr->setMessagePosition(2);
        } else if (position == cDemoMessagePosition_Middle) {
            sMenuMgr->setMessagePosition(1);
        } else {
            sMenuMgr->setMessagePosition(0);
        }
        StageMgr* sStageMgr2 = sStageMgr;
        if (!isEqual(sMapMgr->getStageInfo(sStageMgr2->mLocation.mCourse, sStageMgr2->mLocation.mStage)->mName, "Demo10")) {
            mMessageState = 0;
            field<u8>(this, (0x2400 | 0x2400 >> 0xD)) = isPausing;
            mMessageFrame = frameNum;
        }
    }
}

void DemoMessageCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->showMessage(mFile, mLabel, mSpeaker, mPosition, mFrameNum, mIsPausing);
}
