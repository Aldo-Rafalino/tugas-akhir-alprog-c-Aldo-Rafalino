# Katalog Kontak & Layanan Darurat Kost

**Nama:** Aldo Rafalino
**Kelas:** MKB 1A, Algoritma dan Pemrograman Bahasa C
**Jenis tugas:** Tugas Akhir Individu

---

## 1. Ringkasan Proyek

### Masalah
Nomor penting seperti apotek, ambulans, klinik, dan tempat makan malam biasanya hanya ada di chat atau diingat-ingat. Saat anak kost lapar tengah malam atau tiba-tiba sakit, mereka baru mencari satu per satu. Sering kali setelah nomornya ketemu, atau setelah sampai di lokasi, ternyata tempatnya sudah tutup.

### Calon Pengguna
Mahasiswa/anak kost yang perlu cepat menemukan tempat yang **masih buka**, terutama malam hari atau saat kondisi mendesak.

### Solusi
Program terminal berbahasa C yang menyimpan kontak layanan (nama, jenis, nomor telepon, jam buka, dan jam tutup), mengurutkannya berdasarkan jam tutup, dan mencari kontak per jenis layanan beserta status **BUKA/TUTUP** pada jam yang dicek. Layanan 24 jam dan tempat yang tutup lewat tengah malam (misalnya 18:00-02:00) ikut ditangani.

### Batasan
- Berjalan di terminal saja, tanpa GUI.
- Tidak memakai database/file: data hanya tersimpan selama program berjalan.
- Tidak memverifikasi nomor telepon.
- Tidak terhubung ke peta.

---

## 2. Daftar Fitur dan Pemetaan Konsep

### Menu Program

| Menu | Fitur | Keterangan |
|---|---|---|
| 1 | Tambah Kontak | Input nama, jenis (1-8), nomor telepon, jam buka, dan jam tutup dengan validasi. Maksimal 99 data. |
| 2 | Tampilkan Semua Kontak | Menampilkan data input pengguna dalam bentuk tabel. |
| 3 | Contoh Demonstrasi | Menampilkan 5 data contoh bawaan program. |
| 4 | Urutkan Berdasarkan Jam Tutup | Bubble Sort dari jam tutup paling awal. |
| 5 | Cari Berdasarkan Jenis & Cek Jam | Linear Search per jenis, lalu status BUKA/TUTUP. |
| 6 | Hapus Kontak | Menghapus kontak berdasarkan nomor di daftar (0 = batal). |
| 7 | Keluar | Mengakhiri program. |

### Pemetaan Konsep

| Konsep | Lokasi di Kode | Penjelasan |
|---|---|---|
| **Fungsi** | 15 fungsi + `main` (tabel di bawah) | Program dibagi per tugas agar mudah dibaca dan diuji. |
| **Array of struct** | `struct KontakKos`, `katalog[MAX_KONTAK]` dan `demo[JML_DEMO]` di `main` | Setiap kontak menyimpan `nama`, `jenis`, `noTelp`, `jamBuka`, `jamTutup`. Kapasitas 99 data, ditambah 5 data demo. |
| **Sorting** | `urutJamTutup()` dan `bobotJamTutup()` | Bubble Sort menaik dengan kunci bobot jam tutup. Jam tutup lewat tengah malam dihitung jam + 24, layanan 24 jam diberi bobot 99. |
| **Searching** | `cariJenisDanJam()` dan `lagiBuka()` | Linear Search menyapu seluruh array dan mengambil semua kontak yang jenisnya cocok. `lagiBuka` menentukan status BUKA/TUTUP. |

### Daftar Fungsi

| No | Fungsi | Tugas |
|---|---|---|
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

### Jenis Layanan

| Kode | Jenis | Kode | Jenis |
|---|---|---|---|
| 1 | Makan | 5 | Bantuan |
| 2 | Apotek | 6 | Transportasi |
| 3 | Klinik | 7 | Keamanan |
| 4 | Darurat | 8 | Layanan |

### Aturan Jam
- Jam bernilai **0-23**, atau **24** untuk layanan 24 jam.
- Jam buka lebih besar dari jam tutup berarti tutup lewat tengah malam (contoh buka 18, tutup 2 = 18:00-02:00).
- Jam buka sama dengan jam tutup dianggap **tutup**.
- Jam tutup tidak ikut dihitung buka (08:00-23:00 berarti tutup tepat pukul 23:00).

---

## 3. Lingkungan, Kompilasi, dan Cara Menjalankan

### Lingkungan Pengujian
- Bahasa: C
- Compiler: `ISI_COMPILER` (contoh: GCC versi `ISI_VERSI`)
- Sistem operasi: `ISI_OS` (contoh: Windows 11 / Ubuntu)
- Editor: `ISI_EDITOR` (contoh: VS Code)

### Perintah Kompilasi
```bash
gcc ISI_NAMA_FILE.c -o katalog_kos
```

### Cara Menjalankan
```bash
# Linux / macOS
./katalog_kos

# Windows
katalog_kos.exe
```

### Contoh Penggunaan
Menambah kontak lalu mencari tempat makan yang buka pada jam 1 malam:

```text
=== KATALOG KONTAK & LAYANAN DARURAT KOS ===
Pilih menu (1-7): 1

=== TAMBAH KONTAK LAYANAN ===
Nama tempat/layanan: Nasi Goreng Malam
Pilih Jenis Layanan: ...
Pilihan (1-8): 1
Nomor telepon: 087811223344
Jam buka (0-23, 24=24 jam, 0=tengah malam): 18
Jam tutup (0-23, 24=24 jam, 0=tengah malam): 2
Sip, kontak tersimpan.

Pilih menu (1-7): 5
Pilihan (1-8): 1
Cek buka di jam berapa (0-23): 1

Hasil 'Makan' jam 01:00:
No  Nama Layanan       No. Telepon    Jam          Status
------------------------------------------------------------------
1   Nasi Goreng Malam  087811223344   18:00-02:00  [BUKA]
------------------------------------------------------------------
Ketemu 1 kontak jenis Makan.
```

### Data Contoh Bawaan (Menu 3)

| Nama | Jenis | Telepon | Jam |
|---|---|---|---|
| Warmindo Mas Budi | Makan | 081234567890 | 08:00-23:00 |
| Apotek Sehat Jaya | Apotek | 085678901234 | 07:00-22:00 |
| Ambulans & IGD Kota | Darurat | 119 | 24 Jam |
| Nasi Goreng Malam | Makan | 087811223344 | 18:00-02:00 |
| Tukang Kunci Kos | Bantuan | 081998877665 | 24 Jam |

---

## 4. Dokumen dan Link

| Dokumen | Link |
|---|---|
| Usulan Masalah | [Usulan_Masalah.pdf](LINK_FILE_USULAN) |
| Rancangan | [Rancangan](LINK_FILE_RANCANGAN) |
| Laporan Akhir | [Laporan_Akhir.pdf](LINK_FILE_LAPORAN) |
| Pengujian | [Pengujian](LINK_FILE_PENGUJIAN) |
| Catatan Proses | [Catatan Proses](LINK_FILE_CATATAN) |
| Pernyataan Penggunaan AI | [Penggunaan AI](LINK_FILE_PENGGUNAAN_AI) |

## 5. Video Presentasi

[Tonton video presentasi](LINK_VIDEO)

---

## 6. Keterbatasan Program

- Data hilang saat program ditutup (tidak ada penyimpanan ke file/database).
- Kapasitas maksimal 99 kontak.
- Jam hanya dalam satuan jam penuh (tanpa menit) dan tidak membedakan hari kerja/libur.
- Nomor telepon tidak diverifikasi (hanya dicek minimal 3 karakter).
- Data demo terpisah dari data input pengguna.
- Antarmuka hanya terminal dan tidak terhubung ke peta.

## 7. Sumber Pustaka dan Kode

- Pustaka standar C: `stdio.h` dan `string.h` (`printf`, `scanf`, `fgets`, `strchr`, `strlen`).
- `ISI_SUMBER_LAIN` (buku/situs/materi kuliah yang kamu pakai, termasuk bagaimana kamu memakainya).
- Penggunaan AI dijelaskan di [Pernyataan Penggunaan AI](LINK_FILE_PENGGUNAAN_AI).
