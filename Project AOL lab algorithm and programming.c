#include <stdio.h>
#include <string.h>

#define MAX 5

// Prototype function
void tampilMataUang(char mataUang[][10], float kurs[]);
int cariMataUang(char mataUang[][10], char cari[]);
float konversi(float rupiah, float kurs);
void sortKurs(char mataUang[][10], float kurs[]);
void simpanKeFile(char mataUang[], float rupiah, float hasil);

int main() {
    char mataUang[MAX][10] = {"USD", "EUR", "JPY", "SGD", "AUD"};
    float kurs[MAX] = {15500, 16800, 110, 11500, 10200};

    int pilihan;
    float rupiah;
    char cari[10];

    do {
        printf("\n=== PROGRAM KONVERSI RUPIAH ===\n");
        printf("1. Tampilkan daftar mata uang\n");
        printf("2. Konversi Rupiah ke mata uang\n");
        printf("3. Urutkan kurs (terkecil ke terbesar)\n");
        printf("4. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
        case 1:
            tampilMataUang(mataUang, kurs);
            break;

        case 2:
            printf("Masukkan jumlah Rupiah: ");
            scanf("%f", &rupiah);

            printf("Masukkan kode mata uang (contoh: USD): ");
            scanf("%s", cari);

            int index = cariMataUang(mataUang, cari);

            if (index != -1) {
                float hasil = konversi(rupiah, kurs[index]);
                printf("Hasil konversi: %.2f %s\n", hasil, mataUang[index]);
                simpanKeFile(mataUang[index], rupiah, hasil);
            } else {
                printf("Mata uang tidak ditemukan!\n");
            }
            break;

        case 3:
            sortKurs(mataUang, kurs);
            printf("Data kurs berhasil diurutkan.\n");
            break;

        case 4:
            printf("Terima kasih telah menggunakan program.\n");
            break;

        default:
            printf("Pilihan tidak valid!\n");
        }

    } while (pilihan != 4);

    return 0;
}

// Menampilkan daftar mata uang
void tampilMataUang(char mataUang[][10], float kurs[]) {
    printf("\nDaftar Mata Uang:\n");
    for (int i = 0; i < MAX; i++) {
        printf("%d. %s - Rp %.2f\n", i + 1, mataUang[i], kurs[i]);
    }
}

// Mencari mata uang (Linear Search)
int cariMataUang(char mataUang[][10], char cari[]) {
    for (int i = 0; i < MAX; i++) {
        if (strcmp(mataUang[i], cari) == 0) {
            return i;
        }
    }
    return -1;
}

// Fungsi konversi
float konversi(float rupiah, float kurs) {
    return rupiah / kurs;
}

// Sorting kurs (Bubble Sort)
void sortKurs(char mataUang[][10], float kurs[]) {
    float tempKurs;
    char tempNama[10];

    for (int i = 0; i < MAX - 1; i++) {
        for (int j = 0; j < MAX - i - 1; j++) {
            if (kurs[j] > kurs[j + 1]) {
                tempKurs = kurs[j];
                kurs[j] = kurs[j + 1];
                kurs[j + 1] = tempKurs;

                strcpy(tempNama, mataUang[j]);
                strcpy(mataUang[j], mataUang[j + 1]);
                strcpy(mataUang[j + 1], tempNama);
            }
        }
    }
}

// Simpan hasil ke file
void simpanKeFile(char mataUang[], float rupiah, float hasil) {
    FILE *file = fopen("hasil_konversi.txt", "a");
    if (file != NULL) {
        fprintf(file, "Rp %.2f -> %.2f %s\n", rupiah, hasil, mataUang);
        fclose(file);
    }
}

