void xlink::SystemELink::addError(u8 type, xlink::UserResourceNodeELink* user, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    if (mErrorMgr) {
        sead::FixedSafeString<256> text;
        text.formatV(format, args);
        mErrorMgr->add(type, user, text.cstr());
    }
    va_end(args);
}
