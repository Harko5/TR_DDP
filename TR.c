#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdarg.h>

#include <windows.h>
#include <conio.h>

#define MAX_DATA 100
#define FILE_DATA "data_penitipan.dat"
#define BIAYA_PER_HARI 20000
#define MAKS_PERCOBAAN 3
#define LBR 54            /* lebar kotak menu */

/* ---------- Warna (ANSI 256 warna) ---------- */
#define BGC(n) "\033[48;5;" #n "m"
#define FGC(n) "\033[38;5;" #n "m"

/*
 * Setiap menu punya tema: warna latar (bg) + pasangan warna teks yang
 * sudah dipilih kontras terhadap latar tersebut.
 */
typedef struct {
    const char *bg;     /* latar                       */
    const char *teks;   /* teks biasa                  */
    const char *judul;  /* bingkai / judul             */
    const char *aksen;  /* nomor menu, label, sorotan  */
    const char *ok;     /* pesan berhasil              */
    const char *err;    /* pesan gagal / peringatan    */
    const char *redup;  /* teks petunjuk               */
} Tema;

#define BUAT_TEMA(b, tk, jd, ak, ok, er, rd) \
    { BGC(b), BGC(b) FGC(tk), BGC(b) FGC(jd), BGC(b) FGC(ak), \
      BGC(b) FGC(ok), BGC(b) FGC(er), BGC(b) FGC(rd) }

/*                                  bg  teks judul aksen ok  err redup */
static const Tema TEMA_SPLASH     = BUAT_TEMA(17, 231,  51, 226, 120, 210, 250); /* biru tua   */
static const Tema TEMA_LOGIN      = BUAT_TEMA(54, 231, 159, 226, 120, 217, 252); /* ungu tua   */
static const Tema TEMA_MENU       = BUAT_TEMA(24, 231, 159, 226, 157, 217, 252); /* biru baja  */
static const Tema TEMA_RUMAH      = BUAT_TEMA(235,252,  87, 226, 120, 210, 245); /* abu gelap  */
static const Tema TEMA_GBK        = BUAT_TEMA(53, 231, 219, 226, 120, 210, 250); /* plum       */
static const Tema TEMA_BENDERA    = BUAT_TEMA(17, 231,  51, 226, 120, 210, 250); /* biru tua   */
static const Tema TEMA_AUTHOR     = BUAT_TEMA(23, 231, 159, 226, 157, 217, 252); /* teal       */
static const Tema TEMA_PENITIPAN  = BUAT_TEMA(22, 231, 195, 226, 157, 217, 250); /* hijau tua  */
static const Tema TEMA_TABEL      = BUAT_TEMA(17, 231,  51, 226, 120, 210, 250); /* biru tua   */
static const Tema TEMA_UBAH       = BUAT_TEMA(58, 231, 230, 159, 157, 217, 252); /* zaitun     */
static const Tema TEMA_HAPUS      = BUAT_TEMA(52, 231, 217, 226, 157, 209, 252); /* merah tua  */

const Tema *T = &TEMA_MENU;   /* tema yang sedang aktif */
int g_margin = 0;             /* margin kiri agar blok tampil di tengah */

typedef struct {
    char nama[50];
    char jenis[30];
    int lamaTitip;
    char waktuTitip[30];
    char terakhirUpdate[30];
} Hewan;

typedef struct {
    const char *username;
    const char *password;
} Akun;

/* Daftar akun yang boleh login (ubah sesuai keinginan) */
static const Akun DAFTAR_AKUN[] = {
    {"admin",    "admin123"}
};
#define JUMLAH_AKUN ((int)(sizeof(DAFTAR_AKUN) / sizeof(DAFTAR_AKUN[0])))

Hewan daftarHewan[MAX_DATA];
int jumlahHewan = 0;
char penggunaAktif[50] = "";

/* ---------- Utilitas dasar ---------- */

void aktifkanWarnaANSI(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | 0x0004);
    }
}

void jeda(int ms) {
    Sleep((DWORD)ms);
}

void ukuranTerminal(int *kolom, int *baris) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    *kolom = 120;
    *baris = 30;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        *kolom = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        *baris = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
}

/*
 * Mulai layar baru: pasang tema (warna latar memenuhi seluruh layar),
 * lalu hitung margin supaya blok berukuran lebarBlok x tinggiBlok
 * berada di tengah layar.
 */
void layar(const Tema *tema, int tinggiBlok, int lebarBlok) {
    int kolom, baris, atas, i;
    T = tema;
    ukuranTerminal(&kolom, &baris);
    g_margin = (kolom - lebarBlok) / 2;
    if (g_margin < 0) g_margin = 0;
    atas = (baris - tinggiBlok) / 2;
    if (atas < 0) atas = 0;
    printf("%s\033[2J\033[H", T->teks);
    for (i = 0; i < atas; i++) printf("\n");
    fflush(stdout);
}

/* Cetak satu baris dengan margin tengah; warna teks dikembalikan di akhir */
void baris(const char *fmt, ...) {
    va_list ap;
    printf("%*s", g_margin, "");
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("%s\n", T->teks);
}

void barisKosong(void) {
    printf("\n");
}

/* Teks rata tengah di dalam blok selebar 'lebar' */
void barisTengah(int lebar, const char *warna, const char *teks) {
    int kiri = (lebar - (int)strlen(teks)) / 2;
    if (kiri < 0) kiri = 0;
    printf("%*s%s%s%s\n", g_margin + kiri, "", warna, teks, T->teks);
}

/* ---------- Kotak bergaya bintang (seperti menu kelompok) ---------- */

void garisKotak(void) {
    int i;
    printf("%*s%s", g_margin, "", T->judul);
    for (i = 0; i < LBR; i++) putchar('*');
    printf("%s\n", T->teks);
}

/* Satu baris isi kotak: dua segmen berwarna, rata kiri atau tengah */
void isiKotak(const char *w1, const char *s1, const char *w2, const char *s2, int tengah) {
    int isi = LBR - 2;
    int len = (int)(strlen(s1) + strlen(s2));
    int kiri = tengah ? (isi - len) / 2 : 1;
    int kanan;
    if (kiri < 0) kiri = 0;
    kanan = isi - len - kiri;
    if (kanan < 0) kanan = 0;
    printf("%*s%s*%s%*s%s%s%s%*s%s*%s\n",
           g_margin, "", T->judul, w1, kiri, "", s1, w2, s2,
           kanan, "", T->judul, T->teks);
}

void kotakJudul(const char *judul) {
    garisKotak();
    isiKotak(T->aksen, judul, T->aksen, "", 1);
    garisKotak();
}

/* ---------- Input ---------- */

void cetakLabel(const char *label) {
    printf("%*s%s%s%s", g_margin, "", T->aksen, label, T->teks);
    fflush(stdout);
}

void tekanEnter(void) {
    char s[8];
    printf("\n%*s%sTekan ENTER untuk kembali...%s", g_margin, "", T->redup, T->teks);
    fflush(stdout);
    fgets(s, sizeof(s), stdin);
}

void bacaTeks(const char *label, char *tujuan, int ukuran) {
    size_t panjang;
    cetakLabel(label);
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

int bacaAngka(const char *label, int minimum, int maksimum) {
    char baris_in[100];
    char *akhir;
    long nilai;

    while (1) {
        cetakLabel(label);
        if (fgets(baris_in, sizeof(baris_in), stdin) == NULL) continue;
        nilai = strtol(baris_in, &akhir, 10);
        if (akhir == baris_in || (*akhir != '\n' && *akhir != '\0')) {
            baris("%sInput harus berupa angka.", T->err);
            continue;
        }
        if (nilai < minimum || nilai > maksimum) {
            baris("%sMasukkan angka antara %d sampai %d.", T->err, minimum, maksimum);
            continue;
        }
        return (int)nilai;
    }
}

/* Baca password dengan tampilan '*' (Windows: _getch) */
void bacaPassword(const char *label, char *tujuan, int ukuran) {
    int i = 0;
    int c;
    cetakLabel(label);

    while (1) {
        c = _getch();
        if (c == '\r' || c == '\n') break;
        if (c == '\b') {
            if (i > 0) { i--; printf("\b \b"); }
        } else if (isprint(c) && i < ukuran - 1) {
            tujuan[i++] = (char)c;
            putchar('*');
        }
        fflush(stdout);
    }
    tujuan[i] = '\0';
    printf("\n");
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

/* ---------- Animasi ---------- */

void efekKetik(const char *teks, int ms) {
    for (; *teks; teks++) {
        putchar(*teks);
        fflush(stdout);
        jeda(ms);
    }
}

/* Teks diketik huruf demi huruf, rata tengah dalam blok selebar 'lebar' */
void efekKetikTengah(int lebar, const char *warna, const char *teks, int ms) {
    int kiri = (lebar - (int)strlen(teks)) / 2;
    if (kiri < 0) kiri = 0;
    printf("%*s%s", g_margin + kiri, "", warna);
    efekKetik(teks, ms);
    printf("%s\n", T->teks);
}

void animasiSpinner(const char *label, const char *warna, int putaran) {
    const char frame[4] = {'|', '/', '-', '\\'};
    int i;
    for (i = 0; i < putaran; i++) {
        printf("\r%*s%s%c %s...%s", g_margin, "", warna, frame[i % 4], label, T->teks);
        fflush(stdout);
        jeda(100);
    }
    printf("\r\033[2K");
    fflush(stdout);
}

void barLoading(const char *label, const char *warna) {
    const int panjang = 30;
    int i, j;
    for (i = 0; i <= panjang; i++) {
        printf("\r%*s%s%s [", g_margin, "", warna, label);
        for (j = 0; j < panjang; j++) putchar(j < i ? '#' : '-');
        printf("] %3d%%%s", i * 100 / panjang, T->teks);
        fflush(stdout);
        jeda(45);
    }
    printf("\n");
}

void splashScreen(void) {
    const int warna[5] = {203, 221, 120, 87, 213};
    const char *banner[5] = {
        " _  _______ _     ___  __  __ ____   ___  _  __  _____ ",
        "| |/ / ____| |   / _ \\|  \\/  |  _ \\ / _ \\| |/ / |___ / ",
        "| ' /|  _| | |  | | | | |\\/| | |_) | | | | ' /    |_ \\ ",
        "| . \\| |___| |__| |_| | |  | |  __/| |_| | . \\   ___) |",
        "|_|\\_\\_____|_____\\___/|_|  |_|_|    \\___/|_|\\_\\ |____/ "
    };
    int i;

    layar(&TEMA_SPLASH, 11, 55);
    for (i = 0; i < 5; i++) {
        printf("%*s\033[48;5;17m\033[38;5;%dm%s%s\n", g_margin, "", warna[i], banner[i], T->teks);
        fflush(stdout);
        jeda(150);
    }
    barisKosong();
    efekKetikTengah(55, T->aksen, "Selamat datang di Program Kelompok 3", 35);
    barisKosong();
    barLoading("Memuat program", T->ok);
    jeda(400);
}

void animasiLoginSukses(const char *user) {
    char pesan[100];
    snprintf(pesan, sizeof(pesan), "Login berhasil! Selamat datang, %s", user);
    barisKosong();
    animasiSpinner("Memverifikasi akun", T->aksen, 12);
    efekKetikTengah(LBR, T->ok, pesan, 30);
    barisKosong();
    barLoading("Masuk ke menu", T->judul);
    jeda(300);
}

void animasiLoginGagal(int sisa) {
    int i;
    char pesan[100];
    barisKosong();
    animasiSpinner("Memverifikasi akun", T->aksen, 12);
    for (i = 0; i < 3; i++) {
        printf("\r%*s%s[X] Username atau password salah!%s", g_margin, "", T->err, T->teks);
        fflush(stdout);
        jeda(250);
        printf("\r\033[2K");
        fflush(stdout);
        jeda(150);
    }
    snprintf(pesan, sizeof(pesan), "[X] Username atau password salah! (Sisa percobaan: %d)", sisa);
    baris("%s%s", T->err, pesan);
    jeda(1200);
}

/* Bersihkan layar & kembalikan warna terminal ke bawaan saat program selesai */
void keluarBersih(void) {
    printf("\033[0m\033[2J\033[H");
    fflush(stdout);
}

/* ---------- Login ---------- */

int cekAkun(const char *user, const char *pass) {
    int i;
    for (i = 0; i < JUMLAH_AKUN; i++) {
        if (strcmp(DAFTAR_AKUN[i].username, user) == 0 &&
            strcmp(DAFTAR_AKUN[i].password, pass) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Return 1 jika berhasil login, 0 jika gagal setelah semua percobaan */
int login(void) {
    char user[50], pass[50], info[60];
    int percobaan;

    for (percobaan = 1; percobaan <= MAKS_PERCOBAAN; percobaan++) {
        layar(&TEMA_LOGIN, 13, LBR);
        kotakJudul("L O G I N");
        barisKosong();
        barisTengah(LBR, T->redup, "Silakan masuk untuk melanjutkan");
        snprintf(info, sizeof(info), "Percobaan ke-%d dari %d", percobaan, MAKS_PERCOBAAN);
        barisTengah(LBR, T->redup, info);
        barisKosong();

        bacaTeks("  Username : ", user, sizeof(user));
        bacaPassword("  Password : ", pass, sizeof(pass));

        if (cekAkun(user, pass)) {
            strncpy(penggunaAktif, user, sizeof(penggunaAktif) - 1);
            penggunaAktif[sizeof(penggunaAktif) - 1] = '\0';
            animasiLoginSukses(user);
            return 1;
        }
        animasiLoginGagal(MAKS_PERCOBAAN - percobaan);
    }

    layar(&TEMA_LOGIN, 3, LBR);
    efekKetikTengah(LBR, T->err, "Akses ditolak. Anda sudah gagal login 3 kali.", 30);
    jeda(1500);
    return 0;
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
        baris("%sPeringatan: data tidak dapat disimpan ke file.", T->err);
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

/* ---------- Rumah Pola ----------
 *
 * Bentuk (tinggi = t):
 *   - cerobong : lebar t, tinggi t-1, di kiri atas atap
 *   - atap     : trapesium, t baris, lebar atas 3t+2 melebar 2 per baris
 *   - dinding  : persegi panjang lebar 5t, tinggi t
 * Sisi kiri dan kanan tiap bagian diberi warna berbeda.
 */

void barisPola(int indent, int lebar, char bahan, const char *wKiri, const char *wKanan) {
    int k;
    printf("%*s%s", g_margin + indent, "", wKiri);
    for (k = 0; k < lebar; k++) {
        if (k == lebar / 2) printf("%s", wKanan);
        putchar(bahan);
    }
    printf("%s\n", T->teks);
    fflush(stdout);
    jeda(35);
}

void gambarRumah(int tinggi, char bahan) {
    const char *cerobong = BGC(235) FGC(245);
    const char *atapKiri = BGC(235) FGC(46);
    const char *atapKanan = BGC(235) FGC(51);
    const char *dindingKiri = BGC(235) FGC(196);
    const char *dindingKanan = BGC(235) FGC(231);
    int lebar = 5 * tinggi;
    int atapAtas = lebar - 2 * (tinggi - 1);
    int i;

    /* Cerobong */
    for (i = 0; i < tinggi - 1; i++)
        barisPola(tinggi - 1, tinggi, bahan, cerobong, cerobong);
    /* Atap */
    for (i = 0; i < tinggi; i++)
        barisPola((tinggi - 1) - i, atapAtas + 2 * i, bahan, atapKiri, atapKanan);
    /* Dinding */
    for (i = 0; i < tinggi; i++)
        barisPola(0, lebar, bahan, dindingKiri, dindingKanan);
}

void rumahPola(void) {
    int tinggi, kolom, tinggiLayar, maks, total;
    char inputBahan[20], bahan, pilih[10], hint[80];

    do {
        ukuranTerminal(&kolom, &tinggiLayar);
        maks = (tinggiLayar - 4) / 3;
        if (maks < 1) maks = 1;
        if (maks > 25) maks = 25;

        layar(&TEMA_RUMAH, 10, LBR);
        kotakJudul("RUMAH POLA");
        barisKosong();
        snprintf(hint, sizeof(hint), "Tinggi maks. agar pola muat di layar: %d", maks);
        barisTengah(LBR, T->redup, hint);
        barisKosong();
        tinggi = bacaAngka("  Tentukan Tinggi (1-25) : ", 1, 25);

        while (1) {
            bacaTeks("  Masukkan Bahan Rumah   : ", inputBahan, sizeof(inputBahan));
            if (inputBahan[0] == '\0' || isspace((unsigned char)inputBahan[0])) {
                baris("%sBahan rumah tidak boleh kosong atau spasi. Coba lagi.", T->err);
            } else {
                break;
            }
        }
        bahan = inputBahan[0];

        total = (tinggi - 1) + 2 * tinggi + 4;
        layar(&TEMA_RUMAH, total, 5 * tinggi);
        gambarRumah(tinggi, bahan);

        barisKosong();
        baris("%sU%s: Ulang", T->ok, T->teks);
        baris("%sX%s: Kembali ke menu", T->err, T->teks);
        bacaTeks("Pilihan : ", pilih, sizeof(pilih));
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
        layar(&TEMA_GBK, 15, LBR);
        kotakJudul("BATU GUNTING KERTAS");
        barisKosong();
        baris("%sSkor ->%s %sMenang: %d%s | %sKalah: %d%s | %sSeri: %d",
              T->aksen, T->teks, T->ok, menang, T->teks,
              T->err, kalah, T->teks, T->aksen, seri);
        barisKosong();
        baris("Pilih: 1/B = Batu, 2/K = Kertas, 3/G = Gunting, 9/X = Keluar");
        baris("%s(boleh juga ketik nama lengkapnya)", T->redup);
        barisKosong();
        bacaTeks("Kamu mau pake apa? : ", masukan, sizeof(masukan));

        pemain = tafsirPilihan(masukan);
        if (pemain == 9) break;
        if (pemain == -1) {
            baris("%sPilihan tidak dikenali.", T->err);
            tekanEnter();
            continue;
        }

        komputer = rand() % 3;
        hasil = (pemain - komputer + 3) % 3;

        barisKosong();
        baris("%sKamu memilih     : %s%s", T->judul, T->teks, NAMA_PILIHAN[pemain]);
        animasiSpinner("Komputer memilih", T->aksen, 10);
        baris("%sKomputer memilih : %s%s", T->judul, T->teks, NAMA_PILIHAN[komputer]);
        barisKosong();

        if (hasil == 0) {
            baris("%sHasil: SERI / SEIMBANG!", T->aksen);
            seri++;
        } else if (hasil == 2) {
            baris("%sHasil: KAMU MENANG!", T->ok);
            menang++;
        } else {
            baris("%sHasil: KAMU KALAH!", T->err);
            kalah++;
        }
        tekanEnter();
    }

    barisKosong();
    baris("%sSkor akhir -> Menang: %d | Kalah: %d | Seri: %d", T->aksen, menang, kalah, seri);
    tekanEnter();
}

/* ---------- Bendera ---------- */

void bendera(void) {
    const int LEBAR_BENDERA = 40;
    int tinggi, i, batasMerah, kolom, tinggiLayar, maks;
    char pilih[10], hint[80];

    do {
        ukuranTerminal(&kolom, &tinggiLayar);
        maks = tinggiLayar - 5;
        if (maks < 1) maks = 1;
        if (maks > 50) maks = 50;

        layar(&TEMA_BENDERA, 9, LBR);
        kotakJudul("BENDERA");
        barisKosong();
        snprintf(hint, sizeof(hint), "Tinggi maks. agar bendera muat di layar: %d", maks);
        barisTengah(LBR, T->redup, hint);
        barisKosong();
        tinggi = bacaAngka("  Masukkan tinggi bendera (1-50) : ", 1, 50);
        batasMerah = (tinggi + 1) / 2;

        layar(&TEMA_BENDERA, tinggi + 6, LEBAR_BENDERA);
        barisTengah(LEBAR_BENDERA, T->aksen, "BENDERA MERAH PUTIH");
        barisKosong();
        for (i = 0; i < tinggi; i++) {
            printf("%*s%s%*s%s\n", g_margin, "",
                   (i < batasMerah) ? BGC(196) : BGC(255),
                   LEBAR_BENDERA, "", T->teks);
            fflush(stdout);
            jeda(60);
        }
        barisKosong();
        baris("%sU%s: Ulang", T->ok, T->teks);
        baris("%sX%s: Exit", T->err, T->teks);
        bacaTeks("Pilihan : ", pilih, sizeof(pilih));
    } while (pilih[0] == 'U' || pilih[0] == 'u');
}

/* ---------- Author ---------- */

void author(void) {
    layar(&TEMA_AUTHOR, 17, LBR);
    kotakJudul("THE AUTHOR");
    barisKosong();
    baris("%sHarta Arayko: -", T->aksen);
    baris("%s672023083: -", T->aksen);
    barisKosong();
    baris("%sSenoaji Ibnu A: -", T->aksen);
    baris("%s672022323: -", T->aksen);
    barisKosong();
    baris("                 NAMA    : -");
    baris("                 NIM     : -");
    barisKosong();
    baris("                 NAMA    : -");
    baris("                 NIM     : -");
    barisKosong();
    garisKotak();
    tekanEnter();
}

/* ---------- Penitipan Hewan ---------- */

void tambahData(void) {
    Hewan baru;
    layar(&TEMA_PENITIPAN, 14, LBR);
    kotakJudul("TAMBAH DATA PENITIPAN HEWAN");
    baris("Biaya Penitipan %sRp%d%s per hari", T->aksen, BIAYA_PER_HARI, T->teks);
    barisKosong();
    if (jumlahHewan >= MAX_DATA) {
        baris("%sKapasitas data sudah penuh.", T->err);
        tekanEnter();
        return;
    }
    bacaTeks("Masukkan nama hewan : ", baru.nama, sizeof(baru.nama));
    if (strlen(baru.nama) == 0) {
        baris("%sNama hewan tidak boleh kosong.", T->err);
        tekanEnter();
        return;
    }
    bacaTeks("Masukkan jenis hewan : ", baru.jenis, sizeof(baru.jenis));
    if (strlen(baru.jenis) == 0) strcpy(baru.jenis, "Tidak diketahui");
    baru.lamaTitip = bacaAngka("Masukkan lama penitipan (hari) : ", 1, 3650);
    waktuSekarang(baru.waktuTitip, sizeof(baru.waktuTitip));
    strcpy(baru.terakhirUpdate, baru.waktuTitip);
    daftarHewan[jumlahHewan++] = baru;
    simpanData();
    barisKosong();
    animasiSpinner("Menyimpan data", T->aksen, 8);
    baris("%sData '%s' berhasil ditambahkan!", T->ok, baru.nama);
    baris("Total biaya: %sRp%ld", T->aksen, (long)baru.lamaTitip * BIAYA_PER_HARI);
    tekanEnter();
}

void lihatData(void) {
    int i;
    const int LEBAR_TABEL = 116;
    const char *garis =
        "+----+------------------+----------------+-----------------+---------------------------+---------------------------+";
    int isi = LEBAR_TABEL - 2;
    const char *kosong = "Belum ada data penitipan hewan.";
    int kiri = (isi - (int)strlen(kosong)) / 2;
    int kanan = isi - (int)strlen(kosong) - kiri;

    layar(&TEMA_TABEL, (jumlahHewan > 0 ? jumlahHewan : 1) + 8, LEBAR_TABEL);
    barisTengah(LEBAR_TABEL, T->aksen, "=== DAFTAR HEWAN YANG DITITIPKAN ===");
    baris("%s%s", T->judul, garis);
    baris("%s| No | Nama Hewan       | Jenis Hewan    | Lama Titip (hr) | Waktu Titip               | Terakhir Update           |",
          T->aksen);
    baris("%s%s", T->judul, garis);
    if (jumlahHewan == 0) {
        baris("%s|%*s%s%*s|", T->redup, kiri, "", kosong, kanan, "");
    } else {
        for (i = 0; i < jumlahHewan; i++) {
            baris("%s| %-2d | %-16.16s | %-14.14s | %-15d | %-25.25s | %-25.25s |",
                  (i % 2 == 0) ? T->teks : T->judul,
                  i + 1, daftarHewan[i].nama, daftarHewan[i].jenis,
                  daftarHewan[i].lamaTitip, daftarHewan[i].waktuTitip,
                  daftarHewan[i].terakhirUpdate);
        }
    }
    baris("%s%s", T->judul, garis);
    tekanEnter();
}

void ubahData(void) {
    char nama[50];
    int indeks, lamaBaru;
    layar(&TEMA_UBAH, 12, LBR);
    kotakJudul("UBAH DATA PENITIPAN");
    barisKosong();
    bacaTeks("Masukkan nama hewan yang ingin diubah : ", nama, sizeof(nama));
    indeks = cariHewan(nama);
    if (indeks == -1) {
        baris("%sData '%s' tidak ditemukan.", T->err, nama);
    } else {
        baris("Lama penitipan sekarang: %d hari", daftarHewan[indeks].lamaTitip);
        lamaBaru = bacaAngka("Masukkan lama penitipan baru (hari) : ", 1, 3650);
        daftarHewan[indeks].lamaTitip = lamaBaru;
        waktuSekarang(daftarHewan[indeks].terakhirUpdate,
                      sizeof(daftarHewan[indeks].terakhirUpdate));
        simpanData();
        barisKosong();
        animasiSpinner("Memperbarui data", T->aksen, 8);
        baris("%sData '%s' berhasil diperbarui!", T->ok, daftarHewan[indeks].nama);
        baris("Biaya sekarang: %sRp%ld", T->aksen, (long)lamaBaru * BIAYA_PER_HARI);
    }
    tekanEnter();
}

void hapusData(void) {
    char nama[50];
    int indeks, i;
    layar(&TEMA_HAPUS, 10, LBR);
    kotakJudul("HAPUS DATA PENITIPAN");
    barisKosong();
    bacaTeks("Masukkan nama hewan yang ingin dihapus : ", nama, sizeof(nama));
    indeks = cariHewan(nama);
    if (indeks == -1) {
        baris("%sData '%s' tidak ditemukan.", T->err, nama);
    } else {
        for (i = indeks; i < jumlahHewan - 1; i++) {
            daftarHewan[i] = daftarHewan[i + 1];
        }
        jumlahHewan--;
        simpanData();
        barisKosong();
        animasiSpinner("Menghapus data", T->aksen, 8);
        baris("%sData '%s' berhasil dihapus!", T->ok, nama);
    }
    tekanEnter();
}

void menuPenitipan(void) {
    int pilihan;
    do {
        layar(&TEMA_PENITIPAN, 10, LBR);
        kotakJudul("SISTEM PENITIPAN HEWAN");
        isiKotak(T->aksen, "1.", T->teks, " Tambah Data", 0);
        isiKotak(T->aksen, "2.", T->teks, " Lihat Data", 0);
        isiKotak(T->aksen, "3.", T->teks, " Ubah Data", 0);
        isiKotak(T->aksen, "4.", T->teks, " Hapus Data", 0);
        isiKotak(T->err,   "5.", T->teks, " Kembali ke Menu Utama", 0);
        garisKotak();
        pilihan = bacaAngka("Pilih menu : ", 1, 5);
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

    splashScreen();
    if (!login()) {
        keluarBersih();
        return 1;
    }

    do {
        layar(&TEMA_MENU, 13, LBR);
        kotakJudul("KELOMPOK 3");
        isiKotak(T->redup, "Login sebagai: ", T->ok, penggunaAktif, 0);
        isiKotak(T->aksen, "Menu :", "", "", 1);
        isiKotak(T->aksen, "1.", T->teks, " Rumah Pola", 0);
        isiKotak(T->aksen, "2.", T->teks, " Gunting Batu Kertas", 0);
        isiKotak(T->aksen, "3.", T->teks, " Bendera", 0);
        isiKotak(T->aksen, "4.", T->teks, " Author", 0);
        isiKotak(T->err,   "5.", T->teks, " Exit", 0);
        isiKotak(T->aksen, "6.", T->teks, " Penitipan Hewan", 0);
        garisKotak();
        pilihan = bacaAngka("Pilihan : ", 1, 6);

        switch (pilihan) {
            case 1: rumahPola(); break;
            case 2: guntingBatuKertas(); break;
            case 3: bendera(); break;
            case 4: author(); break;
            case 5:
                layar(&TEMA_SPLASH, 4, LBR);
                efekKetikTengah(LBR, T->ok, "Terima kasih telah menggunakan program ini.", 35);
                {
                    char pesan[80];
                    snprintf(pesan, sizeof(pesan), "Sampai jumpa, %s!", penggunaAktif);
                    efekKetikTengah(LBR, T->redup, pesan, 35);
                }
                jeda(900);
                break;
            case 6: menuPenitipan(); break;
        }
    } while (pilihan != 5);

    keluarBersih();
    return 0;
}
