# Program (TR.c)

Program konsol berbasis **bahasa C** untuk **Windows** dengan menu login, tampilan berwarna, dan animasi. Semua tampilan berada di tengah layar terminal, dan setiap menu punya warna latar sendiri agar mudah dibaca.

## Daftar Isi

1. [Fitur](#fitur)
2. [Persyaratan](#persyaratan)
3. [Akun Login](#akun-login)
4. [Penjelasan Per Program](#penjelasan-per-program)
   - [Login](#0-login)
   - [Rumah Pola](#1-rumah-pola)
   - [Gunting Batu Kertas](#2-gunting-batu-kertas)
   - [Bendera](#3-bendera)
   - [Author](#4-author)
   - [Exit](#5-exit)
   - [Penitipan Hewan](#6-penitipan-hewan)
5. [Fungsi Bantu yang Dipakai Bersama](#fungsi-bantu-yang-dipakai-bersama)
6. [Alur Keseluruhan](#alur-keseluruhan)
7. [Struktur Kode](#struktur-kode)
8. [Catatan](#catatan)

---

## Fitur

| No | Menu | Deskripsi |
|----|------|-----------|
| 1 | **Rumah Pola** | Menggambar rumah dari karakter pilihan (cerobong, atap, dan dinding) sesuai tinggi yang dimasukkan. |
| 2 | **Gunting Batu Kertas** | Bermain melawan komputer, lengkap dengan papan skor (menang, kalah, seri). |
| 3 | **Bendera** | Menggambar bendera merah putih dengan tinggi yang bisa diatur. |
| 4 | **Author** | Menampilkan data pembuat program. |
| 5 | **Exit** | Keluar dari program. |
| 6 | **Penitipan Hewan** | Sistem CRUD penitipan hewan (tambah, lihat, ubah, hapus) dengan penyimpanan ke file. |

### Fitur umum
- **Login** dengan username dan password. Password tampil sebagai `*`, dan ada 3 kali kesempatan.
- **Layout di tengah** layar secara mendatar dan menurun, menyesuaikan ukuran jendela terminal.
- **Warna latar berbeda** untuk tiap menu, dengan warna teks yang kontras.
- **Animasi**: splash screen, efek mengetik, spinner, progress bar, dan pola yang tampil baris demi baris.
- **Khusus Windows**: memakai fungsi Windows (`windows.h` dan `conio.h`).

## Persyaratan

- **Windows 10 atau 11**
- Compiler C untuk Windows (**MinGW-w64 / GCC** direkomendasikan)
- **Windows Terminal** atau PowerShell, agar warna ANSI 256 warna tampil dengan benar (CMD lama kurang disarankan)

## Akun Login

| Username | Password |
|----------|----------|
| `admin` | `admin123` |

Untuk menambah atau mengubah akun, edit array `DAFTAR_AKUN` di `TR.c`:

```c
static const Akun DAFTAR_AKUN[] = {
    {"admin",    "admin123"},
    {"kelompok", "12345"}
};
```

---

## Penjelasan Per Program

Bagian ini menjelaskan setiap program (menu) pada `TR.c`. Untuk tiap program dibahas: deskripsi, input dan validasi, variabel dan fungsi, algoritma, diagram alur, contoh jalannya, dan catatan.

---

### 0. Login

#### Deskripsi
Gerbang masuk program. Pengguna harus memasukkan username dan password yang cocok dengan salah satu akun sebelum bisa membuka menu utama.

#### Input dan validasi
| Input | Aturan | Jika salah |
|-------|--------|-----------|
| Username | Harus sama persis dengan salah satu akun (huruf besar dan kecil dibedakan) | Animasi gagal, sisa kesempatan berkurang |
| Password | Harus sama persis dengan password akun tersebut. Tampil sebagai `*` saat diketik | Sama seperti di atas |

Kesempatan login: **3 kali** (`MAKS_PERCOBAAN`). Setelah gagal 3 kali, muncul "Akses ditolak" dan program berhenti.

#### Variabel dan fungsi
| Nama | Fungsi |
|------|--------|
| `user`, `pass` | Teks username dan password yang diketik |
| `percobaan` | Penghitung percobaan login (1 sampai 3) |
| `penggunaAktif` | Menyimpan username yang berhasil login, ditampilkan di menu utama |
| `cekAkun(user, pass)` | Mengembalikan 1 jika pasangan username dan password ada di `DAFTAR_AKUN` |
| `bacaPassword()` | Membaca password dengan tampilan `*` (memakai `_getch` dari `conio.h`) |
| `animasiLoginSukses()` / `animasiLoginGagal()` | Animasi hasil login |
| `login()` | Mengatur seluruh proses, mengembalikan 1 (berhasil) atau 0 (gagal 3 kali) |

#### Algoritma
```
untuk percobaan = 1 sampai 3:
    tampilkan form login
    baca username
    baca password (tampil '*')
    jika cekAkun(username, password):
        simpan username ke penggunaAktif
        animasi sukses
        kembalikan 1
    selain itu:
        animasi gagal (tampilkan sisa percobaan)
tampilkan "Akses ditolak"
kembalikan 0
```

#### Diagram alur
```
Mulai -> form login -> cekAkun
      --cocok--> animasi sukses -> menu utama
      --salah--> animasi gagal -> percobaan < 3 ? --ya--> form login
                                                  --tidak--> "Akses ditolak" -> Selesai
```

#### Catatan
- Password dibaca dengan `_getch()`, sehingga karakter yang diketik tidak tampil di layar.
- Setiap percobaan menampilkan teks "Percobaan ke-X dari 3".

---

### 1. Rumah Pola

#### Deskripsi
Menggambar rumah dari karakter pilihan pengguna. Rumah terdiri dari cerobong, atap berbentuk trapesium, dan dinding. Bagian kiri dan kanan tiap bentuk diberi warna berbeda.

#### Input dan validasi
| Input | Aturan | Jika salah |
|-------|--------|-----------|
| Tinggi | Angka 1-25 | Diminta mengulang, ada pesan kesalahan |
| Bahan | Minimal 1 karakter (huruf, angka, simbol), tidak boleh kosong atau spasi. Hanya karakter pertama dipakai | Diminta mengulang |
| Pilihan akhir | `U` untuk ulang, selain itu kembali ke menu | - |

Layar input juga menampilkan saran **tinggi maksimal** agar pola muat di jendela terminal.

#### Variabel dan fungsi
| Nama | Fungsi |
|------|--------|
| `tinggi` | Dasar semua ukuran rumah |
| `inputBahan`, `bahan` | Teks yang diketik dan karakter pertamanya |
| `lebar` | Lebar dinding = `5 * tinggi` |
| `atapAtas` | Lebar baris atap paling atas = `lebar - 2 * (tinggi - 1)` |
| `maks` | Saran tinggi maksimal = `(tinggi layar - 4) / 3`, dibatasi 1 sampai 25 |
| `barisPola(indent, lebar, bahan, wKiri, wKanan)` | Mencetak satu baris pola. Separuh kiri berwarna `wKiri`, separuh kanan `wKanan` |
| `gambarRumah(tinggi, bahan)` | Menggambar cerobong, atap, lalu dinding |
| `rumahPola()` | Mengatur input, pemanggilan gambar, dan pengulangan |

#### Ukuran bentuk
| Bagian | Lebar | Jumlah baris | Warna (kiri / kanan) |
|--------|-------|--------------|----------------------|
| Cerobong | `tinggi` | `tinggi - 1` | abu-abu |
| Atap | `atapAtas`, bertambah 2 per baris sampai `lebar` | `tinggi` | hijau / cyan |
| Dinding | `5 * tinggi` | `tinggi` | merah / putih |

Total tinggi gambar = `3 * tinggi - 1` baris.

#### Algoritma
```
baca tinggi
baca bahan
lebar    = 5 * tinggi
atapAtas = lebar - 2 * (tinggi - 1)

CEROBONG: ulangi (tinggi - 1) kali
              cetak 'tinggi' bahan, geser (tinggi - 1) spasi dari kiri
ATAP:     untuk i = 0 sampai tinggi - 1
              cetak (atapAtas + 2*i) bahan
              geser ((tinggi - 1) - i) spasi dari kiri
DINDING:  ulangi tinggi kali
              cetak 'lebar' bahan, tanpa geser
```

#### Diagram alur
```
Mulai -> baca tinggi -> baca bahan -> gambar cerobong -> gambar atap
      -> gambar dinding -> tanya U/X --U--> (kembali ke baca tinggi)
                                     --X--> Selesai
```

#### Contoh
Tinggi 3, bahan `#`:
```
  ###
  ###
  ###########
 #############
###############
###############
###############
###############
```
Tinggi 1, bahan `*` (kasus paling kecil, cerobong tidak punya baris):
```
*****
*****
```

#### Catatan
- Sisi kiri cerobong sejajar dengan tepi kiri baris atap paling atas.
- Setiap sisi atap melebar 1 karakter per baris, dan baris atap paling bawah selebar dinding.
- Pola ditampilkan baris demi baris sebagai animasi.

---

### 2. Gunting Batu Kertas

#### Deskripsi
Permainan melawan komputer yang berjalan terus sampai pemain keluar. Setiap ronde, komputer memilih acak dan hasilnya (menang, kalah, seri) dicatat di papan skor.

#### Input dan validasi
Input diterima dalam beberapa bentuk, huruf besar atau kecil sama saja:

| Pilihan | Input yang diterima |
|---------|--------------------|
| Batu | `1`, `b`, `batu` |
| Kertas | `2`, `k`, `kertas` |
| Gunting | `3`, `g`, `gunting` |
| Keluar | `9`, `x`, `keluar` |

Input lain (misalnya `abc` atau `7`) menampilkan "Pilihan tidak dikenali" dan ronde diulang tanpa mengubah skor.

#### Variabel dan fungsi
| Nama | Fungsi |
|------|--------|
| `pemain`, `komputer` | Pilihan masing-masing sebagai angka: **0 = Batu, 1 = Gunting, 2 = Kertas** |
| `hasil` | Hasil perbandingan ronde: 0 seri, 2 menang, 1 kalah |
| `menang`, `kalah`, `seri` | Penghitung skor |
| `NAMA_PILIHAN[3]` | Tabel nama untuk mencetak "Batu", "Gunting", "Kertas" dari angkanya |
| `tafsirPilihan(masukan)` | Mengubah teks input menjadi 0, 1, 2 (pilihan), 9 (keluar), atau -1 (tidak dikenali) |
| `ubahKeHurufKecil()` | Menyeragamkan huruf agar "BATU" dan "batu" sama |

#### Algoritma
```
menang = kalah = seri = 0
ulangi selamanya:
    tampilkan skor dan petunjuk
    baca masukan
    pemain = tafsirPilihan(masukan)
    jika pemain == 9: berhenti
    jika pemain == -1: tampilkan pesan, ulangi ronde
    komputer = rand() % 3
    hasil = (pemain - komputer + 3) % 3
    jika hasil == 0: seri++
    jika hasil == 2: menang++
    jika hasil == 1: kalah++
    tampilkan pilihan kedua pihak dan hasilnya
tampilkan skor akhir
```

#### Mengapa rumus `(pemain - komputer + 3) % 3` benar
Urutan 0 (Batu), 1 (Gunting), 2 (Kertas) dibuat **melingkar**, dan setiap pilihan mengalahkan pilihan yang tepat setelahnya: Batu > Gunting > Kertas > Batu. Selisih dua pilihan dalam modulo 3 langsung menunjukkan siapa yang menang. Tambahan `+ 3` mencegah hasil negatif.

Tabel lengkap seluruh 9 kemungkinan:

| Pemain \ Komputer | Batu (0) | Gunting (1) | Kertas (2) |
|---|---|---|---|
| **Batu (0)** | 0 -> Seri | 2 -> Menang | 1 -> Kalah |
| **Gunting (1)** | 1 -> Kalah | 0 -> Seri | 2 -> Menang |
| **Kertas (2)** | 2 -> Menang | 1 -> Kalah | 0 -> Seri |

#### Diagram alur
```
Mulai -> tampilkan skor -> baca pilihan -> tafsirkan
   |-- 9 (keluar) --------------------------> skor akhir -> Selesai
   |-- -1 (tidak dikenali) -> pesan -> kembali ke tampilkan skor
   |-- 0/1/2 -> komputer acak -> hitung hasil -> update skor
               -> tampilkan hasil -> kembali ke tampilkan skor
```

#### Contoh sesi
```
Skor -> Menang: 0 | Kalah: 0 | Seri: 0
Kamu mau pake apa? : batu

Kamu memilih     : Batu
Komputer memilih : Gunting

Hasil: KAMU MENANG!
```
Setelah ENTER, ronde berikutnya menampilkan `Menang: 1 | Kalah: 0 | Seri: 0`.

#### Catatan
- `srand(time(NULL))` di `main()` dipanggil sekali agar urutan acak berbeda setiap program dijalankan.
- Saat komputer memilih, ada animasi spinner sebelum pilihannya ditampilkan.
- Dengan rumus modulo, logika tetap sama jika pilihan ditambah (misalnya versi 5 pilihan), cukup menyesuaikan angka 3.

---

### 3. Bendera

#### Deskripsi
Menggambar bendera merah putih di terminal memakai warna latar. Setengah atas merah, setengah bawah putih.

#### Input dan validasi
Tinggi bendera, angka 1-50. Di luar rentang atau bukan angka, pengguna diminta mengulang. Layar input menampilkan saran tinggi maksimal agar bendera muat di jendela terminal.

#### Variabel
| Nama | Fungsi |
|------|--------|
| `tinggi` | Jumlah baris bendera |
| `batasMerah` | Jumlah baris merah = `(tinggi + 1) / 2` |
| `LEBAR_BENDERA` | Lebar bendera, 40 kolom |
| `i` | Penghitung baris |

#### Kode warna ANSI yang dipakai
| Kode | Efek |
|------|------|
| `\033[48;5;196m` | Latar merah |
| `\033[48;5;255m` | Latar putih |
| `\033[0m` / warna tema | Mengembalikan warna normal setelah tiap baris |

#### Algoritma
```
baca tinggi
batasMerah = (tinggi + 1) / 2
untuk i = 0 sampai tinggi - 1:
    jika i < batasMerah: nyalakan latar merah
    selain itu:          nyalakan latar putih
    cetak 40 spasi berlatar warna
    kembalikan warna normal, pindah baris
```

#### Pembagian warna menurut tinggi
| Tinggi | Baris merah | Baris putih |
|--------|-------------|-------------|
| 1 | 1 | 0 |
| 4 | 2 | 2 |
| 5 | 3 | 2 |
| 10 | 5 | 5 |

Jika tinggi ganjil, bagian merah mendapat satu baris lebih banyak karena pembulatan ke atas.

#### Catatan
- `aktifkanWarnaANSI()` dipanggil di awal program agar kode warna terbaca di konsol Windows. Tanpanya, terminal lama menampilkan teks aneh seperti `[48;5;196m`.
- Kolom bendera dibuat dari spasi berlatar warna sehingga tampil sebagai balok warna solid.
- Bendera tampil baris demi baris sebagai animasi, dan latar layar dibuat gelap agar balok merah dan putih terlihat jelas.

---

### 4. Author

#### Deskripsi
Menampilkan daftar nama dan NIM anggota kelompok.

#### Cara kerja
1. `layar()` membersihkan layar dan memasang tema warna teal di tengah layar.
2. Data dicetak dengan `baris()` di dalam bingkai judul (`kotakJudul`).
3. `tekanEnter()` menahan tampilan sampai pengguna menekan ENTER, lalu kembali ke menu utama.

Tidak ada input atau perhitungan di program ini.

---

### 5. Exit

#### Deskripsi
Menutup program.

#### Cara kerja
Saat pengguna memilih 5, `main()` menampilkan "Terima kasih telah menggunakan program ini." dan "Sampai jumpa, (username)!" dengan efek mengetik. Setelah itu kondisi `while (pilihan != 5)` tidak terpenuhi sehingga loop menu berhenti. `keluarBersih()` mengembalikan warna terminal ke bawaan dan program selesai (`return 0`).

---

### 6. Penitipan Hewan

#### Deskripsi
Sistem pengelolaan data hewan yang dititipkan, dengan operasi tambah, lihat, ubah, dan hapus (CRUD). Data disimpan ke file sehingga tetap ada setelah program ditutup.

#### Struktur data
| Field | Tipe | Isi |
|-------|------|-----|
| `nama` | `char[50]` | Nama hewan (juga dipakai sebagai kunci pencarian) |
| `jenis` | `char[30]` | Jenis hewan |
| `lamaTitip` | `int` | Lama penitipan dalam hari |
| `waktuTitip` | `char[30]` | Waktu data dibuat (otomatis) |
| `terakhirUpdate` | `char[30]` | Waktu perubahan terakhir (otomatis) |

Semua data ditampung di array `daftarHewan[100]`, dengan `jumlahHewan` sebagai penanda jumlah data terisi.

#### Fungsi yang terlibat
| Fungsi | Peran |
|--------|-------|
| `muatData()` | Dipanggil sekali di awal program, membaca `data_penitipan.dat` ke array |
| `simpanData()` | Menulis seluruh array ke file, dipanggil setelah tambah, ubah, dan hapus |
| `cariHewan(nama)` | Mencari indeks hewan berdasarkan nama persis, -1 jika tidak ada |
| `tambahData()`, `lihatData()`, `ubahData()`, `hapusData()` | Empat operasi utama |
| `menuPenitipan()` | Submenu 1-5 |

#### Cara kerja tiap operasi

**Tambah Data**
```
jika jumlahHewan >= 100: tampilkan "kapasitas penuh", selesai
baca nama; jika kosong: tolak, selesai
baca jenis; jika kosong: isi "Tidak diketahui"
baca lamaTitip (1-3650)
isi waktuTitip dan terakhirUpdate dengan waktu sekarang
daftarHewan[jumlahHewan++] = data baru
simpanData()
tampilkan total biaya = lamaTitip x 20000
```

**Lihat Data**
Mencetak tabel berisi semua data. Format `%-16.16s` membatasi dan merapikan lebar kolom, sehingga nama panjang dipotong dan kolom tetap lurus. Baris ditampilkan dengan warna selang-seling. Jika data kosong, tampil pesan "Belum ada data penitipan hewan."

**Ubah Data**
```
baca nama; indeks = cariHewan(nama)
jika tidak ditemukan: tampilkan pesan
jika ditemukan:
    tampilkan lama titip sekarang
    baca lama baru (1-3650)
    simpan, perbarui terakhirUpdate, simpanData()
    tampilkan biaya baru
```

**Hapus Data**
```
baca nama; indeks = cariHewan(nama)
jika ditemukan:
    untuk i = indeks sampai jumlahHewan - 2:
        daftarHewan[i] = daftarHewan[i + 1]     (geser ke depan)
    jumlahHewan--
    simpanData()
```

#### Contoh tampilan Lihat Data
```
+----+------------------+----------------+-----------------+---------------------------+---------------------------+
| No | Nama Hewan       | Jenis Hewan    | Lama Titip (hr) | Waktu Titip               | Terakhir Update           |
+----+------------------+----------------+-----------------+---------------------------+---------------------------+
| 1  | Mimi             | Kucing         | 3               | Mon Nov 23 06:00:00 2026  | Mon Nov 23 06:00:00 2026  |
+----+------------------+----------------+-----------------+---------------------------+---------------------------+
```

#### Perhitungan biaya
`total = lamaTitip x BIAYA_PER_HARI`. Contoh: 3 hari x Rp20.000 = **Rp60.000**. Perhitungan memakai tipe `long` untuk mencegah luapan angka.

#### Penyimpanan file
- Format biner (`fwrite`/`fread`), bukan teks, sehingga tidak bisa dibaca di editor teks.
- Jika file tidak bisa ditulis, muncul "Peringatan: data tidak dapat disimpan ke file." Data tetap ada selama program berjalan, tetapi hilang setelah ditutup. Solusinya: jalankan program dari folder yang boleh ditulis.

#### Batasan yang perlu diketahui
- Pencarian nama **peka huruf besar/kecil** ("Mimi" berbeda dari "mimi").
- Jika ada dua hewan bernama sama, yang diubah atau dihapus adalah yang pertama ditemukan.
- Kapasitas maksimum 100 data.
- Ubah Data hanya mengubah lama titip. Waktu titip tetap, sedangkan waktu update terakhir diperbarui.

---

## Fungsi Bantu yang Dipakai Bersama

| Fungsi | Dipakai oleh | Peran |
|--------|--------------|-------|
| `bacaAngka(pesan, min, maks)` | Semua menu | Membaca angka dengan validasi rentang. Memakai `fgets` + `strtol` agar input huruf tidak membuat program berulang tanpa henti |
| `bacaTeks(pesan, tujuan, ukuran)` | Login, Rumah Pola, Gunting Batu Kertas, Penitipan | Membaca satu baris teks dan menghapus karakter baris baru |
| `bacaPassword(pesan, tujuan, ukuran)` | Login | Membaca password dengan tampilan `*` |
| `layar(tema, tinggi, lebar)` | Semua menu | Memasang tema warna, membersihkan layar dengan warna latar, dan menghitung margin agar blok tampil di tengah |
| `baris()`, `barisTengah()`, `barisKosong()` | Semua menu | Mencetak baris dengan margin tengah |
| `kotakJudul()`, `isiKotak()`, `garisKotak()` | Menu utama, login, submenu | Mencetak kotak bergaya bintang |
| `tekanEnter()` | Gunting Batu Kertas, Author, Penitipan | Menahan layar sampai ENTER ditekan |
| `waktuSekarang()` | Penitipan | Mengisi string dengan waktu saat ini |
| `aktifkanWarnaANSI()` | Seluruh program | Mengaktifkan dukungan warna ANSI di konsol Windows |
| `ukuranTerminal()` | `layar()`, Rumah Pola, Bendera | Membaca jumlah kolom dan baris jendela terminal |
| `efekKetik()`, `animasiSpinner()`, `barLoading()`, `jeda()` | Splash, login, dan beberapa menu | Animasi dan penundaan |

---

## Alur Keseluruhan

### Alur utama program
```
main
 ├─ srand(time(NULL))          siapkan pengacak angka
 ├─ aktifkanWarnaANSI()        aktifkan warna (Windows)
 ├─ muatData()                 baca data lama dari data_penitipan.dat
 ├─ splashScreen()             animasi pembuka
 ├─ login()                    gagal 3 kali -> program berhenti
 └─ loop menu utama (berulang selama pilihan != 5)
     ├─ 1 Rumah Pola
     ├─ 2 Gunting Batu Kertas
     ├─ 3 Bendera
     ├─ 4 Author
     ├─ 5 Exit
     └─ 6 Penitipan Hewan
```

### Alur tiap menu
```
0 Login
   └─ baca username -> baca password -> cekAkun()
      -> cocok: menu utama / salah: ulangi (maks. 3 kali)

1 Rumah Pola
   └─ baca tinggi -> baca bahan -> gambarRumah()
      -> tanya (U = ulang / X = kembali ke menu utama)

2 Gunting Batu Kertas
   └─ loop ronde:
         tampilkan skor -> baca pilihan -> tafsirPilihan()
         -> komputer acak -> hitung hasil -> update skor
      (berhenti saat memilih 9 / X / keluar -> tampilkan skor akhir)

3 Bendera
   └─ baca tinggi -> hitung batasMerah -> cetak baris merah lalu putih
      -> tanya (U = ulang / X = kembali ke menu utama)

4 Author
   └─ tampilkan daftar anggota -> tekan ENTER -> kembali ke menu utama

5 Exit
   └─ tampilkan ucapan terima kasih -> loop berhenti -> program selesai

6 Penitipan Hewan
   └─ menuPenitipan() (berulang selama pilihan != 5)
         ├─ 1 Tambah Data  -> tambahData() -> simpanData()
         ├─ 2 Lihat Data   -> lihatData()
         ├─ 3 Ubah Data    -> cariHewan() -> ubah -> simpanData()
         ├─ 4 Hapus Data   -> cariHewan() -> geser array -> simpanData()
         └─ 5 Kembali ke Menu Utama
```

### Diagram alur (flowchart teks)
```
        +------------------+
        |      MULAI       |
        +--------+---------+
                 |
        +--------v---------+
        |  muatData()      |  baca data_penitipan.dat
        +--------+---------+
                 |
        +--------v---------+
        |  splashScreen()  |  animasi pembuka
        +--------+---------+
                 |
        +--------v---------+   gagal 3 kali
        |  login()         +-----------------> SELESAI
        +--------+---------+
                 | berhasil
        +--------v---------+
        |  Tampilkan menu  |<------------------------------+
        |  baca pilihan    |                               |
        +--------+---------+                               |
                 |                                         |
        +--------v---------+                               |
        |  pilihan = ?     |                               |
        +--+--+--+--+--+-+-+                               |
           |  |  |  |  |  |                                |
           1  2  3  4  6  5                                |
           |  |  |  |  |  |                                |
           v  v  v  v  v  +--> "Terima kasih" --> SELESAI |
        jalankan program terpilih                          |
           |                                               |
           +-----------------------------------------------+
              (selesai satu program, kembali ke menu)
```

### Aliran data
```
Pengguna --input--> bacaAngka()/bacaTeks() --> program terpilih --> layar

Khusus Penitipan Hewan:
   data_penitipan.dat --muatData()--> array daftarHewan[] --simpanData()--> data_penitipan.dat
                                      (diubah oleh tambah / ubah / hapus)
```

### Ringkasan
- Program berjalan dalam **satu loop menu utama** yang hanya berhenti saat memilih 5.
- Pengguna harus **login** dulu sebelum masuk ke loop menu utama.
- Setiap program menu bersifat mandiri. Setelah selesai, kendali selalu kembali ke menu utama.
- Hanya program **Penitipan Hewan** yang menyimpan data ke file. Program lain hanya memproses input dan menampilkan hasil di layar.

---
