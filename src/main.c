#include <stdio.h>
#include <string.h>

#define MAX_KONTAK 99
#define JML_DEMO 5
#define JML_KATEGORI 8

struct KontakKos {
    char nama[45];
    int jenis;
    char noTelp[20];
    int jamBuka;
    int jamTutup;
};

void buangSisaInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void bacaBaris(char *buf, int ukuran) {
    if (fgets(buf, ukuran, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    char *nl = strchr(buf, '\n');
    if (nl != NULL) *nl = '\0';
    else buangSisaInput();
}

int namaValid(const char *teks) {
    int i = 0;
    while (teks[i] == ' ' || teks[i] == '\t') i++;
    if (teks[i] == '\0') return 0;
    if (teks[i] >= '0' && teks[i] <= '9') return 0;
    for (int j = 0; teks[j] != '\0'; j++) {
        char c = teks[j];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) return 1;
    }
    return 0;
}

const char* labelJenis(int kode) {
    static const char *daftar[JML_KATEGORI + 1] = {
        "-", "Makan", "Apotek", "Klinik", "Darurat",
        "Bantuan", "Transportasi", "Keamanan", "Layanan"
    };
    return (kode >= 1 && kode <= JML_KATEGORI) ? daftar[kode] : "Tidak Diketahui";
}

int mintaJenis(void) {
    int pil = 0;
    while (1) {
        printf("Pilih Jenis Layanan:\n");
        printf("  1. Makan\n  2. Apotek\n  3. Klinik\n  4. Darurat\n");
        printf("  5. Bantuan\n  6. Transportasi\n  7. Keamanan\n  8. Layanan\n");
        printf("Pilihan (1-8): ");
        if (scanf("%d", &pil) != 1) {
            printf("Harus angka 1-8 ya.\n");
            buangSisaInput();
            continue;
        }
        buangSisaInput();
        if (pil >= 1 && pil <= JML_KATEGORI) return pil;
        printf("Pilihan di luar 1-8, coba ulang.\n");
    }
}

int mintaJam(const char *ket) {
    int jam = -1;
    while (1) {
        printf("%s (0-23, 24=24 jam, 0=tengah malam): ", ket);
        if (scanf("%d", &jam) != 1 || jam < 0 || jam > 24) {
            printf("Isi angka 0 sampai 24 saja.\n");
            buangSisaInput();
        } else {
            buangSisaInput();
            return jam;
        }
    }
}

void tampilJam(int buka, int tutup) {
    if (buka == 24 || tutup == 24) printf("24 Jam");
    else printf("%02d:00-%02d:00", buka, tutup);
}

int bobotJamTutup(const struct KontakKos *k) {
    if (k->jamBuka == 24 || k->jamTutup == 24) return 99;
    if (k->jamTutup <= k->jamBuka) return k->jamTutup + 24;
    return k->jamTutup;
}

void lihatSemua(const struct KontakKos arr[], int n) {
    if (n == 0) {
        printf("\nBelum ada kontak di inputmu.\n");
        return;
    }
    printf("\n=== DAFTAR KONTAK INPUT KAMU ===\n");
    printf("%-3s %-18s %-12s %-14s %s\n", "No", "Nama Layanan", "Jenis", "No. Telepon", "Jam");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-3d %-18s %-12s %-14s ", i + 1, arr[i].nama, labelJenis(arr[i].jenis), arr[i].noTelp);
        tampilJam(arr[i].jamBuka, arr[i].jamTutup);
        printf("\n");
    }
}

void tambahData(struct KontakKos arr[], int *n) {
    if (*n >= MAX_KONTAK) {
        printf("\nSudah penuh (%d data).\n", MAX_KONTAK);
        return;
    }
    int idx = *n;
    printf("\n=== TAMBAH KONTAK LAYANAN ===\n");
    while (1) {
        printf("Nama tempat/layanan: ");
        bacaBaris(arr[idx].nama, sizeof(arr[idx].nama));
        if (!namaValid(arr[idx].nama)) printf("Nama harus diawali huruf, jangan angka di depan.\n");
        else break;
    }
    arr[idx].jenis = mintaJenis();
    while (1) {
        printf("Nomor telepon: ");
        bacaBaris(arr[idx].noTelp, sizeof(arr[idx].noTelp));
        if (strlen(arr[idx].noTelp) < 3) printf("Nomor minimal 3 karakter.\n");
        else break;
    }
    arr[idx].jamBuka = mintaJam("Jam buka");
    arr[idx].jamTutup = mintaJam("Jam tutup");
    (*n)++;
    printf("Sip, kontak tersimpan.\n");
}

void hapusData(struct KontakKos arr[], int *n) {
    if (*n == 0) {
        printf("\nBelum ada kontak inputmu yang bisa dihapus.\n");
        return;
    }
    lihatSemua(arr, *n);
    int no = 0;
    printf("\nHapus nomor berapa (1-%d, 0=batal): ", *n);
    if (scanf("%d", &no) != 1) {
        printf("Input harus angka.\n");
        buangSisaInput();
        return;
    }
    buangSisaInput();
    if (no == 0) {
        printf("Batal dihapus.\n");
        return;
    }
    if (no < 1 || no > *n) {
        printf("Nomor tidak ada di daftar.\n");
        return;
    }
    printf("Kontak '%s' sudah dihapus.\n", arr[no - 1].nama);
    for (int i = no - 1; i < *n - 1; i++) arr[i] = arr[i + 1];
    (*n)--;
}

void tampilDemo(const struct KontakKos demo[], int nDemo) {
    printf("\n=== CONTOH DEMONSTRASI (5 DATA) ===\n");
    printf("%-3s %-18s %-12s %-14s %s\n", "No", "Nama Layanan", "Jenis", "No. Telepon", "Jam");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < nDemo; i++) {
        printf("%-3d %-18s %-12s %-14s ", i + 1, demo[i].nama, labelJenis(demo[i].jenis), demo[i].noTelp);
        tampilJam(demo[i].jamBuka, demo[i].jamTutup);
        printf("\n");
    }
}

void urutJamTutup(struct KontakKos arr[], int n) {
    if (n == 0) {
        printf("\nBelum ada kontak inputmu buat diurutin.\n");
        return;
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (bobotJamTutup(&arr[j]) > bobotJamTutup(&arr[j + 1])) {
                struct KontakKos tukar = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tukar;
            }
        }
    }
    printf("\nDiurutkan dari jam tutup paling awal:\n");
    lihatSemua(arr, n);
}

int lagiBuka(int buka, int tutup, int jamCek) {
    if (buka == 24 || tutup == 24) return 1;
    if (buka == tutup) return 0;
    if (buka < tutup) return (jamCek >= buka && jamCek < tutup);
    return (jamCek >= buka || jamCek < tutup);
}

void cariJenisDanJam(const struct KontakKos arr[], int n) {
    if (n == 0) {
        printf("\nBelum ada kontak inputmu buat dicari.\n");
        return;
    }
    printf("\n=== CARI KONTAK PER JENIS ===\n");
    int cari = mintaJenis(), jamCek = -1, ketemu = 0;
    while (1) {
        printf("Cek buka di jam berapa (0-23): ");
        if (scanf("%d", &jamCek) != 1 || jamCek < 0 || jamCek > 23) {
            printf("Jam harus 0 sampai 23.\n");
            buangSisaInput();
        } else {
            buangSisaInput();
            break;
        }
    }
    printf("\nHasil '%s' jam %02d:00:\n", labelJenis(cari), jamCek);
    printf("%-3s %-18s %-14s %-12s %s\n", "No", "Nama Layanan", "No. Telepon", "Jam", "Status");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        if (arr[i].jenis == cari) {
            int buka = lagiBuka(arr[i].jamBuka, arr[i].jamTutup, jamCek);
            printf("%-3d %-18s %-14s ", ketemu + 1, arr[i].nama, arr[i].noTelp);
            tampilJam(arr[i].jamBuka, arr[i].jamTutup);
            printf("  [%s]\n", buka ? "BUKA" : "TUTUP");
            ketemu++;
        }
    }
    if (ketemu == 0) printf("Belum ada kontak jenis %s.\n", labelJenis(cari));
    else printf("------------------------------------------------------------------\nKetemu %d kontak jenis %s.\n", ketemu, labelJenis(cari));
}

int main(void) {
    struct KontakKos demo[JML_DEMO] = {
        {"Warmindo Mas Budi", 1, "081234567890", 8, 23},
        {"Apotek Sehat Jaya", 2, "085678901234", 7, 22},
        {"Ambulans & IGD Kota", 4, "119", 24, 24},
        {"Nasi Goreng Malam", 1, "087811223344", 18, 2},
        {"Tukang Kunci Kos", 5, "081998877665", 24, 24}
    };
    struct KontakKos katalog[MAX_KONTAK];
    int jml = 0, menu = 0;
    do {
        printf("\n=== KATALOG KONTAK & LAYANAN DARURAT KOS ===\n");
        printf("Data Input Kamu : %d / %d (Contoh Demo: %d)\n------------------------------------------------------\n", jml, MAX_KONTAK, JML_DEMO);
        printf("1. Tambah Kontak\n2. Tampilkan Semua Kontak\n3. Contoh Demonstrasi\n");
        printf("4. Urutkan Berdasarkan Jam Tutup\n5. Cari Berdasarkan Jenis & Cek Jam\n6. Hapus Kontak\n7. Keluar\n");
        printf("Pilih menu (1-7): ");
        if (scanf("%d", &menu) != 1) {
            printf("Masukkan angka ya.\n");
            buangSisaInput();
            menu = 0;
            continue;
        }
        buangSisaInput();
        switch (menu) {
            case 1: tambahData(katalog, &jml); break;
            case 2: lihatSemua(katalog, jml); break;
            case 3: tampilDemo(demo, JML_DEMO); break;
            case 4: urutJamTutup(katalog, jml); break;
            case 5: cariJenisDanJam(katalog, jml); break;
            case 6: hapusData(katalog, &jml); break;
            case 7: printf("Selesai, sampai jumpa.\n"); break;
            default: printf("Pilih 1 sampai 7 saja.\n");
        }
    } while (menu != 7);
    return 0;
}