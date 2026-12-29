#pragma once

#include "Types.hpp"

class FileSelectB;
class FileSelectT;
class KeyBoardGuide;
class SelectFrame;
class TitleB;
class TitleLogo;
class TitleT;
namespace nw { namespace lyt { class Pane; } }
namespace sead { class Heap; }

// The layouts of the title and of the file selection.
// 0x30 bytes, as far as is known
class FileSelectLayoutMgr
{
public:
    virtual ~FileSelectLayoutMgr(); // 002DFF3C v00
    void openFileSelect(); // 0012C738
    void openTitleLogo(); // 002DFB68
    static FileSelectLayoutMgr* createInstance(sead::Heap* heap); // 002DFB9C
    void createLayouts(); // 002DFDA8
    void skipOut(); // 002DFD00
    void closeTitle(); // 002DFC2C
    void showTitle(); // 002DFEC0
    s32 getSelectedFile(); // 00547430
    bool isTitleLogoShown(); // 0054743C
    s32 getDecidedFile(); // 00576158
    void openCursor(); // 002DFB78
    void moveCursor(nw::lyt::Pane* pane); // 00450178
    void openKeyBoardGuide(); // 002DFCD8
    void closeKeyBoardGuide(); // 002DFCEC
    bool isKeyBoardGuideClosed(); // 00547454
    bool isKeyBoardGuideOpen(); // 00547480
    bool isCursorShown(); // 00547404
    void closeCursor(); // 002DFB38
    void showFile(u8 file); // 0045E4AC
    void hideFile(); // 0045E5C4

    u8 unk4[0x10];
    TitleT* mTitleT; // 14
    TitleLogo* mTitleLogoT; // 18
    FileSelectT* mFileSelectT; // 1C
    KeyBoardGuide* mKeyBoardGuide; // 20
    FileSelectB* mFileSelectB; // 24
    SelectFrame* mCursor; // 28
    TitleB* mTitleB; // 2C
};
