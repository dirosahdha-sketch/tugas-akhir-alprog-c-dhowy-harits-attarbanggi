# Pengujian

**Skala:** A ≥ 90, B ≥ 80, C ≥ 60, D ≥ 40 | **Batas rekap:** 60
**Kompilasi:** `gcc -Wall -Wextra -o uas v11.c`

Hasil aktual diambil dari log uji yang dijalankan. Kolom bertanda **[ISI]** belum dijalankan: jalankan lalu isi hasilnya.

## Data uji

Urutan bobot: UTS / UAS / Tugas / Kehadiran.

| Kode | Bobot | Nilai UTS | Nilai tugas | Hadir | Nilai sementara | Hasil yang benar |
|---|---|---|---|---|---|---|
| alpro | 30/40/20/10 | 60 | 70, 80 | 80 | 41,00 | UAS 97,50 untuk B |
| elektro | 30/30/30/10 | 85 | 90 | 100 | 62,50 | UAS 91,67 untuk A |
| ranglis | 25/50/15/10 | 100 | 100 | 100 | 50,00 | UAS 80,00 untuk A |
| pai | 40/10/40/10 | 100 | 100 | 100 | 90,00 | A sudah aman |
| tiga tugas | 0/50/50/0 | 0 | 80, 90, 100 | 0 | 45,00 | UAS 90,00 untuk A |
| batas | 50/10/25/15 | 100 | 100 | 0 | 75,00 | UAS 50,00 untuk B |
| fisika | 30/30/30/10 | 50 | 55, 90 | 40 | 40,75 | UAS 64,17 untuk C |
| tepi | 99/1/0/0 | 59.99 | 100 | 100 | 59,39 | UAS sekitar 60,99 untuk C |
| nol | 25/25/25/25 | 0 | 0 | 0 | 0,00 | D pun tidak mungkin dicapai (butuh 160) |

## Kasus uji

| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|---|---|---|---|---|---|
| 1 | **Alur normal, masukan valid.** Menu 1, jumlah `9`, isi sembilan data uji, lalu menu 2 | UAS dibutuhkan dan predikat sesuai kolom "Hasil yang benar" | alpro 97.50 B; elektro 91.67 A; ranglis 80.00 A; tiga tugas 90.00 A; batas 50.00 B; pai aman A. Semua sesuai | Berhasil | Pai tertulis `40` karena salah ketik nama. Fisika dan tepi memakai data salah ketik (lihat no. 9), hasil benar ada di tabel data uji |
| 2 | **Belum ada data.** Jalankan program, pilih `2`, `3`, lalu `4` | Tiap pilihan: "Belum ada data. Pilih menu 1 dulu."; menu 4 tidak menanyakan nama | [ISI] | Belum diuji | |
| 3 | **Pencarian ditemukan.** Setelah no. 1, menu 4, ketik `alpro` | Prioritas ke-n, UAS 97.50 untuk B, nilai komponen, rekap: "Semua nilai sudah mencapai target." | [ISI] | Belum diuji | |
| 4 | **Pencarian tidak ditemukan.** Menu 4, ketik `xyz`, lalu `Alpro` | "Mata kuliah xyz tidak ditemukan." tanpa tampilan lain; `Alpro` juga tidak ditemukan | [ISI] | Belum diuji | Huruf besar-kecil dianggap berbeda |
| 5 | **Pengurutan dari urutan awal tidak teratur.** Input: alpro, elektro, ranglis, pai, fisika, tiga tugas, nol, batas, tepi, lalu menu 2 | Urut menurun menurut UAS dibutuhkan | nol, alpro, elektro, tiga tugas, fisika, ranglis, batas, pai, tepi. Sesuai | Berhasil | Pai (aman) dan tepi (aman) di paling bawah |
| 6 | **Rekap nilai di bawah 60.** Menu 3 | Komponen di bawah 60 tercetak per mata kuliah; yang aman: "Semua nilai sudah mencapai target." | nol: UTS, rata-rata tugas, tugas ke-1, kehadiran; tiga tugas: UTS dan kehadiran; batas: kehadiran; alpro, elektro, ranglis, pai: aman. Sesuai | Berhasil | |
| 7 | **Validasi menu.** Ketik `5`, `-1`, `abc`, lalu `3` | Tiga yang pertama ditolak dan diminta ulang, `3` diterima | Sesuai | Berhasil | |
| 8 | **Validasi jumlah tugas (1 sampai 20).** Ketik `55,90`, lalu `100`, lalu `1` | Dua yang pertama ditolak | `55,90` ditolak (terbaca 55, lebih dari 20); `100` ditolak; `1` diterima | Berhasil | Menunjukkan masalah koma (no. 9) |
| 9 | **Angka berkoma.** Nilai UTS `59,99` | Ditolak, diminta ulang | Tersimpan 59 (rekap `nilai 59.00`) tanpa pesan | Gagal (sudah diperbaiki) | Penyebab: `scanf` berhenti di koma dan sisa `,99` dibuang. Perbaikan: `inputAngka` menolak karakter selain Enter setelah angka. Uji ulang: [ISI] |
| 10 | **Kebutuhan UAS lebih dari 100.** Data `nol` | Pesan bahwa predikat tidak mungkin dicapai | "Kamu membutuhkan nilai UAS 160.00 untuk mendapat predikat D" | Gagal (sudah diperbaiki) | Penyebab: skala berakhir di D (batas 40), pencarian predikat berhenti di D walau mustahil. Perbaikan: cabang baru di `tampilHasil`. Uji ulang: [ISI] |
| 11 | **Total bobot salah.** Bobot 30/30/20/10 (total 90) | Pesan "Total harus tepat 100", empat bobot ditanya ulang | [ISI] | Belum diuji | |

**Rekap:** 5 berhasil (no. 1, 5, 6, 7, 8), 2 gagal lalu diperbaiki (no. 9, 10), 4 belum diuji (no. 2, 3, 4, 11).

## Uji ulang setelah perbaikan

| Input | Hasil yang benar |
|---|---|
| UTS `59,99` | ditolak; `59.99` diterima |
| Data `nol` | "Predikat D pun tidak mungkin dicapai: butuh UAS 160.00, sedangkan nilai maksimal 100." |
| fisika dengan dua tugas (55 dan 90) | nilai sementara 40.75, UAS 64.17 untuk C |
| tepi dengan UTS `59.99` | nilai sementara 59.39, UAS sekitar 60.99 untuk C; rekap menampilkan `nilai 59.99` |

## Batasan yang terlihat dari pengujian

- Input desimal memakai titik. Koma ditolak setelah perbaikan.
- Bobot dan jumlah berupa bilangan bulat; `1.5` pada menu dibaca `1`.
- Data hilang saat program ditutup.