#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA 50

typedef struct {
    int uts;
    int tugas;
    int uas;
    char kelas[10];
    int jarak;
} DataNilai;

int BacaNilaiRentang(const char *label);
int HitungJarak(DataNilai baru, DataNilai lama);
void UrutJarakMenaik(DataNilai data[], int n);
void TentukanKelas(const DataNilai data[], int k, char hasil[]);

int BacaNilaiRentang(const char *label)
{
    int nilai;

    do {
        printf("%s (10-100): ", label);
        if (scanf("%d", &nilai) != 1) {
            return -1;
        }
        if (nilai < 10 || nilai > 100) {
            printf("Nilai harus berada di rentang 10 sampai 100.\n");
        }
    } while (nilai < 10 || nilai > 100);

    return nilai;
}

int HitungJarak(DataNilai baru, DataNilai lama)
{
    /* Nilai mutlak dipakai agar selisih negatif tidak dianggap jarak lebih kecil. */
    return abs(baru.uts - lama.uts)
         + abs(baru.tugas - lama.tugas)
         + abs(baru.uas - lama.uas);
}

void UrutJarakMenaik(DataNilai data[], int n)
{
    int i, j, idxMin;
    DataNilai tampung;

    for (i = 0; i < n - 1; i++) {
        idxMin = i;
        for (j = i + 1; j < n; j++) {
            if (data[j].jarak < data[idxMin].jarak) {
                idxMin = j;
            }
        }
        if (idxMin != i) {
            tampung = data[i];
            data[i] = data[idxMin];
            data[idxMin] = tampung;
        }
    }
}

void TentukanKelas(const DataNilai data[], int k, char hasil[])
{
    int i, hitungBaik, hitungCukup, hitungBuruk, maks;

    hitungBaik = 0;
    hitungCukup = 0;
    hitungBuruk = 0;

    for (i = 0; i < k; i++) {
        if (strcmp(data[i].kelas, "Baik") == 0) {
            hitungBaik++;
        } else if (strcmp(data[i].kelas, "Cukup") == 0) {
            hitungCukup++;
        } else if (strcmp(data[i].kelas, "Buruk") == 0) {
            hitungBuruk++;
        }
    }

    maks = hitungBaik;
    if (hitungCukup > maks) {
        maks = hitungCukup;
    }
    if (hitungBuruk > maks) {
        maks = hitungBuruk;
    }

    /* Jika seri, pilih kelas seri yang muncul paling awal sebagai tetangga terdekat. */
    for (i = 0; i < k; i++) {
        if (strcmp(data[i].kelas, "Baik") == 0 && hitungBaik == maks) {
            strcpy(hasil, "Baik");
            return;
        }
        if (strcmp(data[i].kelas, "Cukup") == 0 && hitungCukup == maks) {
            strcpy(hasil, "Cukup");
            return;
        }
        if (strcmp(data[i].kelas, "Buruk") == 0 && hitungBuruk == maks) {
            strcpy(hasil, "Buruk");
            return;
        }
    }
}

int main(void)
{
    DataNilai data[MAX_DATA];
    DataNilai dataBaru;
    int n, k, i, pilihKelas;
    char prediksi[10];

    printf("Program Prediksi Kelas Data (KNN)\n");

    do {
        printf("Masukkan jumlah data latih (1-%d): ", MAX_DATA);
        if (scanf("%d", &n) != 1) {
            return 1;
        }
    } while (n < 1 || n > MAX_DATA);

    for (i = 0; i < n; i++) {
        printf("\nData latih ke-%d\n", i + 1);
        data[i].uts = BacaNilaiRentang("Nilai UTS");
        data[i].tugas = BacaNilaiRentang("Nilai Tugas");
        data[i].uas = BacaNilaiRentang("Nilai UAS");
        if (data[i].uts < 0 || data[i].tugas < 0 || data[i].uas < 0) {
            return 1;
        }

        do {
            printf("Kelas data (1=Baik, 2=Cukup, 3=Buruk): ");
            if (scanf("%d", &pilihKelas) != 1) {
                return 1;
            }
        } while (pilihKelas < 1 || pilihKelas > 3);

        if (pilihKelas == 1) {
            strcpy(data[i].kelas, "Baik");
        } else if (pilihKelas == 2) {
            strcpy(data[i].kelas, "Cukup");
        } else {
            strcpy(data[i].kelas, "Buruk");
        }
        data[i].jarak = 0;
    }

    printf("\nMasukkan data nilai baru:\n");
    dataBaru.uts = BacaNilaiRentang("Nilai UTS baru");
    dataBaru.tugas = BacaNilaiRentang("Nilai Tugas baru");
    dataBaru.uas = BacaNilaiRentang("Nilai UAS baru");
    if (dataBaru.uts < 0 || dataBaru.tugas < 0 || dataBaru.uas < 0) {
        return 1;
    }

    do {
        printf("Masukkan nilai K tetangga terdekat (1-%d): ", n);
        if (scanf("%d", &k) != 1) {
            return 1;
        }
    } while (k < 1 || k > n);

    for (i = 0; i < n; i++) {
        data[i].jarak = HitungJarak(dataBaru, data[i]);
    }

    UrutJarakMenaik(data, n);
    TentukanKelas(data, k, prediksi);

    printf("\n%d Tetangga Terdekat\n", k);
    printf("%-4s %-6s %-6s %-6s %-8s %s\n", "No", "UTS", "Tugas", "UAS", "Kelas", "Jarak");
    for (i = 0; i < k; i++) {
        printf("%-4d %-6d %-6d %-6d %-8s %d\n",
               i + 1, data[i].uts, data[i].tugas, data[i].uas, data[i].kelas, data[i].jarak);
    }

    printf("\nPrediksi kelas data baru: %s\n", prediksi);

    return 0;
}
