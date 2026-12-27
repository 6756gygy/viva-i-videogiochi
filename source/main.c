#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gccore.h>
#include <wiiuse/wpad.h>
#include <network.h>

static void *xfb = NULL;
static GXRModeObj *rmode = NULL;

char notizie[512] = 
    "1) Benvenuti su Viva i videogiochi!\n"
    "2) Nuovo video in arrivo sul canale WhatsApp!\n"
    "3) Gioco della settimana: Super Mario Galaxy.\n";

void mostra_schermata(int modalita_admin) {
    printf("\x1b[2J");
    printf("\x1b[2;0H");
    printf("==================================================\n");
    printf("          CANALE: VIVA I VIDEOGIOCHI              \n");
    printf("==================================================\n\n");

    if (modalita_admin == 0) {
        printf("MODALITA': CLASSICO (Lettura)\n\n");
        printf("ULTIME NOTIZIE:\n");
        printf("--------------------------------------------------\n");
        printf("%s\n", notizie);
        printf("--------------------------------------------------\n\n");
        printf("Comandi:\n");
        printf("[A] Aggiorna notizie   [1] Entra come Admin   [HOME] Esci\n");
    } else {
        printf("MODALITA': ADMIN (Pannello di controllo)\n\n");
        printf("Ciao Admin! Qui potrai inviare nuove notizie.\n");
        printf("[A] Aggiungi notizia di prova\n");
        printf("[B] Torna alla modalita' Classica\n");
    }
}

int main(int argc, char **argv) {
    VIDEO_Init();
    WPAD_Init();
    rmode = VIDEO_GetPreferredMode(NULL);
    xfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));
    console_init(xfb, 20, 20, rmode->fbWidth, rmode->fbHeight, rmode->fbWidth * VI_DISPLAY_PIX_PER_CHAR);
    VIDEO_Configure(rmode);
    VIDEO_SetNextFramebuffer(xfb);
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    VIDEO_WaitVSync();

    int modalita_admin = 0;
    mostra_schermata(modalita_admin);

    while(1) {
        WPAD_ScanPads();
        u32 pressed = WPAD_ButtonsDown(0);

        if (pressed & WPAD_BUTTON_HOME) {
            exit(0);
        }

        if (modalita_admin == 0 && (pressed & WPAD_BUTTON_1)) {
            modalita_admin = 1;
            mostra_schermata(modalita_admin);
        }

        if (modalita_admin == 1 && (pressed & WPAD_BUTTON_B)) {
            modalita_admin = 0;
            mostra_schermata(modalita_admin);
        }

        if (modalita_admin == 1 && (pressed & WPAD_BUTTON_A)) {
            strcpy(notizie, "1) NUOVA NEWS DALL'ADMIN!\n2) Benvenuti su Viva i videogiochi!\n");
            modalita_admin = 0;
            mostra_schermata(modalita_admin);
        }

        VIDEO_WaitVSync();
    }
    return 0;
}
