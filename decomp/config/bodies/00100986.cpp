extern "C" s32* func_003010C4();

void __set_errno(s32 error)
{
    *func_003010C4() = error;
}
