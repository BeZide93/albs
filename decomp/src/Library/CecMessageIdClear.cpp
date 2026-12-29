#include "Net/BoxName.hpp"

void nn::cec::MessageId::clear()
{
    mWords[0] = 0;
    mWords[1] = 0;
}
