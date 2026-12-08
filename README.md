# Katalog Kontak & Layanan Darurat Kost

| | |
|---|---|
| **Nama** | Aldo Rafalino |
| **Kelas** | MKB 1A, Algoritma dan Pemrograman Bahasa C |

---

## Daftar Isi
1. [Ringkasan Proyek](#1-ringkasan-proyek)
2. [Fitur dan Pemetaan Konsep](#2-fitur-dan-pemetaan-konsep)
3. [Lingkungan, Kompilasi, dan Cara Menjalankan](#3-lingkungan-kompilasi-dan-cara-menjalankan)
4. [Contoh Penggunaan (Hasil Uji Tiap Menu)](#4-contoh-penggunaan-hasil-uji-tiap-menu)
5. [Dokumen dan Link](#5-dokumen-dan-link)
6. [Video Presentasi](#6-video-presentasi)
7. [Keterbatasan Program](#7-keterbatasan-program)
8. [Sumber Pustaka dan Kode](#8-sumber-pustaka-dan-kode)

---

## 1. Ringkasan Proyek

**Masalah.** Nomor penting seperti apotek, ambulans, klinik, dan tempat makan malam biasanya hanya ada di chat atau diingat-ingat. Saat anak kost lapar tengah malam atau tiba-tiba sakit, mereka baru mencari satu per satu, dan sering kali tempatnya ternyata sudah tutup.

**Calon pengguna.** Mahasiswa/anak kost yang perlu cepat menemukan tempat yang **masih buka**, terutama malam hari atau saat kondisi mendesak.

**Solusi.** Program terminal berbahasa C untuk menyimpan kontak layanan (nama, jenis, nomor telepon, jam buka, jam tutup), mengurutkannya berdasarkan jam tutup, dan mencari kontak per jenis beserta status **BUKA/TUTUP** pada jam yang dicek. Layanan 24 jam dan tempat yang tutup lewat tengah malam (misalnya 18:00-02:00) ikut ditangani.

**Batasan.**
- Hanya berjalan di terminal, tanpa GUI.
- Tanpa database/file: data hanya ada selama program berjalan.
- Nomor telepon tidak diverifikasi.
- Tidak terhubung ke peta.

---

## 2. Fitur dan Pemetaan Konsep

### Menu program

| Menu | Fitur | Keterangan |
|:--:|---|---|
| 1 | Tambah Kontak | Input nama, jenis (1-8), nomor telepon, jam buka, jam tutup, semuanya divalidasi. Maksimal 99 data. |
| 2 | Tampilkan Semua Kontak | Menampilkan data input pengguna dalam tabel. |
| 3 | Contoh Demonstrasi | Menampilkan 5 data contoh bawaan program. |
| 4 | Urutkan Berdasarkan Jam Tutup | Bubble Sort dari jam tutup paling awal. |
| 5 | Cari Berdasarkan Jenis & Cek Jam | Linear Search per jenis, lalu status BUKA/TUTUP. |
| 6 | Hapus Kontak | Menghapus kontak berdasarkan nomor (0 = batal). |
| 7 | Keluar | Mengakhiri program. |

### Pemetaan konsep

| Konsep | Lokasi di `src/main.c` | Penjelasan |
|---|---|---|
| **Fungsi** | 15 fungsi + `main` (lihat tabel di bawah) | Program dibagi per tugas supaya mudah dibaca dan diuji. |
| **Array of struct** | `struct KontakKos`, `katalog[MAX_KONTAK]` dan `demo[JML_DEMO]` di `main` | Tiap kontak menyimpan `nama`, `jenis`, `noTelp`, `jamBuka`, `jamTutup`. Kapasitas 99 data ditambah 5 data demo. |
| **Sorting** | `urutJamTutup()` dan `bobotJamTutup()` | Bubble Sort menaik. Jam tutup lewat tengah malam dihitung jam + 24, layanan 24 jam diberi bobot 99. |
| **Searching** | `cariJenisDanJam()` dan `lagiBuka()` | Linear Search menyapu seluruh array dan mengambil semua kontak berjenis sama. `lagiBuka` menentukan BUKA/TUTUP. |

### Daftar fungsi

| No | Fungsi | Tugas |
|:--:|---|---|
| 1 | `buangSisaInput` | Membuang sisa ketikan di buffer setelah `scanf`. |
| 2 | `bacaBaris` | Membaca satu baris teks (beserta spasi) dengan `fgets` dan membuang `\n`. |
| 3 | `namaValid` | Memeriksa nama: tidak kosong, tidak diawali angka, memuat huruf. |
| 4 | `labelJenis` | Mengubah kode jenis (1-8) menjadi teks, misalnya 2 menjadi "Apotek". |
| 5 | `mintaJenis` | Meminta jenis layanan sampai input 1-8. |
| 6 | `mintaJam` | Meminta jam (0-24) dan menolak input tidak valid. |
| 7 | `tampilJam` | Mencetak rentang jam atau "24 Jam". |
| 8 | `bobotJamTutup` | Menghitung bobot jam tutup sebagai kunci pengurutan. |
| 9 | `lihatSemua` | Mencetak seluruh kontak dalam tabel. |
| 10 | `tambahData` | Menambah satu kontak ke array. |
| 11 | `hapusData` | Menghapus kontak dan menggeser data sesudahnya. |
| 12 | `tampilDemo` | Menampilkan 5 data contoh bawaan. |
| 13 | `urutJamTutup` | Mengurutkan kontak dengan Bubble Sort. |
| 14 | `lagiBuka` | Menentukan buka/tutup, termasuk jam yang melewati tengah malam. |
| 15 | `cariJenisDanJam` | Mencari kontak per jenis dan menandai status BUKA/TUTUP. |

### Jenis layanan

| Kode | Jenis | Kode | Jenis |
|:--:|---|:--:|---|
| 1 | Makan | 5 | Bantuan |
| 2 | Apotek | 6 | Transportasi |
| 3 | Klinik | 7 | Keamanan |
| 4 | Darurat | 8 | Layanan |

### Aturan jam
- Jam bernilai **0-23**, atau **24** untuk layanan 24 jam.
- Jam buka lebih besar dari jam tutup berarti tutup lewat tengah malam (buka 18, tutup 2 = 18:00-02:00).
- Jam buka sama dengan jam tutup dianggap **tutup**.
- Jam tutup tidak ikut dihitung buka (08:00-23:00 berarti tutup tepat pukul 23:00).

---

## 3. Lingkungan, Kompilasi, dan Cara Menjalankan

**Lingkungan pengujian**
- Compiler: gcc (Rev3, Built by MSYS2 project) 16.2
- Sistem operasi: Windows 11
- Editor: VS Code

```

**Kompilasi** (dari folder utama repo)
```bash
gcc src/main.c -o program -Wall
```

**Menjalankan**
```powershell
.\program.exe
```

Kompilasi dengan `-Wall` selesai tanpa warning.

---

## 4. Contoh Penggunaan (Hasil Uji Tiap Menu)

Semua keluaran di bawah adalah hasil asli program (ketikan pengguna tampil setelah tanda `:`). Header menu utama dihilangkan agar singkat.

### Ringkasan hasil uji

| Menu | Skenario yang diuji | Hasil |
|:--:|---|:--:|
| 1 | Tambah kontak; nama diawali angka, jenis 9, nomor 2 karakter, jam 25 ditolak lalu diulang | Lulus |
| 2 | Data kosong dan data berisi | Lulus |
| 3 | Menampilkan 5 data demo | Lulus |
| 4 | Urut jam tutup (termasuk 18:00-02:00 dan 24 jam) | Lulus |
| 5 | Cari jenis Makan pada jam 01:00 dan jam 12:00 | Lulus |
| 6 | Hapus kontak nomor 2 | Lulus |
| 7 | Keluar | Lulus |
| - | Menu tidak valid (8 dan `abc`) | Lulus |

### Menu 2 saat data masih kosong
```text
Pilih menu (1-7): 2

Belum ada kontak di inputmu.
```

### Menu 1: Tambah Kontak (dengan validasi)
Nama `123 Warung` ditolak, jenis `9` ditolak, nomor `12` ditolak, jam buka `25` ditolak, lalu semuanya diulang sampai valid.

```text
Pilih menu (1-7): 1

=== TAMBAH KONTAK LAYANAN ===
Nama tempat/layanan: 123 Warung
Nama harus diawali huruf, jangan angka di depan.
Nama tempat/layanan: Nasi Goreng Malam
Pilih Jenis Layanan:
  1. Makan
  2. Apotek
  3. Klinik
  4. Darurat
  5. Bantuan
  6. Transportasi
  7. Keamanan
  8. Layanan
Pilihan (1-8): 9
Pilihan di luar 1-8, coba ulang.
Pilih Jenis Layanan:
  1. Makan
  2. Apotek
  3. Klinik
  4. Darurat
  5. Bantuan
  6. Transportasi
  7. Keamanan
  8. Layanan
Pilihan (1-8): 1
Nomor telepon: 12
Nomor minimal 3 karakter.
Nomor telepon: 087811223344
Jam buka (0-23, 24=24 jam, 0=tengah malam): 25
Isi angka 0 sampai 24 saja.
Jam buka (0-23, 24=24 jam, 0=tengah malam): 18
Jam tutup (0-23, 24=24 jam, 0=tengah malam): 2
Sip, kontak tersimpan.
```

Tiga kontak lain ditambahkan dengan cara yang sama (Warmindo Mas Budi, Apotek Sehat Jaya, Ambulans IGD 24 jam).

### Menu 2: Tampilkan Semua Kontak
```text
Pilih menu (1-7): 2

=== DAFTAR KONTAK INPUT KAMU ===
No  Nama Layanan       Jenis        No. Telepon    Jam
------------------------------------------------------------------
1   Nasi Goreng Malam  Makan        087811223344   18:00-02:00
2   Warmindo Mas Budi  Makan        081234567890   08:00-23:00
3   Apotek Sehat Jaya  Apotek       085678901234   07:00-22:00
4   Ambulans IGD       Darurat      119            24 Jam
```

### Menu 3: Contoh Demonstrasi
```text
Pilih menu (1-7): 3

=== CONTOH DEMONSTRASI (5 DATA) ===
No  Nama Layanan       Jenis        No. Telepon    Jam
------------------------------------------------------------------
1   Warmindo Mas Budi  Makan        081234567890   08:00-23:00
2   Apotek Sehat Jaya  Apotek       085678901234   07:00-22:00
3   Ambulans & IGD Kota Darurat      119            24 Jam
4   Nasi Goreng Malam  Makan        087811223344   18:00-02:00
5   Tukang Kunci Kos   Bantuan      081998877665   24 Jam
```

### Menu 4: Urutkan Berdasarkan Jam Tutup
Urutan tutup: 22:00, 23:00, 02:00 (dihitung 26), lalu 24 jam (dihitung 99).

```text
Pilih menu (1-7): 4

Diurutkan dari jam tutup paling awal:

=== DAFTAR KONTAK INPUT KAMU ===
No  Nama Layanan       Jenis        No. Telepon    Jam
------------------------------------------------------------------
1   Apotek Sehat Jaya  Apotek       085678901234   07:00-22:00
2   Warmindo Mas Budi  Makan        081234567890   08:00-23:00
3   Nasi Goreng Malam  Makan        087811223344   18:00-02:00
4   Ambulans IGD       Darurat      119            24 Jam
```

### Menu 5: Cari Berdasarkan Jenis & Cek Jam
**Jam 01:00.** Warmindo sudah tutup, Nasi Goreng Malam (18:00-02:00) masih buka.

```text
Pilih menu (1-7): 5

=== CARI KONTAK PER JENIS ===
Pilih Jenis Layanan:
  1. Makan
  2. Apotek
  3. Klinik
  4. Darurat
  5. Bantuan
  6. Transportasi
  7. Keamanan
  8. Layanan
Pilihan (1-8): 1
Cek buka di jam berapa (0-23): 1

Hasil 'Makan' jam 01:00:
No  Nama Layanan       No. Telepon    Jam          Status
------------------------------------------------------------------
1   Warmindo Mas Budi  081234567890   08:00-23:00  [TUTUP]
2   Nasi Goreng Malam  087811223344   18:00-02:00  [BUKA]
------------------------------------------------------------------
Ketemu 2 kontak jenis Makan.
```

**Jam 12:00.** Hasilnya terbalik.

```text
Pilih menu (1-7): 5

=== CARI KONTAK PER JENIS ===
Pilih Jenis Layanan:
  1. Makan
  2. Apotek
  3. Klinik
  4. Darurat
  5. Bantuan
  6. Transportasi
  7. Keamanan
  8. Layanan
Pilihan (1-8): 1
Cek buka di jam berapa (0-23): 12

Hasil 'Makan' jam 12:00:
No  Nama Layanan       No. Telepon    Jam          Status
------------------------------------------------------------------
1   Warmindo Mas Budi  081234567890   08:00-23:00  [BUKA]
2   Nasi Goreng Malam  087811223344   18:00-02:00  [TUTUP]
------------------------------------------------------------------
Ketemu 2 kontak jenis Makan.
```

### Menu 6: Hapus Kontak
```text
Pilih menu (1-7): 6

=== DAFTAR KONTAK INPUT KAMU ===
No  Nama Layanan       Jenis        No. Telepon    Jam
------------------------------------------------------------------
1   Apotek Sehat Jaya  Apotek       085678901234   07:00-22:00
2   Warmindo Mas Budi  Makan        081234567890   08:00-23:00
3   Nasi Goreng Malam  Makan        087811223344   18:00-02:00
4   Ambulans IGD       Darurat      119            24 Jam

Hapus nomor berapa (1-4, 0=batal): 2
Kontak 'Warmindo Mas Budi' sudah dihapus.
```

### Menu 7 dan input menu tidak valid
```text
Pilih menu (1-7): 8
Pilih 1 sampai 7 saja.
```

```text
Pilih menu (1-7): abc
Masukkan angka ya.
```

```text
Pilih menu (1-7): 7
Selesai, sampai jumpa.
```

---

## 5. Dokumen dan Link

| Dokumen | Link file |
|---|---|
| Usulan masalah | [docs/usulan-masalah.pdf](docs/Usulan Masalah.pdf) |
| Rancangan | [docs/rancangan.pdf](docs/Rancangan dan Progress (1).pdf) |
| Laporan | [docs/laporan.pdf](docs/Laporan Akhir.pdf) |
| Pengujian | [docs/pengujian.pdf](docs/Pengujian Program.pdf) |
| Catatan proses | [docs/catatan-proses.pdf](docs/Catatan Progres.pdf) |
| Pernyataan penggunaan AI | [docs/penggunaan-ai.pdf](docs/Penggunaan ai.pdf) |

## 6. Video Presentasi

[Tonton video presentasi](LINK_VIDEO)

---

## 7. Keterbatasan Program

- Data hilang saat program ditutup (tidak ada penyimpanan ke file/database).
- Kapasitas maksimal 99 kontak.
- Jam hanya dalam satuan jam penuh (tanpa menit) dan tidak membedakan hari kerja/libur.
- Nomor telepon tidak diverifikasi (hanya dicek minimal 3 karakter).
- Nama lebih dari 18 karakter membuat kolom tabel bergeser (terlihat pada "Ambulans & IGD Kota" di menu 3).
- Data demo terpisah dari data input pengguna dan tidak ikut diurutkan atau dicari.
- Antarmuka hanya terminal dan tidak terhubung ke peta.

## 8. Sumber Pustaka dan Kode

- Pustaka standar C: `stdio.h` dan `string.h` (`printf`, `scanf`, `fgets`, `strchr`, `strlen`).
- Penggunaan AI dijelaskan di [Pernyataan Penggunaan AI](docs/Penggunaan ai.pdf).
