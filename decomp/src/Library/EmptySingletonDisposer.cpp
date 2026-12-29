#include "Library/EmptySingletonDisposer.hpp"

#include "Library/EmptySingleton.hpp"
#include "Types.hpp"

C_006F5124::~C_006F5124()
{
    if (this == data_0071663C) {
        data_0071663C = NULL;
        data_00716638 = NULL;
    }
}
