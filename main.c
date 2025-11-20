#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char plat[20];
    char jenis[20];
    int tahun;
} Kendaraan;

void tambahData();
void lihatData();
void ubahData();
void hapusData();

int main() {
    int menu;

    do {
        printf("\n****** DATA KENDARAAN ******\n");
        printf("[1] Tambah Data Kendaraan\n");
        printf("[2] Lihat Data Kendaraan\n");
        printf("[3] Ubah Data Kendaraan\n");
        printf("[4] Hapus Data Kendaraan\n");
        printf("[5] Keluar Program\n");
        printf("Pilih Menu : ");
        scanf("%d", &menu);

        switch(menu) {
            case 1: tambahData(); break;
            case 2: lihatData(); break;
            case 3: ubahData(); break;
            case 4: hapusData(); break;
            case 5: printf("Program selesai.\n"); break;
            default: printf("Menu tidak valid!\n");
        }
    } while (menu != 5);

    return 0;
}

// 1. Menambahkan data kendaraannya //
void tambahData() {
    FILE *fp;
    Kendaraan k;

    fp = fopen("Kendaraan.dat", "ab");

    printf("\n*** Tambah Data Kendaraan ***\n");

    printf("\nID Kendaraan  : ");
    scanf("%d", &k.id);

    while (k.id != 9999) {
        printf("Nomor Plat    : ");
        scanf(" %[^\n]", k.plat);

        printf("Jenis Kendaraan : ");
        scanf(" %[^\n]", k.jenis);

        printf("Tahun Produksi : ");
        scanf("%d", &k.tahun);

        fwrite(&k, sizeof(k), 1, fp);

        printf("\nID Kendaraan  : ");
        scanf("%d", &k.id);
    }

    fclose(fp);
}

// 2. melihat data kendaraannya //
void lihatData() {
    FILE *fp;
    Kendaraan k;

    fp = fopen("Kendaraan.dat", "rb");

    printf("\n*** Lihat Data Kendaraan ***\n\n");

    while (fread(&k, sizeof(k), 1, fp) == 1) {
        printf("ID Kendaraan : %d\n", k.id);
        printf("Nomor Plat   : %s\n", k.plat);
        printf("Jenis        : %s\n", k.jenis);
        printf("Tahun        : %d\n\n", k.tahun);
    }

    fclose(fp);
}

// 3. ngubah nomor plat //
void ubahData() {
    FILE *fp, *temp;
    Kendaraan k;
    int idCari;
    int found = 0;

    printf("\n*** Ubah Data Kendaraan ***\n");
    printf("ID Kendaraan : ");
    scanf("%d", &idCari);

    fp = fopen("Kendaraan.dat", "rb");
    temp = fopen("Temp.dat", "wb");

    while (fread(&k, sizeof(k), 1, fp) == 1) {
        if (k.id == idCari) {
            found = 1;
            printf("\nMasukkan nomor plat baru : ");
            scanf(" %[^\n]", k.plat);
            printf("Data Kendaraan berhasil diperbaharui!\n");
        }
        fwrite(&k, sizeof(k), 1, temp);
    }

    if (!found) {
        printf("\nData Kendaraan dengan ID %d tidak ditemukan!\n", idCari);
    }

    fclose(fp);
    fclose(temp);

    remove("Kendaraan.dat");
    rename("Temp.dat", "Kendaraan.dat");
}

/* ================================================================
   4. HAPUS DATA KENDARAAN
   ================================================================ */
void hapusData() {
    FILE *fp, *temp;
    Kendaraan k;
    int idHapus;
    int found = 0;

    printf("\n*** Hapus Data Kendaraan ***\n");
    printf("ID Kendaraan : ");
    scanf("%d", &idHapus);

    fp = fopen("Kendaraan.dat", "rb");
    temp = fopen("Temp.dat", "wb");

    while (fread(&k, sizeof(k), 1, fp) == 1) {
        if (k.id == idHapus) {
            found = 1;
            printf("Data berhasil dihapus!\n");
        } else {
            fwrite(&k, sizeof(k), 1, temp);
        }
    }

    if (!found) {
        printf("Data dengan ID %d tidak ditemukan!\n", idHapus);
    }

    fclose(fp);
    fclose(temp);

    remove("Kendaraan.dat");
    rename("Temp.dat", "Kendaraan.dat");
}
