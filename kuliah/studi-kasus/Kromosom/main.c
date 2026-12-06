#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PANJANG 10
#define NILAI_MAKS 10

typedef struct {
  double gen[PANJANG];
  int panjang;
} Kromosom;

void IsiAcak(Kromosom *k, int panjang);
void TukarGen(Kromosom *k1, Kromosom *k2);
double Pangkat(int basis, int eksponen);
void HitungKromosom3(Kromosom k1, Kromosom k2, Kromosom *k3);
void CetakKromosom(const char *nama, Kromosom k);
void CetakRingkasanK3(Kromosom k1, Kromosom k2, Kromosom k3);

void IsiAcak(Kromosom *k, int panjang) {
  int i;

  k->panjang = panjang;
  for (i = 0; i < k->panjang; i++) {
    k->gen[i] = (double)(rand() % NILAI_MAKS + 1);
  }
}

void TukarGen(Kromosom *k1, Kromosom *k2) {
  int i;
  double tampung;

  for (i = 0; i < k1->panjang; i++) {
    if (k1->gen[i] > k2->gen[i]) {
      tampung = k1->gen[i];
      k1->gen[i] = k2->gen[i];
      k2->gen[i] = tampung;
    }
  }
}

double Pangkat(int basis, int eksponen) {
  double hasil;
  int i;

  hasil = 1.0;
  for (i = 0; i < eksponen; i++) {
    hasil *= (double)basis;
  }
  return hasil;
}

void HitungKromosom3(Kromosom k1, Kromosom k2, Kromosom *k3) {
  int i;

  k3->panjang = k1.panjang;
  for (i = 0; i < k1.panjang; i++) {
    k3->gen[i] = Pangkat((int)k1.gen[i], (int)k2.gen[i]) + 1.0;
  }
}

void CetakKromosom(const char *nama, Kromosom k) {
  int i;

  printf("%-12s: [", nama);
  for (i = 0; i < k.panjang; i++) {
    printf("%2.0f", k.gen[i]);
    if (i < k.panjang - 1) {
      printf(", ");
    }
  }
  printf("]\n");
}

void CetakRingkasanK3(Kromosom k1, Kromosom k2, Kromosom k3) {
  int i;

  printf("\nHasil Kromosom-3 (x = y^n + 1):\n");
  printf("%-4s %-6s %-6s %s\n", "Sel", "K1(y)", "K2(n)", "K3(x)");
  for (i = 0; i < k3.panjang; i++) {
    printf("%-4d %-6.0f %-6.0f %.0f\n", i + 1, k1.gen[i], k2.gen[i], k3.gen[i]);
  }
}

int main(void) {
  Kromosom k1, k2, k3;

  srand((unsigned int)time(NULL));

  IsiAcak(&k1, PANJANG);
  IsiAcak(&k2, PANJANG);

  printf("Program Pertukaran Gen Kromosom\n");
  printf("\nSebelum pertukaran:\n");
  CetakKromosom("Kromosom-1", k1);
  CetakKromosom("Kromosom-2", k2);

  TukarGen(&k1, &k2);

  printf("\nSesudah pertukaran (Kromosom-1 <= Kromosom-2):\n");
  CetakKromosom("Kromosom-1", k1);
  CetakKromosom("Kromosom-2", k2);

  HitungKromosom3(k1, k2, &k3);
  CetakRingkasanK3(k1, k2, k3);

  return 0;
}
