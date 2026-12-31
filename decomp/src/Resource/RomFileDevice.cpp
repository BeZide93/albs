#include "Resource/RomFileDevice.hpp"


sead::RomFileDevice::~RomFileDevice()
{

}

const char* sead::RomFileDevice::getArchiveName()
{
    return "rom";
}
