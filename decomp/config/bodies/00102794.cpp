extern const char data_006B47B8[];

s32 nn::ndm::initialize()
{
    sNdmLock.enter();
    if (sNdmUserCount == 0) {
        nn::srv::initialize();
        s32 result = nn::srv::getServiceHandle(&sNdmSession, data_006B47B8, getStringLength(data_006B47B8), 0);
        if (result < 0) {
            sNdmLock.leave();
            return result;
        }
    }
    ++sNdmUserCount;
    sNdmLock.leave();
    return 0;
}
