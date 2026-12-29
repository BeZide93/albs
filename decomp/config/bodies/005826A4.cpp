extern const char16* data_0070D7D8;
extern const char16* data_0070D7DC;

bool MessageMgr::getMessage(MessageInfo* out, const sead::SafeString& file, const sead::SafeString& label)
{
    if (label.mStringTop[0] == '\0' || file.mStringTop[0] == '\0' || out == NULL) return false;

    // The course's own files come first.
    sead::StrTreeMapNode* node = NULL;
    if (mCourseMessageFiles.mWork != NULL) node = mCourseMessageFiles.find(mCourseMessageFiles.mRoot, file);
    if (node == NULL) node = mMessageFiles.find(mMessageFiles.mRoot, file);
    MessageFile* messageFile = node != NULL ? ((MessageFileMapNode*)node)->mFile : NULL;

    if (messageFile == NULL) {
        sead::WSafeString text(data_0070D7DC); // "The file named wasn't found."
        out->mText = text.mStringTop;
        out->mSize = text.calcLength() * sizeof(char16);
        return false;
    }

    s32 index = messageFile->getTextIndex(label);
    if (index < 0) {
        sead::WSafeString text(data_0070D7D8); // "The label named wasn't found."
        out->mText = text.mStringTop;
        out->mSize = text.calcLength() * sizeof(char16);
        return false;
    }

    s32 size = messageFile->getTextSize(index);
    out->mText = (const char16*)messageFile->getText(index);
    out->mFile = messageFile;
    out->mSize = size;
    out->mIndex = index;
    return true;
}
