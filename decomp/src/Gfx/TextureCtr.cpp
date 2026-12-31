#include "Gfx/TextureCtr.hpp"

#include "Gfx/DirectTextureCtr.hpp"

sead::TextureCtr::TextureCtr()
{

}

sead::DirectTextureCtr* sead::TextureCtr::getDirectTexture()
{
    return (sead::DirectTextureCtr*)this;
}
