#include <stdio.h>
#include <ctype.h>

#define TINGGI 15
#define LEBAR 25

typedef struct {
    char sel[TINGGI][LEBAR];
    int baris;
    int kolom;
} Kanvas;

void InisialisasiKanvas(Kanvas *k);
void CetakKanvas(const Kanvas *k);
int Gerak(Kanvas *k, int dBaris, int dKolom);

void InisialisasiKanvas(Kanvas *k)
{
    int i, j;

    for (i = 0; i < TINGGI; i++) {
        for (j = 0; j < LEBAR; j++) {
            k->sel[i][j] = ' ';
        }
    }
    k->baris = TINGGI / 2;
    k->kolom = LEBAR / 2;
    k->sel[k->baris][k->kolom] = '+';
}

void CetakKanvas(const Kanvas *k)
{
    int i, j;

    printf("\n+");
    for (j = 0; j < LEBAR; j++) {
        printf("-");
    }
    printf("+\n");

    for (i = 0; i < TINGGI; i++) {
        printf("|");
        for (j = 0; j < LEBAR; j++) {
            putchar(k->sel[i][j]);
        }
        printf("|\n");
    }

    printf("+");
    for (j = 0; j < LEBAR; j++) {
        printf("-");
    }
    printf("+\n");
    printf("Posisi kursor: (%d, %d)\n", k->baris, k->kolom);
}

int Gerak(Kanvas *k, int dBaris, int dKolom)
{
    int barisBaru, kolomBaru;

    barisBaru = k->baris + dBaris;
    kolomBaru = k->kolom + dKolom;

    if (barisBaru < 0 || barisBaru >= TINGGI || kolomBaru < 0 || kolomBaru >= LEBAR) {
        return 0;
    }

    k->baris = barisBaru;
    k->kolom = kolomBaru;
    k->sel[k->baris][k->kolom] = '+';
    return 1;
}

int main(void)
{
    Kanvas kanvas;
    char tombol;
    int berhasil, perluCetak;

    InisialisasiKanvas(&kanvas);
    printf("Program Mesin Gambar Sederhana (%dx%d)\n", TINGGI, LEBAR);
    printf("Tombol arah: w=atas, x=bawah, a=kiri, d=kanan,\n");
    printf("q=serong kiri atas, e=serong kanan atas,\n");
    printf("z=serong kiri bawah, c=serong kanan bawah,\n");
    printf("r=reset kanvas, 0=keluar\n");
    CetakKanvas(&kanvas);

    while (1) {
        printf("Masukkan tombol arah: ");
        if (scanf(" %c", &tombol) != 1) {
            break;
        }
        tombol = (char)tolower((unsigned char)tombol);

        if (tombol == '0') {
            printf("Selesai menggambar.\n");
            break;
        }

        berhasil = 1;
        perluCetak = 1;
        switch (tombol) {
            case 'w':
                berhasil = Gerak(&kanvas, -1, 0);
                break;
            case 'x':
                berhasil = Gerak(&kanvas, 1, 0);
                break;
            case 'a':
                berhasil = Gerak(&kanvas, 0, -1);
                break;
            case 'd':
                berhasil = Gerak(&kanvas, 0, 1);
                break;
            case 'q':
                berhasil = Gerak(&kanvas, -1, -1);
                break;
            case 'e':
                berhasil = Gerak(&kanvas, -1, 1);
                break;
            case 'z':
                berhasil = Gerak(&kanvas, 1, -1);
                break;
            case 'c':
                berhasil = Gerak(&kanvas, 1, 1);
                break;
            case 'r':
                InisialisasiKanvas(&kanvas);
                printf("Kanvas direset ke posisi tengah.\n");
                break;
            default:
                printf("Tombol '%c' tidak dikenal.\n", tombol);
                perluCetak = 0;
                break;
        }

        if (!berhasil) {
            printf("Gerakan mentok di batas bidang gambar.\n");
        } else if (perluCetak) {
            CetakKanvas(&kanvas);
        }
    }

    return 0;
}
