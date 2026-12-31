static const char sServiceNames[][7] = { "cecd:u", "cecd:s" };

s32 nn::cec::connect()
{
    s32 result = nn::srv::initialize();
    if (result < 0) return result;
    return nn::srv::getServiceHandle(&sCecSession, sServiceNames[0], getStringLength(sServiceNames[0]), 0);
}
