ConsoleSettings::ConsoleSettings()
    : mLanguage(cLanguage_Japanese), mIsEulaAgreed(false), mIsStreetPassRestricted(false), mRegionName("JP"), mLanguageFolder("JP_Japanese"), mCountry(0)
{
    unk0[0] = 0;
    *(u16*)unk4 = 0;
    memset(&mAddress, 0, sizeof(mAddress));
    memset(&mUserName, 0, sizeof(mUserName));
}
