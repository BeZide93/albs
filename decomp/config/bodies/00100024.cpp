extern s32 data_007279F0[];
extern s32 data_007AF434[];

void clearBss()
{
    for (s32* word = data_007279F0; word < data_007AF434; ++word) *word = 0;
}
