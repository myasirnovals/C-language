#include <stdio.h>
#include <math.h>

#define MAX_TITIK 50
#define MAX_KELOMPOK 10

typedef struct {
    double x;
    double y;
    int kelompok;
} Titik;

double HitungJarak(Titik a, Titik b);
void KelompokkanTitik(Titik data[], int n, const Titik pusat[], int k);
void CetakHasilKelompok(const Titik data[], int n, const Titik pusat[], int k);

double HitungJarak(Titik a, Titik b)
{
    double dx, dy;

    dx = b.x - a.x;
    dy = b.y - a.y;
    return sqrt(dy * dy + dx * dx);
}

void KelompokkanTitik(Titik data[], int n, const Titik pusat[], int k)
{
    int i, j, idxTerdekat;
    double jarakMin, jarak;

    for (i = 0; i < n; i++) {
        idxTerdekat = 0;
        jarakMin = HitungJarak(data[i], pusat[0]);
        for (j = 1; j < k; j++) {
            jarak = HitungJarak(data[i], pusat[j]);
            if (jarak < jarakMin) {
                jarakMin = jarak;
                idxTerdekat = j;
            }
        }
        data[i].kelompok = idxTerdekat + 1;
    }
}

void CetakHasilKelompok(const Titik data[], int n, const Titik pusat[], int k)
{
    int i, g, adaAnggota;
    double jarak;

    printf("\nHasil Pengelompokkan Titik\n");
    printf("%-6s %-16s %-10s %s\n", "Titik", "Koordinat", "Kelompok", "Jarak ke Pusat");
    for (i = 0; i < n; i++) {
        jarak = HitungJarak(data[i], pusat[data[i].kelompok - 1]);
        printf("T%-5d (%.2f, %.2f)   K%-9d %.2f\n",
               i + 1, data[i].x, data[i].y, data[i].kelompok, jarak);
    }

    printf("\nDaftar Anggota per Kelompok\n");
    for (g = 1; g <= k; g++) {
        printf("Kelompok %d [Pusat (%.2f, %.2f)]: ", g, pusat[g - 1].x, pusat[g - 1].y);
        adaAnggota = 0;
        for (i = 0; i < n; i++) {
            if (data[i].kelompok == g) {
                if (adaAnggota) {
                    printf(", ");
                }
                printf("T%d(%.2f, %.2f)", i + 1, data[i].x, data[i].y);
                adaAnggota = 1;
            }
        }
        if (!adaAnggota) {
            printf("(kosong)");
        }
        printf("\n");
    }
}

int main(void)
{
    Titik data[MAX_TITIK];
    Titik pusat[MAX_KELOMPOK];
    int n, k, maksK, i;

    printf("Program Pengelompokkan Otomatis\n");

    do {
        printf("Masukkan jumlah titik (2-%d): ", MAX_TITIK);
        if (scanf("%d", &n) != 1) {
            return 1;
        }
    } while (n < 2 || n > MAX_TITIK);

    for (i = 0; i < n; i++) {
        printf("Titik ke-%d (x y): ", i + 1);
        if (scanf("%lf %lf", &data[i].x, &data[i].y) != 2) {
            return 1;
        }
        data[i].kelompok = 0;
    }

    if (n <= 5) {
        k = 2;
        printf("\nJumlah titik <= 5, banyaknya kelompok K ditetapkan otomatis menjadi 2.\n");
    } else {
        maksK = n < MAX_KELOMPOK ? n : MAX_KELOMPOK;
        do {
            printf("Masukkan jumlah kelompok K (2-%d): ", maksK);
            if (scanf("%d", &k) != 1) {
                return 1;
            }
        } while (k < 2 || k > maksK);
    }

    printf("\nMasukkan koordinat %d titik pusat kelompok:\n", k);
    for (i = 0; i < k; i++) {
        printf("Pusat kelompok ke-%d (x y): ", i + 1);
        if (scanf("%lf %lf", &pusat[i].x, &pusat[i].y) != 2) {
            return 1;
        }
        pusat[i].kelompok = i + 1;
    }

    KelompokkanTitik(data, n, pusat, k);
    CetakHasilKelompok(data, n, pusat, k);

    return 0;
}
