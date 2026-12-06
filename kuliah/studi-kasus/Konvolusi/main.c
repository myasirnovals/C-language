#include <stdio.h>

#define MAX_BARIS 20
#define MAX_KOLOM 20

typedef struct {
    int data[MAX_BARIS][MAX_KOLOM];
    int baris;
    int kolom;
} Matriks;

int BacaRentang(const char *label, int min, int maks);
int BacaIsiMatriks(Matriks *m, int baris, int kolom);
void Konvolusi(Matriks input, Matriks kernel, Matriks *hasil);
void CetakMatriks(const char *judul, Matriks m);

int BacaRentang(const char *label, int min, int maks)
{
    int nilai;

    do {
        printf("%s (%d-%d): ", label, min, maks);
        if (scanf("%d", &nilai) != 1) {
            return -1;
        }
        if (nilai < min || nilai > maks) {
            printf("Nilai harus berada di rentang %d sampai %d.\n", min, maks);
        }
    } while (nilai < min || nilai > maks);

    return nilai;
}

int BacaIsiMatriks(Matriks *m, int baris, int kolom)
{
    int i, j;

    m->baris = baris;
    m->kolom = kolom;
    for (i = 0; i < baris; i++) {
        printf("Baris ke-%d (%d angka): ", i + 1, kolom);
        for (j = 0; j < kolom; j++) {
            if (scanf("%d", &m->data[i][j]) != 1) {
                return 0;
            }
        }
    }
    return 1;
}

void Konvolusi(Matriks input, Matriks kernel, Matriks *hasil)
{
    int i, j, p, q, jumlah;

    /* Konvolusi valid (tanpa padding, stride 1) menghasilkan ukuran (M - P + 1) x (N - Q + 1). */
    hasil->baris = input.baris - kernel.baris + 1;
    hasil->kolom = input.kolom - kernel.kolom + 1;

    for (i = 0; i < hasil->baris; i++) {
        for (j = 0; j < hasil->kolom; j++) {
            jumlah = 0;
            for (p = 0; p < kernel.baris; p++) {
                for (q = 0; q < kernel.kolom; q++) {
                    jumlah += input.data[i + p][j + q] * kernel.data[p][q];
                }
            }
            hasil->data[i][j] = jumlah;
        }
    }
}

void CetakMatriks(const char *judul, Matriks m)
{
    int i, j;

    printf("\n%s (%dx%d):\n", judul, m.baris, m.kolom);
    for (i = 0; i < m.baris; i++) {
        for (j = 0; j < m.kolom; j++) {
            printf("%5d", m.data[i][j]);
        }
        printf("\n");
    }
}

int main(void)
{
    Matriks input, kernel, hasil;
    int barisInput, kolomInput, barisKernel, kolomKernel;

    printf("Program Konvolusi Matriks Sederhana\n");

    barisInput = BacaRentang("Masukkan jumlah baris matriks input", 1, MAX_BARIS);
    kolomInput = BacaRentang("Masukkan jumlah kolom matriks input", 1, MAX_KOLOM);
    if (barisInput < 0 || kolomInput < 0) {
        return 1;
    }

    printf("\nMasukkan elemen matriks input:\n");
    if (!BacaIsiMatriks(&input, barisInput, kolomInput)) {
        return 1;
    }

    printf("\nUkuran kernel tidak boleh melebihi matriks input.\n");
    barisKernel = BacaRentang("Masukkan jumlah baris kernel", 1, input.baris);
    kolomKernel = BacaRentang("Masukkan jumlah kolom kernel", 1, input.kolom);
    if (barisKernel < 0 || kolomKernel < 0) {
        return 1;
    }

    printf("\nMasukkan elemen kernel:\n");
    if (!BacaIsiMatriks(&kernel, barisKernel, kolomKernel)) {
        return 1;
    }

    Konvolusi(input, kernel, &hasil);

    CetakMatriks("Matriks Input", input);
    CetakMatriks("Matriks Kernel", kernel);
    CetakMatriks("Hasil Konvolusi", hasil);

    return 0;
}
