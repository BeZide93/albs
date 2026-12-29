#include "System/DivideByZero.hpp"

#include "Types.hpp"

// Called for a division by zero; gives back what it gets.
s32 __aeabi_idiv0(s32 value)
{
    func_00110388();
    return value;
}

void func_00110388()
{

}
