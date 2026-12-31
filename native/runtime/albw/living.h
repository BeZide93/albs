// The areas around Link's live too (living.cpp)
#pragma once
#include <cstdint>
#include <vector>
#include "../living_mem.h"

/// Whether an area that is not Link's has its turn just now.
bool albw_living_pass();
/// Whether an area is there with all its actors.
bool albw_living_here(int course, int scene);

// neighbours.cpp
bool albw_area_square(int course, int scene, float out[4]);
/// An area's archive, unpacked (any thread); its name if asked for.
std::vector<uint8_t> albw_area_archive(int course, int scene, const char** name);
/// The areas of the map that touch one, the nearest to it first: how many.
int albw_areas_beside(int course, int scene, int* out, int most);
