#include "Event/MessageFlowPlayer.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorShapeTableGet.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Object/MojSignboard.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Event/BellEventStates.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/LMS_FlowNode.hpp"
#include "Event/TalkFlowPlayerParts.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/FlowMessageFile.hpp"
#include "Message/SpeakerKind.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/BgmTracks.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void BgmMgr::resetVolumeInTalk()
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 bgm = (s32)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
        while (bgm != end) {
            if ((field<s32>(bgm, 0x38) & 0x200) != 0) field<u8>(bgm, 0x6C) = 0;
            bgm = field<s32>(bgm, offset + 0x4) - offset;
        }
    }
}

void MessageFlowPlayer::closeMessage()
{
    if (!isTelepathySpeaker(mSpeakerKind)) mSpeakerKind = (SpeakerKind)255;
    FlowPlayer::closeMessage();
}

void MessageFlowPlayer::start(const sead::SafeString& label)
{
    mSpeakerKind = (SpeakerKind)255;
    FlowPlayer::start(label);
}

bool MessageFlowPlayer::showSingleMessage(const sead::SafeString& fileName, const sead::SafeString& label)
{
    updateSpeakerKind();
    MenuMgr* sMenuMgr2 = sMenuMgr;
    if (sMenuMgr2) sMenuMgr2->setSpeakerKind(mSpeakerKind);
    return FlowPlayer::showSingleMessage(fileName, label);
}

s32 MessageFlowPlayer::executeEvent()
{
    LMS_FlowNode* node = mNode;
    u16 kind = node->mKind;
    MenuMgr* menuMgr = sMenuMgr;
    if (kind == 0x28) {
        s32 newKind = (s8)node->mParam;
        if (menuMgr && !menuMgr->isMessageClosed()) {
            closeMessage();
            return 2;
        }
        mSpeakerKind = (SpeakerKind)newKind;
        SpeakerKind speakerKind = mSpeakerKind;
        if (speakerKind == cSpeakerKind_HildaTelepathy) {
            sSoundMgr->playSystemSound("SE_EVENT_Hilda_CALLING", NULL);
        } else if (speakerKind == cSpeakerKind_SahasrahlaTelepathy) {
            sSoundMgr->playSystemSound("SE_EVENT_Sahasrahla_CALLING", NULL);
        }
    } else if (kind == 0x29) {
        if (menuMgr && !menuMgr->isMessageClosed()) {
            closeMessage();
        } else {
            mSpeakerKind = cSpeakerKind_Telepathy;
        }
    }
    return FlowPlayer::executeEvent();
}

void MessageFlowPlayer::updateSpeakerKind()
{
    s32 newKind;
    if (mSpeakerKind == cSpeakerKind_None) {
        Talker* speaker = mSpeaker;
        if (!speaker || !speaker->getActor()) {
            MenuMgr* sMenuMgr2 = sMenuMgr;
            newKind = 0;
            if (!sMenuMgr2 || sMenuMgr2->isMessageClosed()) goto L116;
        } else {
            s32 actorId = mSpeaker->getActor()->getActorId();
            if (actorId != cActorId_NpcZelda) {
                if (actorId != cActorId_NpcHilda) {
                    if (actorId != cActorId_NpcMedium) {
                        if (actorId != cActorId_NpcInpa) {
                            if (actorId != cActorId_NpcMaple) {
                                if (actorId != cActorId_NpcPriestGirl) {
                                    if (actorId != cActorId_NpcWoodGirl) {
                                        if (actorId != cActorId_NpcSahasGirl) {
                                            if (actorId != cActorId_NpcZoraQueenBig && actorId != cActorId_NpcZoraQueenSmall) {
                                                if (actorId != cActorId_NpcMountaineer) {
                                                    if (actorId != cActorId_NpcShopManRental) {
                                                        if (actorId != cActorId_NpcShadowLink) {
                                                            if (actorId != cActorId_NpcSahasrahla) {
                                                                if (actorId != cActorId_MojSignboard) {
                                                                    if (actorId != cActorId_MojSignboardStone) {
                                                                        if (actorId != cActorId_MojSignboardRental) {
                                                                            if (actorId != cActorId_MojTelephone) {
                                                                                if (actorId != cActorId_NpcHintGhost) {
                                                                                    if (actorId != cActorId_NpcFairyBig && actorId != cActorId_NpcFairyBigRupee) {
                                                                                        MenuMgr* sMenuMgr3 = sMenuMgr;
                                                                                        newKind = 0;
                                                                                        if (!sMenuMgr3 || sMenuMgr3->isMessageClosed()) goto L116;
                                                                                    } else {
                                                                                        MenuMgr* sMenuMgr4 = sMenuMgr;
                                                                                        newKind = 0xB;
                                                                                        if (!sMenuMgr4 || sMenuMgr4->isMessageClosed()) goto L116;
                                                                                    }
                                                                                } else {
                                                                                    MenuMgr* sMenuMgr5 = sMenuMgr;
                                                                                    newKind = 0xA;
                                                                                    if (!sMenuMgr5 || sMenuMgr5->isMessageClosed()) goto L116;
                                                                                }
                                                                            } else {
                                                                                MenuMgr* sMenuMgr6 = sMenuMgr;
                                                                                newKind = 6;
                                                                                if (!sMenuMgr6 || sMenuMgr6->isMessageClosed()) goto L116;
                                                                            }
                                                                        } else {
                                                                            MenuMgr* sMenuMgr7 = sMenuMgr;
                                                                            newKind = 0x16;
                                                                            if (!sMenuMgr7 || sMenuMgr7->isMessageClosed()) goto L116;
                                                                        }
                                                                    } else {
                                                                        MenuMgr* sMenuMgr8 = sMenuMgr;
                                                                        newKind = 8;
                                                                        if (!sMenuMgr8 || sMenuMgr8->isMessageClosed()) goto L116;
                                                                    }
                                                                } else {
                                                                    MenuMgr* sMenuMgr9 = sMenuMgr;
                                                                    newKind = 7;
                                                                    if (!sMenuMgr9 || sMenuMgr9->isMessageClosed()) goto L116;
                                                                }
                                                            } else {
                                                                MenuMgr* sMenuMgr10 = sMenuMgr;
                                                                newKind = 0x13;
                                                                if (!sMenuMgr10 || sMenuMgr10->isMessageClosed()) goto L116;
                                                            }
                                                        } else {
                                                            MenuMgr* sMenuMgr11 = sMenuMgr;
                                                            newKind = 5;
                                                            if (!sMenuMgr11 || sMenuMgr11->isMessageClosed()) goto L116;
                                                        }
                                                    } else {
                                                        MenuMgr* sMenuMgr12 = sMenuMgr;
                                                        newKind = 4;
                                                        if (!sMenuMgr12 || sMenuMgr12->isMessageClosed()) goto L116;
                                                    }
                                                } else {
                                                    MenuMgr* sMenuMgr13 = sMenuMgr;
                                                    newKind = 0x12;
                                                    if (!sMenuMgr13 || sMenuMgr13->isMessageClosed()) goto L116;
                                                }
                                            } else {
                                                MenuMgr* sMenuMgr14 = sMenuMgr;
                                                newKind = 0x11;
                                                if (!sMenuMgr14 || sMenuMgr14->isMessageClosed()) goto L116;
                                            }
                                        } else {
                                            MenuMgr* sMenuMgr15 = sMenuMgr;
                                            newKind = 16;
                                            if (!sMenuMgr15 || sMenuMgr15->isMessageClosed()) goto L116;
                                        }
                                    } else {
                                        MenuMgr* sMenuMgr16 = sMenuMgr;
                                        newKind = 0xF;
                                        if (!sMenuMgr16 || sMenuMgr16->isMessageClosed()) goto L116;
                                    }
                                } else {
                                    MenuMgr* sMenuMgr17 = sMenuMgr;
                                    newKind = 0xE;
                                    if (!sMenuMgr17 || sMenuMgr17->isMessageClosed()) goto L116;
                                }
                            } else {
                                MenuMgr* sMenuMgr18 = sMenuMgr;
                                newKind = 0xD;
                                if (!sMenuMgr18 || sMenuMgr18->isMessageClosed()) goto L116;
                            }
                        } else {
                            MenuMgr* sMenuMgr19 = sMenuMgr;
                            newKind = 9;
                            if (!sMenuMgr19 || sMenuMgr19->isMessageClosed()) goto L116;
                        }
                    } else {
                        MenuMgr* sMenuMgr20 = sMenuMgr;
                        newKind = 3;
                        if (!sMenuMgr20 || sMenuMgr20->isMessageClosed()) goto L116;
                    }
                } else {
                    MenuMgr* sMenuMgr21 = sMenuMgr;
                    newKind = 2;
                    if (!sMenuMgr21 || sMenuMgr21->isMessageClosed()) goto L116;
                }
            } else {
                MenuMgr* sMenuMgr22 = sMenuMgr;
                newKind = 1;
                if (!sMenuMgr22 || sMenuMgr22->isMessageClosed()) goto L116;
            }
        }
        closeMessage();
        return;
    L116:;
        mSpeakerKind = (SpeakerKind)newKind;
    }
}

void MessageFlowPlayer::finish()
{
    sSoundMgr->stopSound(sead::SafeString("SE_S_TELEPATHY"), 0);
    sSoundMgr->endTalk();
    FlowPlayer::finish();
}

void MessageFlowPlayer::setMessageNumbers()
{

}

bool MessageFlowPlayer::isMessageDone()
{
    s32 isDone;
    MenuMgr* menuMgr = sMenuMgr;
    if (menuMgr) {
        if (menuMgr->isMessageDone()) {
            isDone = 1;
            return isDone;
        }
        MenuMgr* closedMenuMgr = sMenuMgr;
        if (closedMenuMgr && closedMenuMgr->isMessageClosed()) showMessage();
    }
    isDone = 0;
    return isDone;
}

// False when a message is still open: it is closed first.
bool MessageFlowPlayer::setSpeakerKind(SpeakerKind kind)
{
    MenuMgr* sMenuMgr2 = sMenuMgr;
    if (sMenuMgr2 && !sMenuMgr2->isMessageClosed()) {
        closeMessage();
        return false;
    }
    mSpeakerKind = kind;
    return true;
}

bool MessageFlowPlayer::showMessage()
{
    MessageInfo name;
    MessageInfo info;
    if (sMenuMgr) {
        updateSpeakerKind();
        FlowPlayer::showMessage();
        info.mText = NULL;
        info.mFile = NULL;
        info.mSize = 0;
        info.mIndex = -1;
        getMessage(&info);
        sMenuMgr->setSpeakerKind(mSpeakerKind);
        if (mShowsNumbers) setMessageNumbers();
        sMenuMgr->showMessage(&info);
        sMenuMgr->setMessagePosition(mMessagePosition);
        Talker* speaker = mSpeaker;
        if (speaker && speaker->getActor()) {
            name.mText = NULL;
            name.mFile = NULL;
            name.mSize = 0;
            name.mIndex = -1;
            if (!mSpeaker->getActor()->mProfile->mShapeTable.getExtraName(&name)) {
                Actor* speakerActor = mSpeaker->getActor();
                u8 linkCount = speakerActor->mLinkCount;
                for (s32 i = 0; i < linkCount; i++) {
                    Actor* linkedActor = mSpeaker->getActor();
                    s16 placementId = linkedActor->mLinks[i * 3];
                    if (placementId > 0) {
                        ActorBase* namedActor = sActorMgr->mTable.findByPlacementId(placementId, 0);
                        if (namedActor && namedActor->mProfile->mShapeTable.getExtraName(&name)) sMenuMgr->setSpeakerName(&name);
                    }
                }
            } else {
                sMenuMgr->setSpeakerName(&name);
            }
        }
    }
    return true;
}

MessageFlowPlayer::MessageFlowPlayer()
{
    mSpeakerKind = (SpeakerKind)255;
    mShowsNumbers = true;
}

void SoundMgr::endTalk()
{
    mBgmMgr->resetVolumeInTalk();
    mPlaysSwordPutInSound = false;
}

bool isTelepathySpeaker(SpeakerKind kind)
{
    return kind != cSpeakerKind_ZeldaTelepathy && kind != cSpeakerKind_HildaTelepathy && kind != cSpeakerKind_MapleTelepathy && kind != cSpeakerKind_SahasrahlaTelepathy && kind != cSpeakerKind_Telepathy ? 0 : 1;
}

void MessageFlowPlayer::getMessage(MessageInfo* out)
{
    s32 text[2];
    out->mSize = sMessageMgr->mFlowMessageFile->mFile->getTextSize(mNode->mBranchNum);
    out->mIndex = mNode->mBranchNum;
    MessageMgr* messageMgr = sMessageMgr;
    out->mFile = messageMgr->mFlowMessageFile->mFile;
    ((sead::SafeString*)text)->mStringTop = messageMgr->mFlowMessageFile->mFile->getText(mNode->mBranchNum);
    field<s32>(((sead::SafeString*)text), 0x0) = (s32)data_006F599C;
    out->mText = (const char16*)((sead::SafeString*)text)->cstr();
}

bool ActorShapeTable::getExtraName(MessageInfo* out)
{
    s32 label[2];
    if (out) {
        s32 extraName = mExtraName;
        if (extraName >= 0) {
            getActorExtraName(((sead::SafeString*)label), extraName);
            bool isFound = sMessageMgr->getMessage(out, "ExtraName", (*(sead::SafeString*)label));
            if (isFound) isFound = true;
            return isFound;
        }
    }
    return false;
}

