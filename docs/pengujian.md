# Pengujian

**Terakhir diperbarui:** 6 Desember 2026

> Kolom **Hasil aktual** dan **Status** diisi sendiri setelah menjalankan program. Kolom **Output diharapkan** adalah hasil hitungan manual sebagai pembanding.

## 1. Lingkungan Pengujian

| Item | Keterangan |
|---|---|
| Bahasa | C |
| Compiler / OS | [ISI] |
| Perintah kompilasi | `gcc -Wall -Wextra -o uas main.c` |
| Syarat lulus kompilasi | tanpa warning |

## 2. Data Uji

### Data A: satu mata kuliah, tiga komponen

| Item | Nilai |
|---|---|
| Nama | Algoritma Pemrograman |
| Bobot UTS / Tugas / Kehadiran / UAS | 25 / 20 / 10 / 45 |
| Nilai UTS | 60 |
| Nilai tugas (2 buah) | 70 dan 90 |
| Nilai kehadiran | 100 |

Perhitungan manual: UTS 60×25% = 15,00; tugas rata-rata 80 × 20% = 16,00; kehadiran 100×10% = 10,00. **Nilai sementara tanpa UAS = 41,00.**

### Data B: uji nilai akhir (UAS sudah diketahui)

Bobot UTS 30, Tugas 20, Kehadiran 10, UAS 40. Nilai UTS 90, UAS 90, satu tugas bernilai 90, kehadiran 100.
Perhitungan manual: 27,00 + 36,00 + 18,00 + 10,00 = **91,00**.

### Data C: tiga mata kuliah untuk uji kebutuhan UAS dan sorting (langkah selanjutnya)

Skala yang dipakai pada contoh: A ≥ 85, A- ≥ 80, B+ ≥ 75 (ganti sesuai skala kampus).

| Matkul | Komponen (bobot/nilai) | Bobot UAS | Nilai sementara | Target dan UAS dibutuhkan |
|---|---|---|---|---|
| Algoritma | Tugas 20/80, Kuis 15/70, UTS 25/60 | 40 | 41,50 | A mustahil (108,75); **A- butuh 96,25** |
| Basis Data | Tugas 30/90, UTS 40/85 | 30 | 61,00 | **A butuh 80,00** |
| Statistika | Tugas 50/100 | 50 | 50,00 | **A butuh 70,00** |

Urutan prioritas yang benar: Algoritma (96,25), Basis Data (80,00), Statistika (70,00).

## 3. Kasus Uji

### 3.1 Validasi input

| ID | Skenario | Input | Output diharapkan | Hasil aktual | Status |
|---|---|---|---|---|---|
| V1 | Nama kosong | langsung Enter | ditolak, diminta ulang | | ☐ |
| V2 | Angka berisi huruf | `abc` | ditolak, tidak macet | | ☐ |
| V3 | Angka di luar rentang | `150` dan `-5` | ditolak | | ☐ |
| V4 | Angka bercampur huruf | `12abc` | ditolak | | ☐ |
| V5 | Angka desimal valid | `85.5` | diterima | | ☐ |
| V6 | Total bobot kurang | bobot 25/20/10/40 (total 95) | ditolak, bobot ditanya ulang | | ☐ |
| V7 | Total bobot tepat | bobot 30/20/10/40 | diterima | | ☐ |
| V8 | Jumlah tugas melebihi batas | `11` | ditolak | | ☐ |
| V9 | Nama mata kuliah berspasi | `Basis Data` | tersimpan utuh, tidak memotong input berikutnya | | ☐ |

### 3.2 Perhitungan

| ID | Skenario | Input | Output diharapkan | Hasil aktual | Status |
|---|---|---|---|---|---|
| H1 | Rapor Data A | lihat Data A | UTS 15,00; Tugas 16,00 (rata-rata 80,00); Kehadiran 10,00; sementara 41,00 | | ☐ |
| H2 | Nilai akhir Data B | lihat Data B | UTS 27,00; UAS 36,00; Tugas 18,00; Kehadiran 10,00; akhir 91,00 | | ☐ |
| H3 | Tiga nilai tugas | tugas 80, 90, 100, bobot 20 | nilai tugas 18,00 (rata-rata 90,00) | | ☐ |
| H4 | Satu nilai tugas | tugas 90, bobot 20 | 18,00 | | ☐ |

### 3.3 Fitur berikutnya (belum dikerjakan)

| ID | Skenario | Output diharapkan | Status |
|---|---|---|---|
| K1 | Kebutuhan UAS Data C | Algoritma 96,25 (A-); Basis Data 80,00 (A); Statistika 70,00 (A) | belum dikerjakan |
| K2 | Predikat sudah aman | UAS dibutuhkan ≤ 0 ditampilkan sebagai "sudah aman" | belum dikerjakan |
| K3 | Tidak ada predikat tercapai | pesan khusus, bukan angka aneh | belum dikerjakan |
| S1 | Sorting Data C | urutan 96,25, 80,00, 70,00 | belum dikerjakan |
| C1 | Cari nama yang ada dan yang tidak ada | ditemukan / pesan tidak ditemukan | belum dikerjakan |
| R1 | Rekap komponen di bawah target | komponen yang rendah ditandai "perlu diperbaiki" | belum dikerjakan |
| M1 | Program berjalan sampai memilih keluar | menu muncul kembali setelah tiap fitur | belum dikerjakan |

## 4. Contoh Output yang Diharapkan (Data A)

```
Mata Kuliah : Algoritma Pemrograman
  UTS        : 15.00
  Tugas      : 16.00 (rata-rata 80.00)
  Kehadiran  : 10.00
  Bobot UAS  : 45%
  Nilai sementara (tanpa UAS): 41.00
```

## 5. Batasan Program

| Batasan | Keterangan |
|---|---|
| Jumlah mata kuliah | maksimal 20 (`MAX_MK`) |
| Jumlah nilai tugas | maksimal 10 per mata kuliah (`MAX_TUGAS`) |
| Panjang nama mata kuliah | maksimal 49 karakter (`MAX_NAMA`) |
| Panjang satu baris input | baris lebih dari 63 karakter terpotong, sisanya terbaca di pertanyaan berikutnya |
| Bobot | bilangan bulat; input desimal dipotong (misal 12,5 menjadi 12) |
| Total bobot | harus tepat 100 |
| Rentang nilai | 0 sampai 100 |
| Skala predikat | mengikuti tabel grade yang diisi sendiri; hasil hanya benar bila tabel sesuai kampus |
| Pembulatan | program belum membulatkan nilai akhir sebelum dicocokkan ke predikat |
| Penyimpanan | data hilang saat program ditutup |
| Komponen penilaian | tetap: UTS, tugas, kehadiran, UAS |
| Kebutuhan UAS | bisa lebih dari 100 (tidak mungkin dicapai) atau kurang dari 0 (sudah aman); kedua kasus harus ditangani khusus |

## 6. Masalah yang Masih Terbuka

- Kode terakhir masih memakai `scanf`, sehingga validasi (V1 sampai V9) baru terpenuhi setelah `scanf` diganti `inputAngka` dan `inputTeks`.
- Input `nilaiUAS` masih ada di kode uji dan akan dihapus saat fitur kebutuhan UAS dibuat.