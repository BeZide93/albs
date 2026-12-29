void nn::fnd::DateTime::set(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 milliSecond)
{
    const s32 days = dateToDays(year, month, day);
    mMilliSeconds = (s64)days * (24 * 60 * 60 * 1000) + (s64)hour * (60 * 60 * 1000) + (s64)minute * (60 * 1000) + (s64)second * 1000 + milliSecond;
}
