#include "Gfx/Graphics.hpp"
#include "Types.hpp"

sead::Graphics::Graphics()
{
    mLockThread = NULL;
    mLockCount = 0;
    mLockCallback = NULL;
}

sead::Graphics::~Graphics()
{

}
