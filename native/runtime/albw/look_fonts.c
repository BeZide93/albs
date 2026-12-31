/* Inter (externals/fonts/Inter, the SIL Open Font License), inside the program: the start screen's lettering, and the settings'
   until the game's own was read from the player's game file (src/albw/look.cpp). ALBW_FONT_DIR: its folder (CMakeLists.txt). */
#if defined(_WIN32)
#define DATA ".section .rdata,\"dr\"\n"
#elif defined(__APPLE__)
#define DATA ".section __TEXT,__const\n"
#else
#define DATA ".section .rodata\n"
#endif
#ifdef __APPLE__
#define NAME(n) "_" n
#else
#define NAME(n) n
#endif
#define FONT(name, file) \
    __asm__(DATA ".globl " NAME(name) "\n.globl " NAME(name) "_end\n.balign 16\n" NAME(name) ":\n.incbin \"" ALBW_FONT_DIR "/" file "\"\n" \
            NAME(name) "_end:\n.byte 0\n.balign 16\n.text\n");
FONT("albw_inter_regular", "Inter-Regular.ttf")
FONT("albw_inter_semibold", "Inter-SemiBold.ttf")
FONT("albw_inter_bold", "Inter-Bold.ttf")
typedef int albw_look_fonts_here;   /* (a translation unit holds something) */
