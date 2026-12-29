#include "Layout/SRCRecordCompleteWindow.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/ArrowIcon.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/MessageTag.hpp"
#include "Message/MessageText.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/MessageWriter.hpp"
#include "Message/MessageWriterPage.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "Types.hpp"

extern u8 data_006A6A34[];

// Reads the next piece of the message behind the kept text, as far as the end of a line.
void MessageWriter::readNext(s32 keptSize)
{
    if (mReadSize >= mMessageSize) {
        if (mTextSize == 0) mIsDone = true;
        return;
    }
    const char* out = (const char*)((u8*)mText + keptSize);
    __aeabi_memclr((void*)out, mBufferSize - keptSize);
    s32 messageSize = mMessageSize;
    u16 readSize = mReadSize;
    if (messageSize - readSize < 0x200 || mIsChoice == 1) {
        const char16* message = mMessage;
        mReadSize = messageSize;
        mTextSize = messageSize - readSize + keptSize;
        memcpy((void*)out, (u8*)message + readSize, messageSize - readSize);
    } else {
        u16 bufferSize = mBufferSize;
        s32 size = bufferSize > (u32)(keptSize + 0x200) ? 0x200 : (bufferSize > (u32)(keptSize + 0x100) ? 0x100 : 128);
        s32 readEnd = readSize + size;
        if (readSize <= (u32)readEnd) {
            const char16* message2 = mMessage;
            while (message2[((u32)readEnd >> 1)] != 0xA) {
                readEnd -= 2;
                if (readSize > (u32)readEnd) goto L2F;
            }
            size = readEnd - readSize + 2;
        }
    L2F:;
        void* p2 = (u8*)mMessage + readSize;
        mReadSize = readSize + size;
        mTextSize = size + keptSize;
        memcpy((void*)out, p2, size);
    }
    mLetterNum = 0;
    mPauseNum = 0;
    expandCommands();
}

bool MessageWriter::start(MessageInfo* message)
{
    f32 file = flt((s32)message->mFile);
    f32 size = flt(message->mSize);
    f32 index = flt(message->mIndex);
    (f32&)mMessage = flt((s32)message->mText);
    (f32&)mMessageFile = file;
    (f32&)mMessageSize = size;
    (f32&)mMessageIndex = index;
    return start();
}

bool MessageWriter::start()
{
    const char16* p7;
    const char16* p3;
    char16 p4;
    const char16* buffer = mBuffer;
    u8 isChoice = mIsChoice;
    mLetterInterval = 4;
    mLetterTimer = 0;
    mIsDone = false;
    mIsLastPageShown = false;
    mChoiceNum = 0;
    mReadSize = 0;
    unk2C = 0;
    mAutoPageFrames = 0;
    mDrawnLineNum = 0;
    mShakesWindow = false;
    mShowsAtOnce = 0;
    unk40 = 0;
    mIsPageDone = false;
    mHasVisibleLetter = false;
    mText = buffer;
    if (isChoice == 1) {
        memcpy((void*)buffer, (void*)mMessage, mMessageSize);
        s32 messageSize = mMessageSize;
        mTextSize = messageSize;
        mReadSize = messageSize;
    }
    readCommands();
    s32 messageSize2 = mMessageSize;
    mAutoPageTimer = mAutoPageFrames;
    if (messageSize2 <= 0) {
        mIsDone = true;
        return false;
    }
    if (mIsChoice != 1) readNext(0);
    mIsStarted = true;
    u16 lineNum = mLineNum;
    const char16* text = mText;
    s32 v7 = 1;
    s32 v8 = lineNum;
    const char16* p = text;
    do {
        char16 p2 = *p;
        if (p2 == 0) break;
        if (p2 == 0xE) {
            p3 = p;
            p = (const char16*)((u8*)p + p[3] + 0x8);
        } else {
            if (p2 != 0xF) goto L44;
            p3 = p;
            p = &p[3];
        }
        if (p3) goto L49;
    L44:;
        p4 = *p;
        p = &p[1];
        if (p4 == 0xA) v8 = (u16)(v8 - 1);
    L49:;
    } while (v8 != 0);
    s32 v9 = 0;
    s32 v10 = (u16)(s32)((u8*)p + -(s32)text);
    const char16* p5 = text;
    const char16* p6 = p5;
    mPageSize = v10;
    for (;;) {
        char16 p52 = *p5;
        if (p52 != 0) {
            if (p52 == 0xA) {
                v9 = (u16)(v9 + 1);
                if ((u32)v9 >= lineNum) goto L76;
            }
            s32 v11 = -((p5 >= p6) ^ 1);
            if (-v11 - (((u32)v10 >= (u32)(s32)((u8*)p5 + -(s32)p6)) ^ 1) >= 0) {
                if (p52 == 0xE) {
                    p7 = p5;
                    p5 = (const char16*)((u8*)p5 + p5[3] + 0x8);
                } else {
                    if (p52 != 0xF) goto L74;
                    p7 = p5;
                    p5 = &p5[3];
                }
                if (p7) {
                    if (p7[1] != 1 || p7[2] != 0xE) continue;
                    break;
                }
            L74:;
                p5 = &p5[1];
                continue;
            }
        }
    L76:;
        v7 = 0;
        break;
    }
    mShowsAtOnce = v7;
    if (v7 != 0) mLetterNum = (u32)v10 >> 1;
    return hasBigText(text, v10, lineNum);
}

// Puts text in between and gives back the place behind it; the size is in bytes.
const char16* MessageWriter::insertText(const char16* at, const char16* text, s32 size)
{
    if (size == 0) return at;
    s32 v = (s32)(mTextSize - (s32)((u8*)at + -(s32)mText));
    if (v > 0) memmove((u8*)at + size, (void*)at, v);
    memcpy((void*)at, (void*)text, size);
    mTextSize += size;
    return (const char16*)((u8*)at + size);
}

void MessageText::finishPage()
{
    mWriter->finishPage();
}

// Reads the commands that concern the whole message: choices, pages that turn by themselves, shaking.
void MessageWriter::readCommands()
{
    MessageInfo choice;
    const char16* command;
    const char16* text_ = mIsChoice == 1 ? mText : mMessage;
    for (;;) {
        char16 letter = *text_;
        if (letter == 0) break;
        s32 isChoice = (s8)mIsChoice;
        if (isChoice == 1) {
            const char16* buffer = mBuffer;
            s32 v = -((text_ >= buffer) ^ 1);
            u16 v2 = mTextSize;
            if (v - (((u32)(s32)((u8*)text_ + -(s32)buffer) >= v2) ^ 1) >= 0) break;
        }
        const char16* begin = text_;
        if (letter == 0xE) {
            command = begin;
            text_ = (const char16*)((u8*)begin + begin[3] + 0x8);
        } else {
            if (letter != 0xF) goto L6D;
            command = text_;
            text_ = &text_[3];
        }
        if (command) {
            char16 group = command[1];
            if (group != 1) {
                if (group != 2 || isChoice != 1) continue;
                text_ = insertName(begin, text_, (MessageTag*)command);
                continue;
            }
            char16 kind = command[2];
            if (kind != 6) {
                if (kind == 7) {
                    mAutoPageFrames = field<u8>(command, 0x8) + (field<u8>(command, 0x9) << 8);
                    continue;
                }
                if (kind == 0xF) {
                    mShakesWindow = true;
                    continue;
                }
                if (kind != 16) continue;
                unk40 = 1;
                continue;
            }
            u8 choiceNum = field<u8>(command, 0x8);
            MessageFile* messageFile = mMessageFile;
            for (s32 i = 0; i < choiceNum; i++) {
                s32 index = mMessageIndex + i + 1;
                s32 size = messageFile->getTextSize(index);
                const char* choiceText = messageFile->getText(index);
                choice.mIndex = index;
                choice.mText = (const char16*)choiceText;
                choice.mFile = messageFile;
                choice.mSize = size;
                ((u32)mChoices.mPtrNum > (u32)i ? (MessageWriter*)mChoices.mPtrs[i] : NULL)->start(&choice);
                if (i < choiceNum - 1) field<u8>((u32)mChoices.mPtrNum > (u32)i ? mChoices.mPtrs[i] : NULL, 0x40) = 1;
            }
            mChoiceNum = choiceNum;
            continue;
        }
    L6D:;
        text_ = &text_[1];
    }
}

void MessageText::setTextBox(GameTextBox* textBox)
{
    mPane = textBox;
    mLineSpace = textBox->mLineSpace;
    unkC = textBox->unk108;
    textBox->mGameTagProcessor.mWriter = mWriter;
    MessageWriter* writer = mWriter;
    writer->mTagProcessor = &textBox->mGameTagProcessor;
    textBox->mGameTagProcessor.mWriter = writer;
}

void MessageText::update()
{
    nw::lyt::Pane* pane = mPane;
    if (!pane) return;
    s32 v = mWriter->getShownLetterNum();
    MessageWriter* writer = mWriter;
    writer->mDrawnLineNum = 0;
    writer->mDrawnPauseNum = 0;
    vcall<void>(pane, 0x60, (s32)mWriter->mText, 0, v);
    mWriter->update();
}

void MessageWindow::setMessage(const sead::SafeString& label)
{
    mText.setMessage(mLayoutName, label);
}

void MessageText::setMessage(const sead::SafeString& file, const sead::SafeString& label)
{
    s32 string[2];
    MessageInfo messageInfo;
    messageInfo.mIndex = -1;
    messageInfo.mText = NULL;
    messageInfo.mFile = NULL;
    messageInfo.mSize = 0;
    if (!sMessageMgr->getMessage(&messageInfo, file, label)) {
        ((sead::SafeString*)string)->mStringTop = (const char*)data_006A6A34;
        field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_006F599C;
        messageInfo.mText = (const char16*)((sead::SafeString*)string)->cstr();
        s32 v = ((sead::WSafeString*)((sead::SafeString*)string))->calcLength();
        messageInfo.mSize = v << 1;
    }
    field<u8>(this, 0x10) = mWriter->start(&messageInfo);
}

void MessageText::setPlaysSound(bool playsSound)
{
    mWriter->mPlaysSound = playsSound;
}

MessageText::MessageText()
{
    mWriter = new MessageWriter(0x400, NULL, false);
    mPane = NULL;
    mLineSpace = 0.0f;
    unkC = 0.0f;
    field<u8>(this, 0x10) = 0;
}

void SRCRecordCompleteWindow::updateWait()
{
    ArrowIcon* arrowIcon = mArrowIcon;
    if ((u8)arrowIcon->mState != 0 || (u8)arrowIcon->mNextState != 0) return;
    requestOut();
    removeFocusWindow(sWindowFocusMgr, this);
}

void SRCRecordCompleteWindow::startWait()
{
    LayoutWidget::startWait();
    addFocusWindow(sWindowFocusMgr, this);
}

void SRCRecordCompleteWindow::startIn()
{
    s32 widgetsOffset = mWidgetsOffset;
    s32 v = (s32)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while (v != (s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        field<u8>(v, 0xE) = 1;
        v = field<s32>(v, widgetsOffset + 0x4) - widgetsOffset;
    }
    InOutWidget::startIn();
    mLoopAnim.play(1.0f);
    mText->setMessage(sSRCRecordCompleteWindowLayoutName, (const char*)field<s32>(unk80, 0xA8));
    mText->finishPage();
    mText->update();
}

void SRCRecordCompleteWindow::onHidden()
{
    InOutWidget::onHidden();
    mLoopAnim.stop();
}

SRCRecordCompleteWindow::SRCRecordCompleteWindow()
    : LayoutWindow(1)
{
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    unk80 = NULL;
    void* p = operator new(0x14);
    if (p) new (p) MessageText();
    mText = (MessageText*)p;
    mArrowIcon = NULL;
    init(sSRCRecordCompleteWindowLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    for (s32 i = 0; i < 3; i++) {
        layout->addTrack(i, sCongratulationWindowTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 2;
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 2;
    mLoopAnim.mMode = 0;
    mLoopAnim.showFirstFrame();
    void* p2 = operator new(0x44);
    void* p3 = p2;
    if (p3) {
        new (p3) ArrowIcon(layout, "L_ArrowIcon_00");
        p2 = p3;
    }
    mArrowIcon = (ArrowIcon*)p2;
    ((Widget*)p2)->setTouchButtons(3);
    addWidget(mArrowIcon);
    nw::lyt::Pane* pane = layout->findPane("T_Message_00");
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L63;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L63:;
    unk80 = pane;
    mText->setTextBox((GameTextBox*)pane);
    mPriority = 0x41;
    addToDrawList(2);
}
