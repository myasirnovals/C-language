#include <stdio.h>

#define JUMLAH_PECAHAN 5
#define SALDO_AWAL_PECAHAN 1000000L

typedef struct {
    long nominal;
    int lembar;
} Pecahan;

void InisialisasiATM(Pecahan atm[]);
long TotalSaldoATM(const Pecahan atm[]);
void CetakSaldoATM(const Pecahan atm[]);
int TarikTunai(Pecahan atm[], long jumlah, int keluar[]);

void InisialisasiATM(Pecahan atm[])
{
    long daftarNominal[JUMLAH_PECAHAN] = {100000L, 50000L, 20000L, 10000L, 5000L};
    int i;

    for (i = 0; i < JUMLAH_PECAHAN; i++) {
        atm[i].nominal = daftarNominal[i];
        atm[i].lembar = (int)(SALDO_AWAL_PECAHAN / daftarNominal[i]);
    }
}

long TotalSaldoATM(const Pecahan atm[])
{
    long total;
    int i;

    total = 0;
    for (i = 0; i < JUMLAH_PECAHAN; i++) {
        total += atm[i].nominal * atm[i].lembar;
    }
    return total;
}

void CetakSaldoATM(const Pecahan atm[])
{
    int i;
    long subtotal;

    printf("\nSaldo Akhir Mesin ATM\n");
    printf("%-12s %-10s %s\n", "Pecahan", "Lembar", "Subtotal");
    for (i = 0; i < JUMLAH_PECAHAN; i++) {
        subtotal = atm[i].nominal * atm[i].lembar;
        printf("Rp %-9ld %-10d Rp %ld\n", atm[i].nominal, atm[i].lembar, subtotal);
    }
    printf("Total Saldo ATM: Rp %ld\n", TotalSaldoATM(atm));
}

int TarikTunai(Pecahan atm[], long jumlah, int keluar[])
{
    long sisa;
    int i, butuh, pakai;

    if (jumlah <= 0 || jumlah % 5000L != 0 || jumlah > TotalSaldoATM(atm)) {
        return 0;
    }

    /* Hitung rincian pecahan terlebih dahulu sebelum mengubah stok lembar ATM. */
    sisa = jumlah;
    for (i = 0; i < JUMLAH_PECAHAN; i++) {
        butuh = (int)(sisa / atm[i].nominal);
        pakai = butuh < atm[i].lembar ? butuh : atm[i].lembar;
        keluar[i] = pakai;
        sisa -= (long)pakai * atm[i].nominal;
    }

    if (sisa != 0) {
        return 0;
    }

    for (i = 0; i < JUMLAH_PECAHAN; i++) {
        atm[i].lembar -= keluar[i];
    }
    return 1;
}

int main(void)
{
    Pecahan atm[JUMLAH_PECAHAN];
    int keluar[JUMLAH_PECAHAN];
    int menu, i;
    long jumlah;

    InisialisasiATM(atm);
    printf("Program ATM Sederhana\n");
    CetakSaldoATM(atm);

    while (1) {
        printf("\nMenu ATM:\n");
        printf("1. Tarik tunai\n");
        printf("2. Cek saldo ATM\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");
        if (scanf("%d", &menu) != 1) {
            break;
        }

        if (menu == 0) {
            printf("Terima kasih.\n");
            break;
        } else if (menu == 1) {
            printf("Masukkan jumlah penarikan (kelipatan 5000): ");
            if (scanf("%ld", &jumlah) != 1) {
                break;
            }

            if (jumlah <= 0 || jumlah % 5000L != 0) {
                printf("Penarikan gagal: nominal harus positif dan kelipatan 5000.\n");
            } else if (jumlah > TotalSaldoATM(atm)) {
                printf("Penarikan gagal: saldo ATM tidak mencukupi.\n");
            } else if (!TarikTunai(atm, jumlah, keluar)) {
                printf("Penarikan gagal: kombinasi pecahan di ATM tidak mencukupi.\n");
            } else {
                printf("\nPenarikan Rp %ld berhasil. Rincian uang keluar:\n", jumlah);
                for (i = 0; i < JUMLAH_PECAHAN; i++) {
                    if (keluar[i] > 0) {
                        printf("Pecahan Rp %-7ld : %d lembar\n", atm[i].nominal, keluar[i]);
                    }
                }
                CetakSaldoATM(atm);
            }
        } else if (menu == 2) {
            CetakSaldoATM(atm);
        } else {
            printf("Menu tidak valid.\n");
        }
    }

    return 0;
}
