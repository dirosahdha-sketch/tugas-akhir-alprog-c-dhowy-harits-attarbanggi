# Catatan Proses Pembuatan Program

**Terakhir diperbarui:** 6 Desember 2026

## 1. Metode Pengerjaan

Program dikerjakan bertahap dengan pola **coding, pengujian, coding, pengujian**. Setiap langkah punya checkpoint: lanjut hanya bila uji lulus, dan versi yang berhasil disalin sebagai cadangan (`v1.c`, `v2.c`, ...). Program dikompilasi dengan `gcc -Wall -Wextra` agar warning ikut terbaca sebagai petunjuk.

## 2. Rancangan

### Alur program

Program berjalan dalam satu menu yang berulang: tampilkan menu, input pilihan, validasi pilihan, jalankan fitur, kembali ke menu, sampai pengguna memilih keluar.

### Struktur data

```c
struct matkul {
    char  namaMatkul[50];
    float nilaiUTS;       int bobotUTS;       float nilaiTotalUTS;
    float nilaiUAS;       int bobotUAS;       float nilaiTotalUAS;
    float nilaiTugas[10]; int jumlahNilaiTugas; int bobotTugas; float nilaiTotalTugas;
    float nilaiKehadiran; int bobotKehadiran; float nilaiTotalKehadiran;
    float nilaiTotal;
};
```

Basis data berupa array `struct matkul`. Rancangan lanjutan memakai `struct Grade` (huruf, batas minimal, bobot IPK) sebagai tabel konversi.

### Fungsi

| Fungsi | Tugas | Status |
|---|---|---|
| `rataRata()` | rata-rata nilai tugas | selesai |
| `bobotSatuNilai()` | nilai × bobot / 100 | selesai |
| `inputAngka()` | validasi angka dalam rentang | dirancang, belum dipasang di program utama |
| `inputTeks()` | validasi teks tidak kosong | dirancang, belum dipasang |
| `inputBobot()` | input bobot dan cek total = 100 | dirancang, belum dipasang |
| `hitungKebutuhanUAS()` | rumus UAS yang dibutuhkan | belum |
| `urutkanPrioritas()` | sorting | belum |
| `cariMataKuliah()` | searching | belum |
| `tampilRekap()` | rekap komponen | belum |

## 3. Tahapan yang Sudah Dikerjakan

| Tahap | Isi | Hasil |
|---|---|---|
| 1 | struct dan input satu mata kuliah | berjalan, tetapi ditemukan beberapa kesalahan (lihat bagian 4) |
| 2 | fungsi `rataRata` dan `bobotSatuNilai` | berjalan setelah perbaikan tipe data |
| 3 | perhitungan nilai total per komponen | sedang diperbaiki (lihat bagian 4, kelompok C) |
| 4 | validasi input | rancangan sudah ada, belum diterapkan |
| 5 sampai 8 | hitung kebutuhan UAS, sorting, searching, rekap, menu | belum dikerjakan |

## 4. Catatan Kesalahan dan Perbaikan

### Kelompok A: input dan struktur

| No | Gejala | Penyebab | Perbaikan |
|---|---|---|---|
| 1 | Data tugas masuk ke mata kuliah yang salah | `for(int i...)` di dalam loop mata kuliah menimpa variabel `i` | gunakan nama berbeda (`j`) untuk loop dalam |
| 2 | Bobot UTS berubah, bobot UAS berisi angka acak | bobot UAS dibaca ke `bobotUTS` | baca ke `bobotUAS` |
| 3 | Bobot UAS berisi angka acak (kasus lain) | pertanyaan bobot UAS terlewat saat bobot dipindahkan ke atas | tambahkan input `bobotUAS` |
| 4 | Program menerima satu nilai tugas lebih banyak dari jumlah | nilai pertama dibaca sebelum jumlah ditanya, lalu loop berjalan sejumlah penuh | tanya jumlah dulu, lalu satu loop `j = 0` sampai `jumlah - 1` |
| 5 | Risiko menulis di luar array | jumlah tugas tidak dibatasi, padahal array hanya 10 | batasi jumlah 1 sampai 10 |
| 6 | Nama "Basis Data" terpotong dan input berikutnya kacau | `scanf("%s")` berhenti di spasi | gunakan `fgets` (fungsi `inputTeks`) |

### Kelompok B: perhitungan dan tampilan

| No | Gejala | Penyebab | Perbaikan |
|---|---|---|---|
| 7 | Rata-rata tugas 72 padahal seharusnya 72,5 | total bertipe `int` dan pembagian bilangan bulat | total bertipe `float` |
| 8 | Nilai desimal terpotong saat masuk fungsi | parameter `bobotSatuNilai` bertipe `int` | ubah ke `float` |
| 9 | Seluruh nilai tercetak `0` padahal input benar | `printf` memakai `%d` untuk nilai `float` | gunakan `%.2f` |
| 10 | Teks rapor menyambung dalam satu baris, label ganda "Nilai UTS" | tidak ada `\n` dan label salah salin | tambahkan `\n` dan perbaiki label |

### Kelompok C: kesalahan salin-tempel dan tipe argumen

| No | Gejala | Penyebab | Perbaikan |
|---|---|---|---|
| 11 | Nilai kehadiran menimpa nilai UTS, total kehadiran berisi angka acak | baris disalin dari UTS tetapi nama field tidak diganti (`nilaiTotalUTS`) | tulis ke `nilaiTotalKehadiran` |
| 12 | Peringatan tipe saat menghitung total tugas | array `nilaiTugas` dikirim ke fungsi yang meminta satu `float` | kirim `rataRata(nilaiTugas, jumlahNilaiTugas)` |

**Pelajaran:** setelah menyalin sebuah baris, baca ulang setiap nama field satu per satu. Warning compiler sering menunjuk langsung ke penyebab (contohnya nomor 9 dan 12).

## 5. Keputusan Desain

| Keputusan | Alasan |
|---|---|
| Validasi memakai `fgets` + `strtod`, bukan `scanf` | `scanf` meninggalkan huruf di buffer saat input salah dan bisa membuat program berputar tanpa henti |
| Validasi memakai `while` / `do-while`, bukan `if` | `if` hanya memeriksa sekali dan input salah tetap dipakai; `while` mengulang sampai benar |
| Dua lapis validasi bobot | `inputAngka` menjaga tiap angka (0 sampai 100), `do-while` menjaga total bobot = 100 |
| Fungsi pengisi struct menerima pointer (`struct matkul *`) | agar data di `main` ikut berubah, bukan salinannya |
| Array ukuran tetap (`MAX_MK`) menggantikan array ukuran variabel | ukuran bisa divalidasi, tidak bergantung input yang belum dicek |
| Input `nilaiUAS` akan dihapus | program ini mencari nilai UAS yang dibutuhkan, jadi UAS tidak boleh diminta sebagai input; yang disimpan hanya bobotnya |
| Struct komponen tetap (UTS, tugas, kehadiran) dipertahankan | cukup untuk kebutuhan sekarang; alternatif komponen fleksibel dicatat sebagai pengembangan |

## 6. Langkah Berikutnya

1. Pasang `inputAngka`, `inputTeks`, dan `inputBobot` menggantikan semua `scanf`; uji kasus V1 sampai V9 di `pengujian.md`.
2. Hapus input `nilaiUAS`, tambah tabel grade, dan buat `hitungKebutuhanUAS()`; uji dengan Data C.
3. Buat sorting, searching, rekap, lalu menu berulang dengan pilihan keluar.
4. Isi kolom hasil aktual di `pengujian.md` dan perbarui status di `usulan-masalah.md`.