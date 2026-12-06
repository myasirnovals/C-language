#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_TEKS 1000
#define MAX_KATA 200
#define MAX_PANJANG_KATA 50
#define SENTINEL '#'

typedef struct {
    char huruf[MAX_PANJANG_KATA];
    int panjang;
} Kata;

typedef struct {
    Kata daftar[MAX_KATA];
    int jumlah;
} DaftarKata;

int AdalahTandaBaca(char c);
int BacaNaskah(char naskah[]);
void PecahKata(const char naskah[], DaftarKata *dk);
int HitungVokal(const char naskah[]);
int SamaKata(const char *a, const char *b);
void CariKata(const DaftarKata *dk, const char *target);
void CetakTerbalik(const char naskah[], int panjang);
void CetakTandaBaca(const char naskah[]);

int AdalahTandaBaca(char c)
{
    return (c == '.' || c == ',' || c == '?' || c == '!');
}

int BacaNaskah(char naskah[])
{
    int ch, i;

    i = 0;
    while (i < MAX_TEKS - 1) {
        ch = getchar();
        if (ch == EOF || ch == SENTINEL) {
            break;
        }
        naskah[i] = (char)ch;
        i++;
    }
    naskah[i] = '\0';

    /* Buang sisa karakter di baris yang sama setelah sentinel agar menu tidak ikut terbaca. */
    if (ch == SENTINEL) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    return i;
}

void PecahKata(const char naskah[], DaftarKata *dk)
{
    int i, len;
    char c;

    dk->jumlah = 0;
    len = 0;

    for (i = 0; naskah[i] != '\0'; i++) {
        c = naskah[i];
        /* Pisahkan kata berdasarkan spasi maupun tanda baca agar kata bersih saat dicari. */
        if (isspace((unsigned char)c) || AdalahTandaBaca(c)) {
            if (len > 0) {
                dk->daftar[dk->jumlah].huruf[len] = '\0';
                dk->daftar[dk->jumlah].panjang = len;
                dk->jumlah++;
                len = 0;
                if (dk->jumlah >= MAX_KATA) {
                    break;
                }
            }
        } else {
            if (len < MAX_PANJANG_KATA - 1) {
                dk->daftar[dk->jumlah].huruf[len] = c;
                len++;
            }
        }
    }

    if (len > 0 && dk->jumlah < MAX_KATA) {
        dk->daftar[dk->jumlah].huruf[len] = '\0';
        dk->daftar[dk->jumlah].panjang = len;
        dk->jumlah++;
    }
}

int HitungVokal(const char naskah[])
{
    int i, jumlah;
    char c;

    jumlah = 0;
    for (i = 0; naskah[i] != '\0'; i++) {
        c = (char)tolower((unsigned char)naskah[i]);
        if (c == 'a' || c == 'i' || c == 'u' || c == 'e' || c == 'o') {
            jumlah++;
        }
    }
    return jumlah;
}

int SamaKata(const char *a, const char *b)
{
    int i;

    i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

void CariKata(const DaftarKata *dk, const char *target)
{
    int i, ketemu;

    ketemu = 0;
    printf("Hasil pencarian kata \"%s\": ", target);
    for (i = 0; i < dk->jumlah; i++) {
        if (SamaKata(dk->daftar[i].huruf, target)) {
            if (ketemu == 0) {
                printf("ditemukan pada kata ke-%d", i + 1);
            } else {
                printf(", ke-%d", i + 1);
            }
            ketemu++;
        }
    }

    if (ketemu == 0) {
        printf("tidak ditemukan.\n");
    } else {
        printf(" (total %d kali).\n", ketemu);
    }
}

void CetakTerbalik(const char naskah[], int panjang)
{
    int i;

    printf("Teks terbalik:\n");
    for (i = panjang - 1; i >= 0; i--) {
        putchar(naskah[i]);
    }
    printf("\n");
}

void CetakTandaBaca(const char naskah[])
{
    int i, titik, koma, tanya, seru, total;

    titik = 0;
    koma = 0;
    tanya = 0;
    seru = 0;

    for (i = 0; naskah[i] != '\0'; i++) {
        if (naskah[i] == '.') {
            titik++;
        } else if (naskah[i] == ',') {
            koma++;
        } else if (naskah[i] == '?') {
            tanya++;
        } else if (naskah[i] == '!') {
            seru++;
        }
    }

    total = titik + koma + tanya + seru;
    printf("\nDaftar Tanda Baca Ditemukan:\n");
    printf("Titik (.)       : %d\n", titik);
    printf("Koma (,)        : %d\n", koma);
    printf("Tanda tanya (?) : %d\n", tanya);
    printf("Tanda seru (!)  : %d\n", seru);
    printf("Total           : %d\n", total);
}

int main(void)
{
    char naskah[MAX_TEKS];
    char target[MAX_PANJANG_KATA];
    DaftarKata dk;
    int panjang, menu;

    printf("Program Teks Editor Sederhana\n");
    printf("Ketik naskah lalu akhiri dengan karakter '%c':\n", SENTINEL);

    panjang = BacaNaskah(naskah);
    PecahKata(naskah, &dk);

    while (1) {
        printf("\nMenu Teks Editor:\n");
        printf("1. Jumlah kata\n");
        printf("2. Banyaknya huruf vokal\n");
        printf("3. Mencari kata tertentu\n");
        printf("4. Mencetak semua teks secara terbalik\n");
        printf("5. Menemukan tanda baca\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");

        if (scanf("%d", &menu) != 1) {
            break;
        }

        if (menu == 0) {
            printf("Selesai.\n");
            break;
        } else if (menu == 1) {
            printf("Jumlah kata: %d\n", dk.jumlah);
        } else if (menu == 2) {
            printf("Banyaknya huruf vokal: %d\n", HitungVokal(naskah));
        } else if (menu == 3) {
            printf("Masukkan kata yang dicari: ");
            if (scanf("%49s", target) != 1) {
                break;
            }
            CariKata(&dk, target);
        } else if (menu == 4) {
            CetakTerbalik(naskah, panjang);
        } else if (menu == 5) {
            CetakTandaBaca(naskah);
        } else {
            printf("Menu tidak valid.\n");
        }
    }

    return 0;
}
