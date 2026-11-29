#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_DATA 100
#define FILE_DATA "data_penitipan.dat"
#define BIAYA_PER_HARI 20000

typedef struct {
    char nama[50];
    char jenis[30];
    int lamaTitip;
    char waktuTitip[30];
    char terakhirUpdate[30];
} Hewan;

Hewan daftarHewan[MAX_DATA];
int jumlahHewan = 0;

/* ---------- Utilitas ---------- */

void aktifkanWarnaANSI(void) {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | 0x0004);
    }
#endif
}

void bersihkanLayar(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void tekanEnter(void) {
    char s[8];
    printf("\nTekan ENTER untuk kembali...");
    fgets(s, sizeof(s), stdin);
}

void bacaTeks(const char *pesan, char *tujuan, int ukuran) {
    size_t panjang;
    printf("%s", pesan);
    if (fgets(tujuan, ukuran, stdin) != NULL) {
        panjang = strlen(tujuan);
        if (panjang > 0 && tujuan[panjang - 1] == '\n') {
            tujuan[panjang - 1] = '\0';
        } else {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
        }
    } else {
        tujuan[0] = '\0';
    }
}

int bacaAngka(const char *pesan, int minimum, int maksimum) {
    char baris[100];
    char *akhir;
    long nilai;

    while (1) {
        printf("%s", pesan);
        if (fgets(baris, sizeof(baris), stdin) == NULL) continue;
        nilai = strtol(baris, &akhir, 10);
        if (akhir == baris || (*akhir != '\n' && *akhir != '\0')) {
            printf("Input harus berupa angka.\n");
            continue;
        }
        if (nilai < minimum || nilai > maksimum) {
            printf("Masukkan angka antara %d sampai %d.\n", minimum, maksimum);
            continue;
        }
        return (int)nilai;
    }
}

void waktuSekarang(char *tujuan, int ukuran) {
    time_t sekarang = time(NULL);
    struct tm *info = localtime(&sekarang);
    if (info != NULL) {
        strftime(tujuan, ukuran, "%a %b %d %H:%M:%S %Y", info);
    } else {
        snprintf(tujuan, ukuran, "Waktu tidak tersedia");
    }
}

void ubahKeHurufKecil(char *s) {
    for (; *s; s++) *s = (char)tolower((unsigned char)*s);
}

/* ---------- Data penitipan ---------- */

void muatData(void) {
    FILE *file = fopen(FILE_DATA, "rb");
    if (file == NULL) return;
    jumlahHewan = (int)fread(daftarHewan, sizeof(Hewan), MAX_DATA, file);
    fclose(file);
}

void simpanData(void) {
    FILE *file = fopen(FILE_DATA, "wb");
    if (file == NULL) {
        printf("Peringatan: data tidak dapat disimpan ke file.\n");
        return;
    }
    fwrite(daftarHewan, sizeof(Hewan), (size_t)jumlahHewan, file);
    fclose(file);
}

int cariHewan(const char *nama) {
    int i;
    for (i = 0; i < jumlahHewan; i++) {
        if (strcmp(daftarHewan[i].nama, nama) == 0) return i;
    }
    return -1;
}

/* ---------- Rumah Pola ---------- */
void gambarRumah(FILE *out, int tinggi, char bahan) {
    int i, j;
    int lebar = 2 * tinggi - 1;

    /* Atap */
    for (i = 1; i <= tinggi; i++) {
        for (j = 0; j < tinggi - i; j++) fputc(' ', out);
        for (j = 0; j < 2 * i - 1; j++) fputc(bahan, out);
        fputc('\n', out);
    }
    /* Dinding: kiri di kolom 0, kanan di kolom (lebar - 1) */
    for (i = 0; i < tinggi; i++) {
        fputc(bahan, out);
        if (lebar > 1) {
            for (j = 0; j < lebar - 2; j++) fputc(' ', out);
            fputc(bahan, out);
        }
        fputc('\n', out);
    }
    /* Alas */
    for (j = 0; j < lebar; j++) fputc(bahan, out);
    fputc('\n', out);
}

void rumahPola(void) {
    int tinggi;
    char inputBahan[20], bahan, pilih[10];

    do {
        bersihkanLayar();
        printf("                 RUMAH POLA\n\n");
        tinggi = bacaAngka("Tentukan Tinggi     : ", 1, 30);

        do {
            bacaTeks("Masukan Bahan Rumah): ", inputBahan, sizeof(inputBahan));
            if (inputBahan[0] == '\0')
                printf("Bahan rumah tidak boleh kosong. Silakan coba lagi.\n");
        } while (inputBahan[0] == '\0');

        bahan = inputBahan[0];

        printf("\nHasil pola rumah:\n\n");
        gambarRumah(stdout, tinggi, bahan);

        printf("\nU: Ulang\nX: Kembali ke menu\n");
        bacaTeks("Pilihan: ", pilih, sizeof(pilih));
    } while (pilih[0] == 'U' || pilih[0] == 'u');
}

/* ---------- Gunting Batu Kertas ---------- */
static const char *NAMA_PILIHAN[3] = {"Batu", "Gunting", "Kertas"};
int tafsirPilihan(const char *masukan) {
    char s[30];
    strncpy(s, masukan, sizeof(s) - 1);
    s[sizeof(s) - 1] = '\0';
    ubahKeHurufKecil(s);

    if (strcmp(s, "1") == 0 || strcmp(s, "b") == 0 || strcmp(s, "batu") == 0)    return 0;
    if (strcmp(s, "2") == 0 || strcmp(s, "k") == 0 || strcmp(s, "kertas") == 0)  return 2;
    if (strcmp(s, "3") == 0 || strcmp(s, "g") == 0 || strcmp(s, "gunting") == 0) return 1;
    if (strcmp(s, "9") == 0 || strcmp(s, "x") == 0 || strcmp(s, "keluar") == 0)  return 9;
    return -1;
}

void guntingBatuKertas(void) {
    int pemain, komputer, hasil;
    int menang = 0, kalah = 0, seri = 0;
    char masukan[30];

    while (1) {
        bersihkanLayar();
        printf("=== BATU GUNTING KERTAS ===\n\n");
        printf("Skor -> Menang: %d | Kalah: %d | Seri: %d\n\n", menang, kalah, seri);
        printf("Pilih: 1/B = Batu, 2/K = Kertas, 3/G = Gunting, 9/X = Keluar\n");
        printf("(boleh juga ketik nama lengkapnya)\n\n");
        bacaTeks("Kamu mau pake apa? : ", masukan, sizeof(masukan));

        pemain = tafsirPilihan(masukan);
        if (pemain == 9) break;
        if (pemain == -1) {
            printf("Pilihan tidak dikenali.\n");
            tekanEnter();
            continue;
        }

        komputer = rand() % 3;
        hasil = (pemain - komputer + 3) % 3;

        printf("\nKamu memilih     : %s\n", NAMA_PILIHAN[pemain]);
        printf("Komputer memilih : %s\n\n", NAMA_PILIHAN[komputer]);

        if (hasil == 0) {
            printf("Hasil: SERI / SEIMBANG!\n");
            seri++;
        } else if (hasil == 2) {
            printf("Hasil: KAMU MENANG!\n");
            menang++;
        } else {
            printf("Hasil: KAMU KALAH!\n");
            kalah++;
        }
        tekanEnter();
    }

    printf("\nSkor akhir -> Menang: %d | Kalah: %d | Seri: %d\n", menang, kalah, seri);
    tekanEnter();
}

/* ---------- Bendera ---------- */

void bendera(void) {
    int tinggi, i, j, batasPutih;
    char pilih[10];
    do {
        bersihkanLayar();
        printf("================= BENDERA =================\n\n");
        tinggi = bacaAngka("Masukkan tinggi bendera: ", 1, 50);
        batasPutih = (tinggi + 1) / 2;
        printf("\n");
        for (i = 0; i < tinggi; i++) {
            if (i < batasPutih) printf("\033[31;41m");
            else printf("\033[37;47m");
            for (j = 0; j < 20; j++) printf("  ");
            printf("\033[0m\n");
        }
        printf("\nU: Ulang\nX: Exit\n");
        bacaTeks("Pilihan: ", pilih, sizeof(pilih));
    } while (pilih[0] == 'U' || pilih[0] == 'u');
}

/* ---------- Author ---------- */

void author(void) {
    bersihkanLayar();
    printf("================= THE AUTHOR ===================\n\n");
    printf("                         NAMA    : -\n");
    printf("                         NIM     : -\n\n");
    printf("                         NAMA    : -\n");
    printf("                         NIM     : -\n\n");
    printf("                         NAMA    : -\n");
    printf("                         NIM     : -\n\n");
    printf("                         NAMA    : -\n");
    printf("                         NIM     : -\n\n");
    printf("================= THE AUTHOR ===================\n");
    tekanEnter();
}

/* ---------- Penitipan Hewan ---------- */

void tambahData(void) {
    Hewan baru;
    bersihkanLayar();
    printf("=== TAMBAH DATA PENITIPAN HEWAN ===\n");
    printf("Biaya Penitipan Rp%d per hari\n", BIAYA_PER_HARI);
    if (jumlahHewan >= MAX_DATA) {
        printf("Kapasitas data sudah penuh.\n");
        tekanEnter();
        return;
    }
    bacaTeks("Masukkan nama hewan: ", baru.nama, sizeof(baru.nama));
    if (strlen(baru.nama) == 0) {
        printf("Nama hewan tidak boleh kosong.\n");
        tekanEnter();
        return;
    }
    bacaTeks("Masukkan jenis hewan: ", baru.jenis, sizeof(baru.jenis));
    if (strlen(baru.jenis) == 0) strcpy(baru.jenis, "Tidak diketahui");
    baru.lamaTitip = bacaAngka("Masukkan lama penitipan (hari): ", 1, 3650);
    waktuSekarang(baru.waktuTitip, sizeof(baru.waktuTitip));
    strcpy(baru.terakhirUpdate, baru.waktuTitip);
    daftarHewan[jumlahHewan++] = baru;
    simpanData();
    printf("\nData '%s' berhasil ditambahkan!\n", baru.nama);
    printf("Total biaya: Rp%ld\n", (long)baru.lamaTitip * BIAYA_PER_HARI);
    tekanEnter();
}

void lihatData(void) {
    int i;
    bersihkanLayar();
    printf("                         === DAFTAR HEWAN YANG DITITIPKAN ===\n");
    printf("+----+------------------+----------------+-----------------+---------------------------+---------------------------+\n");
    printf("| No | Nama Hewan       | Jenis Hewan    | Lama Titip (hr) | Waktu Titip               | Terakhir Update           |\n");
    printf("+----+------------------+----------------+-----------------+---------------------------+---------------------------+\n");
    if (jumlahHewan == 0) {
        printf("|                         Belum ada data penitipan hewan.                                               |\n");
    } else {
        for (i = 0; i < jumlahHewan; i++) {
            printf("| %-2d | %-16.16s | %-14.14s | %-15d | %-25.25s | %-25.25s |\n",
                   i + 1, daftarHewan[i].nama, daftarHewan[i].jenis,
                   daftarHewan[i].lamaTitip, daftarHewan[i].waktuTitip,
                   daftarHewan[i].terakhirUpdate);
        }
    }
    printf("+----+------------------+----------------+-----------------+---------------------------+---------------------------+\n");
    tekanEnter();
}

void ubahData(void) {
    char nama[50];
    int indeks, lamaBaru;
    bersihkanLayar();
    printf("=== UBAH DATA PENITIPAN ===\n");
    bacaTeks("Masukkan nama hewan yang ingin diubah: ", nama, sizeof(nama));
    indeks = cariHewan(nama);
    if (indeks == -1) {
        printf("Data '%s' tidak ditemukan.\n", nama);
    } else {
        printf("Lama penitipan sekarang: %d hari\n", daftarHewan[indeks].lamaTitip);
        lamaBaru = bacaAngka("Masukkan lama penitipan baru (hari): ", 1, 3650);
        daftarHewan[indeks].lamaTitip = lamaBaru;
        waktuSekarang(daftarHewan[indeks].terakhirUpdate,
                      sizeof(daftarHewan[indeks].terakhirUpdate));
        simpanData();
        printf("Data '%s' berhasil diperbarui!\n", daftarHewan[indeks].nama);
        printf("Biaya sekarang: Rp%ld\n", (long)lamaBaru * BIAYA_PER_HARI);
    }
    tekanEnter();
}

void hapusData(void) {
    char nama[50];
    int indeks, i;
    bersihkanLayar();
    printf("=== HAPUS DATA PENITIPAN ===\n");
    bacaTeks("Masukkan nama hewan yang ingin dihapus: ", nama, sizeof(nama));
    indeks = cariHewan(nama);
    if (indeks == -1) {
        printf("Data '%s' tidak ditemukan.\n", nama);
    } else {
        for (i = indeks; i < jumlahHewan - 1; i++) {
            daftarHewan[i] = daftarHewan[i + 1];
        }
        jumlahHewan--;
        simpanData();
        printf("Data '%s' berhasil dihapus!\n", nama);
    }
    tekanEnter();
}

void menuPenitipan(void) {
    int pilihan;
    do {
        bersihkanLayar();
        printf("=== SISTEM PENITIPAN HEWAN ===\n");
        printf("1. Tambah Data\n");
        printf("2. Lihat Data\n");
        printf("3. Ubah Data\n");
        printf("4. Hapus Data\n");
        printf("5. Kembali ke Menu Utama\n");
        pilihan = bacaAngka("Pilih menu: ", 1, 5);
        switch (pilihan) {
            case 1: tambahData(); break;
            case 2: lihatData(); break;
            case 3: ubahData(); break;
            case 4: hapusData(); break;
            case 5: break;
        }
    } while (pilihan != 5);
}

/* ---------- Main ---------- */

int main(void) {
    int pilihan;
    srand((unsigned int)time(NULL));
    aktifkanWarnaANSI();
    muatData();

    do {
        bersihkanLayar();
        printf("******************************************************\n");
        printf("*                     KELOMPOK                       *\n");
        printf("******************************************************\n");
        printf("Menu :\n");
        printf("1. Rumah Pola (wajib)\n");
        printf("2. Gunting Batu Kertas\n");
        printf("3. Bendera (wajib)\n");
        printf("4. Author (wajib)\n");
        printf("5. Exit (wajib)\n");
        printf("6. Penitipan Hewan\n");
        printf("******************************************************\n");
        pilihan = bacaAngka("Pilihan : ", 1, 6);

        switch (pilihan) {
            case 1: rumahPola(); break;
            case 2: guntingBatuKertas(); break;
            case 3: bendera(); break;
            case 4: author(); break;
            case 5:
                bersihkanLayar();
                printf("Terima kasih telah menggunakan program ini.\n");
                break;
            case 6: menuPenitipan(); break;
        }
    } while (pilihan != 5);

    return 0;
}