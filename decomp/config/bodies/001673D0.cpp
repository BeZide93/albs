void AnimLayout::load(const sead::SafeString& name, LayoutTextSearcher* textSearcher)
{
    s32 be0[6];
    MessageInfo messageInfo;
    s32 bb8[35];
    s32 v13;
    bool message;
    mName.copy(name);
    void* p2 = operator new(0x34);
    if (p2) {
        field<s32>(p2, 0x0) = 0;
        field<s32>(p2, 0x4) = 0;
        field<s32>(p2, 0x8) = 0;
        field<s32>(p2, 0xC) = 0;
        field<s32>(p2, 0x10) = 0;
        field<s32>(p2, 0x14) = 0;
        field<s32>(p2, 0x18) = 0;
        field<s32>(p2, 0x1C) = 0;
        field<s32>(p2, 0x20) = 0;
        field<s32>(p2, 0x24) = 0;
        field<s32>(p2, 0x28) = 0;
        field<s32>(p2, 0x2C) = 0;
        field<s32>(p2, 0x30) = 0;
        new (p2) GameLayout();
    }
    mLayout = (GameLayout*)p2;
    LayoutArchiveMgr* sLayoutArchiveMgr2 = sLayoutArchiveMgr;
    new (bb8) sead::FormatFixedSafeString<128>("%s.bflyt", (s32)name.cstr());
    void* p4 = sLayoutArchiveMgr2->mLoadedAccessor.getResource(0x626C7974, ((sead::SafeString*)bb8)->cstr(), NULL);
    LayoutTextSearcher defaultTextSearcher;
    if (!textSearcher) textSearcher = &defaultTextSearcher;
    mLayout->build(p4, &sLayoutArchiveMgr2->mLoadedAccessor, NULL, textSearcher);
    nw::lyt::Pane* rootPane = mLayout->mRootPane;
    if (rootPane) {
        do {
            if (rootPane) {
                s32 runtimeTypeInfo = rootPane->getRuntimeTypeInfo();
                for (;;) {
                    s32 v6 = runtimeTypeInfo;
                    if ((u32)v6 == (u32)(s32)&sGameTextBoxTypeInfo) break;
                    runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
                    if (runtimeTypeInfo == 0) goto L9B;
                }
                nw::lyt::Pane* pane = rootPane;
                if (pane) {
                    ((GameTextBox*)rootPane)->readUserData();
                    if (field<u8>(pane, 0x148) == 0 || field<s32>(pane, 0xA8) == 0 || ((s32)pane != -0x99 && pane->mUserData[0] == 64)) goto LA7;
                    messageInfo.mText = NULL;
                    messageInfo.mFile = NULL;
                    messageInfo.mIndex = -1;
                    messageInfo.mSize = 0;
                    s32 v12 = field<s32>(pane, 0xA8);
                    field<s32>(be0, 0x4) = v12;
                    if (field<u8>(field<s32>(be0, 0x4), 0x0) != 0) {
                        const char* p5 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v12))->cstr();
                        s32 i = 0;
                        while (p5[i] != 0) {
                            i++;
                            if (i <= 0x40000) continue;
                        LB3:;
                            v13 = field<s32>(be0, 0x4);
                        LB6:;
                            if (field<u8>(v13, 0x0) == 64) goto LC2;
                            MessageMgr* sMessageMgr2 = sMessageMgr;
                            if (!sMessageMgr2) goto LC2;
                            message = sMessageMgr2->getMessage(&messageInfo, name, (const char*)v12);
                            goto LC3;
                        }
                        if (i > 0x40000 || i >= 0) goto LB3;
                        v13 = (s32)data_006C57E0;
                        goto LB6;
                    }
                LC2:;
                    message = false;
                LC3:;
                    if (!message) goto LA7;
                    ((GameTextBox*)pane)->fitText((TextSpan*)&messageInfo);
                    goto LA7;
                }
            }
        L9B:;
            if (rootPane) {
                s32 runtimeTypeInfo7 = rootPane->getRuntimeTypeInfo();
                for (;;) {
                    s32 v7 = runtimeTypeInfo7;
                    if ((u32)v7 == (u32)(s32)&sPictureTypeInfo) break;
                    runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
                    if (runtimeTypeInfo7 == 0) goto LA7;
                }
                nw::lyt::Pane* pane2 = rootPane;
                if (pane2) localizePicture(pane2);
            }
        LA7:;
            rootPane = getNextPane(rootPane);
        } while (rootPane);
    }
}
