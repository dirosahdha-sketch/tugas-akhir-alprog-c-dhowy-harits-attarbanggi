# Catatan Proses

## Ringkasan per tahap

| Tahap | Pekerjaan | Kendala / keputusan | Perubahan |
|---|---|---|---|
| 1. Ide dan rancangan | Menentukan masalah (prioritas belajar UAS), rumus UAS dibutuhkan, struct, daftar fungsi, flowchart | Keputusan: nilai UAS tidak diminta sebagai input karena itu yang dicari; basis data berupa array struct | Rancangan awal |
| 2. Draf kode dan perbaikan dasar (v1 sampai v3) | Menulis struct dan input mata kuliah, menghitung nilai per komponen | Nilai tercetak 0; variabel `i` tertimpa di loop tugas; bobot UAS masuk ke `bobotUTS`; hasil kehadiran masuk ke field UTS | `%d` menjadi `%.2f`; loop dalam memakai `j`; field diperbaiki (cuplikan 1) |
| 3. Validasi input (v4) | Membuat `inputAngka` dengan `while`; cek total bobot 100 | Pertanyaan harus dijawab dua kali karena `scanf` lama tidak dihapus; `totalBobot` tidak di-reset untuk mata kuliah ke-2. Keputusan: kode dibuat lebih sederhana agar mudah dipahami | `scanf` diganti `inputAngka`; `totalBobot = 0` di awal tiap mata kuliah |
| 4. Kebutuhan UAS (v5 dan v6) | Menghapus input nilai UAS, menambah tabel predikat dan loop pencarian predikat | Isi `namaGrade` bercampur kutip satu dan dua (`'E'`) | Semua isi memakai kutip dua; `nilaiSementara`, `uasDibutuhkan`, `indeksGrade` ditambahkan ke struct |
| 5. Sorting dan filtering (v7 dan v8) | Bubble sort `urutkanPrioritas`; rekap nilai di bawah 60 | Keputusan: searching nama diganti filtering karena yang dibutuhkan rekap semua nilai yang kurang; batas tetap 60 lewat `TARGET_KOMPONEN` | Fungsi `urutkanPrioritas` dan `tampilRekap` |
| 6. Menu dan pencarian (v9 dan v10) | Menu berulang sampai pilih keluar; pencarian nama dengan `strcmp` | Menu 1 hanya menambah satu mata kuliah per pilihan. Keputusan: pencarian cukup cocok persis; versi yang mengabaikan huruf besar-kecil dibatalkan karena terlalu rumit | Menu 1 menanyakan jumlah lalu mengulang input; fungsi `cariMataKuliah` |
| 7. Detail menu 4 (v11) | Hasil pencarian menampilkan nilai komponen dan rekap mata kuliah itu | Keputusan: rekap satu mata kuliah memakai ulang `tampilRekap` agar tidak menulis kode filter dua kali | Fungsi `tampilNilai`; pemanggilan `tampilRekap(&matakul[posisi], 1, TARGET_KOMPONEN)` |
| 8. Uji dan debug akhir | Menjalankan sembilan data uji, termasuk kasus tepi; skala predikat diganti A 90, B 80, C 60, D 40 | Dua kegagalan: angka berkoma terpotong; kebutuhan UAS 160 tampil seolah mungkin (lihat `pengujian.md` no. 9 dan 10) | `inputAngka` dan `tampilHasil` diperbaiki (cuplikan 2 dan 3) |

## Cuplikan sebelum dan sesudah

**1. Nilai tercetak 0 (tahap 2)**

Sebelum:
```c
printf("Nilai UTS : %d\n", bobotSatuNilai(matakul[i].nilaiUTS, matakul[i].bobotUTS));
```
Sesudah:
```c
printf("Nilai UTS : %.2f\n", bobotSatuNilai(matakul[i].nilaiUTS, matakul[i].bobotUTS));
```
Penyebab: fungsi mengembalikan `float`, tetapi `%d` untuk bilangan bulat.

**2. Angka berkoma terpotong (tahap 8)**

Sebelum: `59,99` terbaca sebagai 59 dan sisa `,99` dibuang.
```c
hasil = scanf("%f", &nilai);
while (hasil != 1 || nilai < min || nilai > max) { ... }
while (getchar() != '\n');
```
Sesudah: setelah angka, satu karakter diperiksa; selain Enter (atau spasi) ditolak.
```c
hasil = scanf("%f", &nilai);
c = getchar();
while (c == ' ') { c = getchar(); }
while (hasil != 1 || c != '\n' || nilai < min || nilai > max) { ... }
```

**3. Kebutuhan UAS di atas 100 (tahap 8)**

Sebelum: `nol` menampilkan "butuh UAS 160.00 untuk predikat D".

Sesudah: cabang baru di awal `tampilHasil`:
```c
if (m.uasDibutuhkan > 100) {
    printf("Predikat %s pun tidak mungkin dicapai: butuh UAS %.2f, sedangkan nilai maksimal 100.\n",
           namaGrade[g], m.uasDibutuhkan);
}
```