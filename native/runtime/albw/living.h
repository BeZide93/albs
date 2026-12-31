// The areas around Link's live too (living.cpp)
#pragma once
#include <cstdint>
#include <vector>
#include "../living_mem.h"

/// Whether an area that is not Link's has its turn just now.
bool albw_living_pass();
/// An area beside Link's being loaded.
bool albw_living_making();
/// Whether an area is there with all its actors.
bool albw_living_here(int course, int scene);

/// Whether they are kept: the game reads no area ahead, and none is changed to its way (living_cross instead).
bool albw_living_on();
/// Whether Link is in one of ours: the game's own scroll into the next is no longer possible.
bool albw_living_in();
/// Link walks over the line into that area (from where he can: `can`). 1: he is in it from this frame's end on, or it is to be asked
/// again in the next one; 0: the game's own change; 2: the same, with a fade.
int albw_living_cross(int course, int scene, bool can);

// seamless.cpp
/// Told of a change made here.
void albw_seamless_changed();
bool albw_seamless_in_room();

// neighbours.cpp
bool albw_area_square(int course, int scene, float out[4]);
/// An area's archive, unpacked (any thread); its name if asked for.
std::vector<uint8_t> albw_area_archive(int course, int scene, const char** name);
/// The other areas of its map, the nearest to the picture first, and how far each is from its edge: how many.
/// Whether the list of the map's areas is still to be read (the squares not known yet).
bool albw_areas_unread();
/// Whether the picture's place is known (not right after a state was loaded).
bool albw_view_known();
int albw_areas_near(int course, int scene, int* out, float* gap, int most);
