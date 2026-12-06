#include <stdio.h>

#define MAX_MHS 50
#define MAX_MK 20

typedef struct {
    char nama[31];
    int sks;
} MataKuliah;

typedef struct {
    char nama[31];
    double ip;
} Mahasiswa;

char KonversiMutu(double nilaiAkhir);
int BobotMutu(char mutu);
double BacaNilai(const char *label);
void UrutIPMenurun(Mahasiswa daftar[], int n);

char KonversiMutu(double nilaiAkhir)
{
    /* Batas huruf mutu mengikuti skala standar perkuliahan (80/70/56/45). */
    if (nilaiAkhir >= 80.0) {
        return 'A';
    } else if (nilaiAkhir >= 70.0) {
        return 'B';
    } else if (nilaiAkhir >= 56.0) {
        return 'C';
    } else if (nilaiAkhir >= 45.0) {
        return 'D';
    }
    return 'E';
}

int BobotMutu(char mutu)
{
    switch (mutu) {
        case 'A':
            return 4;
        case 'B':
            return 3;
        case 'C':
            return 2;
        case 'D':
            return 1;
        default:
            return 0;
    }
}

double BacaNilai(const char *label)
{
    double nilai;

    do {
        printf("  %s (0-100): ", label);
        if (scanf("%lf", &nilai) != 1) {
            return -1.0;
        }
        if (nilai < 0.0 || nilai > 100.0) {
            printf("  Nilai harus di rentang 0 sampai 100.\n");
        }
    } while (nilai < 0.0 || nilai > 100.0);

    return nilai;
}

void UrutIPMenurun(Mahasiswa daftar[], int n)
{
    int i, j, idxMaks;
    Mahasiswa tampung;

    for (i = 0; i < n - 1; i++) {
        idxMaks = i;
        for (j = i + 1; j < n; j++) {
            if (daftar[j].ip > daftar[idxMaks].ip) {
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

int main(void)
{
    MataKuliah mk[MAX_MK];
    Mahasiswa mhs[MAX_MHS];
    int n, m, a, b, c, i, j, totalSks, bobot, batas;
    double uts, uas, tugas, nilaiAkhir, totalBobotSks;
    char mutu;

    printf("Program Prestasi Mahasiswa (Indeks Prestasi)\n");

    do {
        printf("Masukkan jumlah mahasiswa (1-%d): ", MAX_MHS);
        if (scanf("%d", &n) != 1) {
            return 1;
        }
    } while (n < 1 || n > MAX_MHS);

    do {
        printf("Masukkan jumlah mata kuliah (1-%d): ", MAX_MK);
        if (scanf("%d", &m) != 1) {
            return 1;
        }
    } while (m < 1 || m > MAX_MK);

    do {
        printf("\nMasukkan bobot persentase (total harus 100%%):\n");
        printf("Persentase UTS (a): ");
        if (scanf("%d", &a) != 1) {
            return 1;
        }
        printf("Persentase UAS (b): ");
        if (scanf("%d", &b) != 1) {
            return 1;
        }
        printf("Persentase Tugas (c): ");
        if (scanf("%d", &c) != 1) {
            return 1;
        }
        if (a < 0 || b < 0 || c < 0 || a + b + c != 100) {
            printf("Jumlah a + b + c harus sama dengan 100 dan tidak negatif.\n");
        }
    } while (a < 0 || b < 0 || c < 0 || a + b + c != 100);

    totalSks = 0;
    printf("\nData Mata Kuliah:\n");
    for (j = 0; j < m; j++) {
        printf("Nama mata kuliah ke-%d: ", j + 1);
        if (scanf(" %30[^\n]", mk[j].nama) != 1) {
            return 1;
        }
        do {
            printf("Jumlah SKS %s (1-4): ", mk[j].nama);
            if (scanf("%d", &mk[j].sks) != 1) {
                return 1;
            }
        } while (mk[j].sks < 1 || mk[j].sks > 4);
        totalSks += mk[j].sks;
    }

    for (i = 0; i < n; i++) {
        printf("\nMahasiswa ke-%d\n", i + 1);
        printf("Nama mahasiswa: ");
        if (scanf(" %30[^\n]", mhs[i].nama) != 1) {
            return 1;
        }

        totalBobotSks = 0.0;
        for (j = 0; j < m; j++) {
            printf("Mata kuliah %s (%d SKS):\n", mk[j].nama, mk[j].sks);
            uts = BacaNilai("UTS");
            uas = BacaNilai("UAS");
            tugas = BacaNilai("Tugas");
            if (uts < 0.0 || uas < 0.0 || tugas < 0.0) {
                return 1;
            }

            nilaiAkhir = uts * (a / 100.0) + uas * (b / 100.0) + tugas * (c / 100.0);
            mutu = KonversiMutu(nilaiAkhir);
            bobot = BobotMutu(mutu);
            totalBobotSks += (double)(bobot * mk[j].sks);

            printf("  Nilai akhir: %.2f | Mutu: %c (Bobot %d)\n", nilaiAkhir, mutu, bobot);
        }

        mhs[i].ip = totalBobotSks / totalSks;
        printf("IP %s: %.2f\n", mhs[i].nama, mhs[i].ip);
    }

    UrutIPMenurun(mhs, n);

    printf("\nDaftar Prestasi Mahasiswa (Terurut Menurun)\n");
    printf("%-4s %-25s %s\n", "No", "Nama Mahasiswa", "IP");
    for (i = 0; i < n; i++) {
        printf("%-4d %-25s %.2f\n", i + 1, mhs[i].nama, mhs[i].ip);
    }

    batas = n < 3 ? n : 3;
    printf("\n%d Mahasiswa dengan IP Tertinggi:\n", batas);
    for (i = 0; i < batas; i++) {
        printf("%d. %s (IP: %.2f)\n", i + 1, mhs[i].nama, mhs[i].ip);
    }

    return 0;
}
