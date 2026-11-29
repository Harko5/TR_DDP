# Penjelasan Per Program (Lengkap)

Dokumen ini menjelaskan setiap program (menu) pada `program.c`. Untuk tiap program dibahas: deskripsi, input dan validasi, variabel dan fungsi, algoritma, diagram alur, contoh jalannya, dan catatan.

Daftar isi:
1. Rumah Pola
2. Gunting Batu Kertas
3. Bendera
4. Author
5. Exit
6. Penitipan Hewan
7. Fungsi bantu yang dipakai bersama
8. Alur Keseluruhan

---

## 1. Rumah Pola

### Deskripsi
Menggambar rumah dari karakter pilihan pengguna. Rumah terdiri dari atap berbentuk segitiga, dinding, dan alas.

### Input dan validasi
| Input | Aturan | Jika salah |
|-------|--------|-----------|
| Tinggi | Angka 1-30 | Diminta mengulang, ada pesan kesalahan |
| Bahan | Minimal 1 karakter (huruf, angka, simbol). Hanya karakter pertama dipakai | Diminta mengulang jika kosong |
| Pilihan akhir | `U` untuk ulang, selain itu kembali ke menu | - |

### Variabel dan fungsi
| Nama | Fungsi |
|------|--------|
| `tinggi` | Tinggi atap dan tinggi dinding |
| `inputBahan`, `bahan` | Teks yang diketik dan karakter pertamanya |
| `lebar` | Lebar rumah = `2 * tinggi - 1` |
| `gambarRumah(out, tinggi, bahan)` | Mencetak rumah ke `out` (layar atau file) |
| `rumahPola()` | Mengatur input, pemanggilan gambar, dan pengulangan |

### Algoritma
```
baca tinggi
baca bahan
lebar = 2 * tinggi - 1

ATAP:   untuk i = 1 sampai tinggi
            cetak (tinggi - i) spasi
            cetak (2*i - 1) bahan
DINDING: ulangi tinggi kali
            cetak bahan                        (kolom paling kiri)
            jika lebar > 1:
                cetak (lebar - 2) spasi
                cetak bahan                    (kolom paling kanan)
ALAS:   cetak lebar bahan
```

### Diagram alur
```
Mulai -> baca tinggi -> baca bahan -> gambar atap -> gambar dinding
      -> gambar alas -> tanya U/X --U--> (kembali ke baca tinggi)
                                  --X--> Selesai
```

### Contoh
Tinggi 3, bahan `#`:
```
  #
 ###
#####
#   #
#   #
#   #
#####
```
Tinggi 1, bahan `*` (kasus paling kecil):
```
*
*
*
```
(Untuk tinggi 1, lebar hanya 1 karakter, jadi atap, dinding, dan alas masing-masing satu karakter.)

### Catatan
- Dinding sejajar dengan tepi atap dan alas karena kolom kiri = 0 dan kolom kanan = `lebar - 1`.
- Tinggi dinding sama dengan tinggi atap.

---

## 2. Gunting Batu Kertas

### Deskripsi
Permainan melawan komputer yang berjalan terus sampai pemain keluar. Setiap ronde, komputer memilih acak dan hasilnya (menang, kalah, seri) dicatat di papan skor.

### Input dan validasi
Input diterima dalam beberapa bentuk, huruf besar atau kecil sama saja:

| Pilihan | Input yang diterima |
|---------|--------------------|
| Batu | `1`, `b`, `batu` |
| Kertas | `2`, `k`, `kertas` |
| Gunting | `3`, `g`, `gunting` |
| Keluar | `9`, `x`, `keluar` |

Input lain (misalnya `abc` atau `7`) menampilkan "Pilihan tidak dikenali" dan ronde diulang tanpa mengubah skor.

### Variabel dan fungsi
| Nama | Fungsi |
|------|--------|
| `pemain`, `komputer` | Pilihan masing-masing sebagai angka: **0 = Batu, 1 = Gunting, 2 = Kertas** |
| `hasil` | Hasil perbandingan ronde: 0 seri, 2 menang, 1 kalah |
| `menang`, `kalah`, `seri` | Penghitung skor |
| `NAMA_PILIHAN[3]` | Tabel nama untuk mencetak "Batu", "Gunting", "Kertas" dari angkanya |
| `tafsirPilihan(masukan)` | Mengubah teks input menjadi 0, 1, 2 (pilihan), 9 (keluar), atau -1 (tidak dikenali) |
| `ubahKeHurufKecil()` | Menyeragamkan huruf agar "BATU" dan "batu" sama |

### Algoritma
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

### Mengapa rumus `(pemain - komputer + 3) % 3` benar
Urutan 0 (Batu), 1 (Gunting), 2 (Kertas) dibuat **melingkar**, dan setiap pilihan mengalahkan pilihan yang tepat setelahnya: Batu > Gunting > Kertas > Batu. Selisih dua pilihan dalam modulo 3 langsung menunjukkan siapa yang menang. Tambahan `+ 3` mencegah hasil negatif.

Tabel lengkap seluruh 9 kemungkinan:

| Pemain \ Komputer | Batu (0) | Gunting (1) | Kertas (2) |
|---|---|---|---|
| **Batu (0)** | 0 -> Seri | 2 -> Menang | 1 -> Kalah |
| **Gunting (1)** | 1 -> Kalah | 0 -> Seri | 2 -> Menang |
| **Kertas (2)** | 2 -> Menang | 1 -> Kalah | 0 -> Seri |

### Diagram alur
```
Mulai -> tampilkan skor -> baca pilihan -> tafsirkan
   |-- 9 (keluar) --------------------------> skor akhir -> Selesai
   |-- -1 (tidak dikenali) -> pesan -> kembali ke tampilkan skor
   |-- 0/1/2 -> komputer acak -> hitung hasil -> update skor
               -> tampilkan hasil -> kembali ke tampilkan skor
```

### Contoh sesi
```
Skor -> Menang: 0 | Kalah: 0 | Seri: 0
Kamu mau pake apa? : batu

Kamu memilih     : Batu
Komputer memilih : Gunting

Hasil: KAMU MENANG!
```
Setelah ENTER, ronde berikutnya menampilkan `Menang: 1 | Kalah: 0 | Seri: 0`.

### Catatan
- `srand(time(NULL))` di `main()` dipanggil sekali agar urutan acak berbeda setiap program dijalankan.
- Dengan rumus modulo, logika tetap sama jika pilihan ditambah (misalnya versi 5 pilihan), cukup menyesuaikan angka 3.

---

## 3. Bendera

### Deskripsi
Menggambar bendera merah putih di terminal memakai warna latar. Setengah atas putih, setengah bawah merah.

### Input dan validasi
Tinggi bendera, angka 1-50. Di luar rentang atau bukan angka, pengguna diminta mengulang.

### Variabel
| Nama | Fungsi |
|------|--------|
| `tinggi` | Jumlah baris bendera |
| `batasPutih` | Jumlah baris putih = `(tinggi + 1) / 2` |
| `i`, `j` | Penghitung baris dan kolom |

### Kode warna ANSI yang dipakai
| Kode | Efek |
|------|------|
| `\033[37;47m` | Teks dan latar putih |
| `\033[31;41m` | Teks dan latar merah |
| `\033[0m` | Mengembalikan warna normal |

### Algoritma
```
baca tinggi
batasPutih = (tinggi + 1) / 2
untuk i = 0 sampai tinggi - 1:
    jika i < batasPutih: nyalakan warna putih
    selain itu:          nyalakan warna merah
    cetak 20 x "  " (40 spasi berlatar warna)
    kembalikan warna normal, pindah baris
```

### Pembagian warna menurut tinggi
| Tinggi | Baris putih | Baris merah |
|--------|-------------|-------------|
| 1 | 1 | 0 |
| 4 | 2 | 2 |
| 5 | 3 | 2 |
| 10 | 5 | 5 |

Jika tinggi ganjil, bagian putih mendapat satu baris lebih banyak karena pembulatan ke atas.

### Catatan
- Di Windows, `aktifkanWarnaANSI()` dipanggil di awal program agar kode warna terbaca. Tanpanya, terminal lama menampilkan teks aneh seperti `[37;47m`.
- Kolom bendera dibuat dari spasi berlatar warna sehingga tampil sebagai balok warna solid.

---

## 4. Author

### Deskripsi
Menampilkan daftar nama dan NIM anggota kelompok.

### Cara kerja
1. `bersihkanLayar()` membersihkan layar.
2. Data dicetak dengan `printf` dalam bingkai judul.
3. `tekanEnter()` menahan tampilan sampai pengguna menekan ENTER, lalu kembali ke menu utama.

Tidak ada input atau perhitungan di program ini.

---

## 5. Exit

### Deskripsi
Menutup program.

### Cara kerja
Saat pengguna memilih 5, `main()` menampilkan "Terima kasih telah menggunakan program ini." Setelah itu kondisi `while (pilihan != 5)` tidak terpenuhi sehingga loop menu berhenti dan program selesai (`return 0`).

---

## 6. Penitipan Hewan

### Deskripsi
Sistem pengelolaan data hewan yang dititipkan, dengan operasi tambah, lihat, ubah, dan hapus (CRUD). Data disimpan ke file sehingga tetap ada setelah program ditutup.

### Struktur data
| Field | Tipe | Isi |
|-------|------|-----|
| `nama` | `char[50]` | Nama hewan (juga dipakai sebagai kunci pencarian) |
| `jenis` | `char[30]` | Jenis hewan |
| `lamaTitip` | `int` | Lama penitipan dalam hari |
| `waktuTitip` | `char[30]` | Waktu data dibuat (otomatis) |
| `terakhirUpdate` | `char[30]` | Waktu perubahan terakhir (otomatis) |

Semua data ditampung di array `daftarHewan[100]`, dengan `jumlahHewan` sebagai penanda jumlah data terisi.

### Fungsi yang terlibat
| Fungsi | Peran |
|--------|-------|
| `muatData()` | Dipanggil sekali di awal program, membaca `data_penitipan.dat` ke array |
| `simpanData()` | Menulis seluruh array ke file, dipanggil setelah tambah, ubah, dan hapus |
| `cariHewan(nama)` | Mencari indeks hewan berdasarkan nama persis, -1 jika tidak ada |
| `tambahData()`, `lihatData()`, `ubahData()`, `hapusData()` | Empat operasi utama |
| `menuPenitipan()` | Submenu 1-5 |

### Cara kerja tiap operasi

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
Mencetak tabel berisi semua data. Format `%-16.16s` membatasi dan merapikan lebar kolom, sehingga nama panjang dipotong dan kolom tetap lurus. Jika data kosong, tampil pesan "Belum ada data penitipan hewan."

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

### Contoh tampilan Lihat Data
```
+----+------------------+----------------+-----------------+---------------------------+---------------------------+
| No | Nama Hewan       | Jenis Hewan    | Lama Titip (hr) | Waktu Titip               | Terakhir Update           |
+----+------------------+----------------+-----------------+---------------------------+---------------------------+
| 1  | Mimi             | Kucing         | 3               | Mon Nov 23 06:00:00 2026  | Mon Nov 23 06:00:00 2026  |
+----+------------------+----------------+-----------------+---------------------------+---------------------------+
```

### Perhitungan biaya
`total = lamaTitip x BIAYA_PER_HARI`. Contoh: 3 hari x Rp20.000 = **Rp60.000**. Perhitungan memakai tipe `long` untuk mencegah luapan angka.

### Penyimpanan file
- Format biner (`fwrite`/`fread`), bukan teks, sehingga tidak bisa dibaca di editor teks.
- Jika file tidak bisa ditulis, muncul "Peringatan: data tidak dapat disimpan ke file." Data tetap ada selama program berjalan, tetapi hilang setelah ditutup. Solusinya: jalankan program dari folder yang boleh ditulis.

### Batasan yang perlu diketahui
- Pencarian nama **peka huruf besar/kecil** ("Mimi" berbeda dari "mimi").
- Jika ada dua hewan bernama sama, yang diubah atau dihapus adalah yang pertama ditemukan.
- Kapasitas maksimum 100 data.

---

## 7. Fungsi Bantu yang Dipakai Bersama

| Fungsi | Dipakai oleh | Peran |
|--------|--------------|-------|
| `bacaAngka(pesan, min, maks)` | Semua menu | Membaca angka dengan validasi rentang. Memakai `fgets` + `strtol` agar input huruf tidak membuat program berulang tanpa henti |
| `bacaTeks(pesan, tujuan, ukuran)` | Rumah Pola, Gunting Batu Kertas, Penitipan | Membaca satu baris teks dan menghapus karakter baris baru |
| `bersihkanLayar()` | Semua menu | `cls` di Windows, `clear` di Linux/Mac |
| `tekanEnter()` | Author, Penitipan | Menahan layar sampai ENTER ditekan |
| `waktuSekarang()` | Penitipan | Mengisi string dengan waktu saat ini |
| `aktifkanWarnaANSI()` | Bendera | Mengaktifkan dukungan warna ANSI di Windows |

---

## 8. Alur Keseluruhan

### Alur utama program
```
main
 ├─ srand(time(NULL))          siapkan pengacak angka
 ├─ aktifkanWarnaANSI()        aktifkan warna (Windows)
 ├─ muatData()                 baca data lama dari data_penitipan.dat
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
1 Rumah Pola
   └─ baca tinggi -> baca bahan -> gambarRumah()
      -> tanya (U = ulang / X = kembali ke menu utama)

2 Gunting Batu Kertas
   └─ loop ronde:
         tampilkan skor -> baca pilihan -> tafsirPilihan()
         -> komputer acak -> hitung hasil -> update skor
      (berhenti saat memilih 9 / X / keluar -> tampilkan skor akhir)

3 Bendera
   └─ baca tinggi -> hitung batasPutih -> cetak baris putih lalu merah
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
- Setiap program menu bersifat mandiri. Setelah selesai, kendali selalu kembali ke menu utama.
- Hanya program **Penitipan Hewan** yang menyimpan data ke file. Program lain hanya memproses input dan menampilkan hasil di layar.