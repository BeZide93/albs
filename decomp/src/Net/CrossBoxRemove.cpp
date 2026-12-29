#include "Net/CrossOwnPacket.hpp"
#include "Net/MessageBox.hpp"
#include "Types.hpp"

bool CrossBox::remove()
{
    s32 isRemoved;
    if ((((nn::cec::MessageBox*)this)->remove() & (s32)0x80000000) >= 0) {
        isRemoved = 1;
    } else {
        isRemoved = 0;
    }
    return isRemoved;
}
