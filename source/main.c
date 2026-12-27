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

// Password segreta per l'Admin: SU, GIU', 1, 2
const u32 PASSWORD_ADMIN[4] = {
    WPAD_BUTTON_UP,
    WPAD_BUTTON_DOWN,
    WPAD_BUTTON_1,
    WPAD_BUTTON_2
};
int passo_password = 0;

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
        printf("[A] Aggiorna notizie   [HOME] Esci\n");
        if (passo_password > 0) {
            printf("\nInserimento codice Admin: %d/4...\n", passo_password);
        }
    } else {
        printf("MODALITA': ADMIN (Accesso Consentito!)\n\n");
        printf("Ciao Admin! Qui puoi pubblicare nuove notizie.\n");
        printf("[A] Aggiungi notizia di prova\n");
        printf("[B] Esci da Admin e torna a Classico\n");
    }
}

int main(int argc, char **argv) {
    VIDEO_Init();
    WPAD_Init();
    rmode = VIDEO_GetPreferredMode(NULL);
    xfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));
    CON_Init(xfb, 20, 20, rmode->fbWidth, rmode->xfbHeight, rmode->fbWidth * VI_DISPLAY_PIX_SZ);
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

        if (modalita_admin == 0 && pressed != 0) {
            // Controlla se il tasto premuto corrisponde al prossimo tasto della password
            if (pressed & PASSWORD_ADMIN[passo_password]) {
                passo_password++;
                if (passo_password == 4) {
                    // Password corretta! Entra in Admin
                    modalita_admin = 1;
                    passo_password = 0;
                }
                mostra_schermata(modalita_admin);
            } else if (!(pressed & WPAD_BUTTON_A)) {
                // Tasto sbagliato: azzera il codice segreto!
                if (passo_password > 0) {
                    passo_password = 0;
                    mostra_schermata(modalita_admin);
                }
            }
        }

        if (modalita_admin == 1 && (pressed & WPAD_BUTTON_B)) {
            modalita_admin = 0;
            passo_password = 0;
            mostra_schermata(modalita_admin);
        }

        if (modalita_admin == 1 && (pressed & WPAD_BUTTON_A)) {
            strcpy(notizie, "1) NUOVA NEWS DALL'ADMIN!\n2) Benvenuti su Viva i videogiochi!\n");
            modalita_admin = 0;
            passo_password = 0;
            mostra_schermata(modalita_admin);
        }

        VIDEO_WaitVSync();
    }
    return 0;
}
