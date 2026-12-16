
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspctrl.h>
#include <psputils.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

PSP_MODULE_INFO("Super Mario Bros Native", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_W 480
#define SCREEN_H 272
#define PRG_SIZE 32768
#define CHR_SIZE 8192

static unsigned int __attribute__((aligned(16))) list[262144];

unsigned char romPRG[PRG_SIZE];
unsigned char romCHR[CHR_SIZE];

int romLoaded = 0;
char statusText[64] = "INSERT ROM";

int loadROM(void) {
    FILE *f = fopen("ms0:/PSP/GAME/Mario/rom.nes", "rb");

    if (!f) {
        strcpy(statusText, "ROM NOT FOUND");
        return 0;
    }

    unsigned char header[16];

    if (fread(header, 1, 16, f) != 16) {
        fclose(f);
        strcpy(statusText, "INVALID ROM");
        return 0;
    }

    if (memcmp(header, "NES\x1A", 4) != 0) {
        fclose(f);
        strcpy(statusText, "INVALID NES");
        return 0;
    }

    if (header[4] != 2 || header[5] != 1 ||
        (header[6] >> 4) != 0) {
        fclose(f);
        strcpy(statusText, "UNSUPPORTED ROM");
        return 0;
    }

    if (fread(romPRG, 1, PRG_SIZE, f) != PRG_SIZE ||
        fread(romCHR, 1, CHR_SIZE, f) != CHR_SIZE) {
        fclose(f);
        strcpy(statusText, "ROM DATA ERROR");
        return 0;
    }

    fclose(f);

    strcpy(statusText, "ROM LOADED");
    return 1;
}

void graphicsInit(void) {
    sceGuInit();
    sceGuStart(GU_DIRECT, list);

    sceGuDrawBuffer(GU_PSM_8888, (void*)0, 512);
    sceGuDispBuffer(480, 272, (void*)0x88000, 512);
    sceGuOffset(2048 - 240, 2048 - 136);
    sceGuViewport(2048, 2048, 480, 272);
    sceGuScissor(0, 0, 480, 272);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_DEPTH_TEST);

    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);
}

void drawScreen(void) {
    sceGuStart(GU_DIRECT, list);

    sceGuClearColor(0xFF302020);
    sceGuClear(GU_COLOR_BUFFER_BIT);

    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuSwapBuffers();
}

int main(void) {
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);

    graphicsInit();

    romLoaded = loadROM();

    while (1) {
        drawScreen();
    }

    sceGuTerm();
    sceKernelExitGame();
    return 0;
}
