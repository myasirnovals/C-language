#include <stdio.h>

#define MAX_PESERTA 50
#define MAX_JURI 20

typedef struct {
    char nama[31];
    int nilai[MAX_JURI];
    double nilaiAkhir;
    int pakaiSemua;
} Peserta;

int AdaNilaiSama(const int nilai[], int m);
double HitungNilaiAkhir(const int nilai[], int m, int *pakaiSemua);
void UrutMenurun(Peserta daftar[], int n);
void CetakPeringkat(const Peserta daftar[], int n);

int AdaNilaiSama(const int nilai[], int m)
{
    int i, j;

    for (i = 0; i < m - 1; i++) {
        for (j = i + 1; j < m; j++) {
            if (nilai[i] == nilai[j]) {
                return 1;
            }
        }
    }
    return 0;
}

double HitungNilaiAkhir(const int nilai[], int m, int *pakaiSemua)
{
    int i, total, maks1, maks2;

    if (m == 1) {
        *pakaiSemua = 1;
        return (double)nilai[0];
    }

    if (AdaNilaiSama(nilai, m)) {
        total = 0;
        for (i = 0; i < m; i++) {
            total += nilai[i];
        }
        *pakaiSemua = 1;
        return (double)total / m;
    }

    /* Jika seluruh nilai juri berbeda, ambil dua nilai tertinggi saja. */
    maks1 = -1;
    maks2 = -1;
    for (i = 0; i < m; i++) {
        if (nilai[i] > maks1) {
            maks2 = maks1;
            maks1 = nilai[i];
        } else if (nilai[i] > maks2) {
            maks2 = nilai[i];
        }
    }
    *pakaiSemua = 0;
    return (maks1 + maks2) / 2.0;
}

void UrutMenurun(Peserta daftar[], int n)
{
    int i, j, idxMaks;
    Peserta tampung;

    for (i = 0; i < n - 1; i++) {
        idxMaks = i;
        for (j = i + 1; j < n; j++) {
            if (daftar[j].nilaiAkhir > daftar[idxMaks].nilaiAkhir) {
                idxMaks = j;
            }
        }
        if (idxMaks != i) {
            tampung = daftar[i];
            daftar[i] = daftar[idxMaks];
            daftar[idxMaks] = tampung;
        }
    }
}

void CetakPeringkat(const Peserta daftar[], int n)
{
    int i;
    const char *metode;

    printf("\nHasil Peringkat Lomba\n");
    printf("%-4s %-25s %-18s %s\n", "No", "Nama Peserta", "Metode Hitung", "Nilai Akhir");
    for (i = 0; i < n; i++) {
        metode = daftar[i].pakaiSemua ? "Rata-rata semua" : "2 nilai terbesar";
        printf("%-4d %-25s %-18s %.2f\n",
               i + 1, daftar[i].nama, metode, daftar[i].nilaiAkhir);
    }
}

int main(void)
{
    Peserta daftar[MAX_PESERTA];
    int n, m, i, j, nilaiInput;

    printf("Program Pengelolaan Lomba\n");

    do {
        printf("Masukkan jumlah peserta (1-%d): ", MAX_PESERTA);
        if (scanf("%d", &n) != 1) {
            return 1;
        }
    } while (n < 1 || n > MAX_PESERTA);

    do {
        printf("Masukkan jumlah juri (1-%d): ", MAX_JURI);
        if (scanf("%d", &m) != 1) {
            return 1;
        }
    } while (m < 1 || m > MAX_JURI);

    for (i = 0; i < n; i++) {
        printf("\nPeserta ke-%d\n", i + 1);
        printf("Nama peserta: ");
        if (scanf(" %30[^\n]", daftar[i].nama) != 1) {
            return 1;
        }

        for (j = 0; j < m; j++) {
            do {
                printf("Nilai juri ke-%d (10-100): ", j + 1);
                if (scanf("%d", &nilaiInput) != 1) {
                    return 1;
                }
                if (nilaiInput < 10 || nilaiInput > 100) {
                    printf("Nilai harus berada di rentang 10 sampai 100.\n");
                }
            } while (nilaiInput < 10 || nilaiInput > 100);
            daftar[i].nilai[j] = nilaiInput;
        }

        daftar[i].nilaiAkhir = HitungNilaiAkhir(daftar[i].nilai, m, &daftar[i].pakaiSemua);
    }

    UrutMenurun(daftar, n);
    CetakPeringkat(daftar, n);

    printf("\nPenentuan Pemenang\n");
    if (n > 3) {
        printf("Pemenang 1: %s (Nilai: %.2f)\n", daftar[0].nama, daftar[0].nilaiAkhir);
        printf("Pemenang 2: %s (Nilai: %.2f)\n", daftar[1].nama, daftar[1].nilaiAkhir);
    } else {
        printf("Pemenang Terbaik: %s (Nilai: %.2f)\n", daftar[0].nama, daftar[0].nilaiAkhir);
    }

    return 0;
}
