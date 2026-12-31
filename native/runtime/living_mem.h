#ifndef LIVING_MEM_H
#define LIVING_MEM_H
/* The block of the areas around that live (albw/living.cpp): where the game and where its graphics card have it. A place in a
   vertex loader or index buffer counts from 0x18000000 in 28 bits, so it has to lie below 0x28000000 */
#define LIVING_VA 0x24000000u
#define LIVING_PA 0x19800000u
#define LIVING_SIZE 0x06800000u
#endif
