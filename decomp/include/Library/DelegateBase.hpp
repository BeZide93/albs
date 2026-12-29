#pragma once


namespace sead { class DelegateBase; }

// 0x8 bytes, as far as is known
class sead::DelegateBase
{
public:
    DelegateBase(); // 0010D0C0
    virtual void invoke(); // 0068B45C v00

    void* mObject; // 4
};
