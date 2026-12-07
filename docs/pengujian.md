## 1. Data uji

**Data 1: empat mata kuliah** (urutan input bobot: UTS, UAS, Tugas, Kehadiran)

| Mata kuliah | Bobot | Nilai UTS | Tugas | Kehadiran | Nilai sementara | UAS dibutuhkan (skala contoh) |
|---------|-------------|-----|--------|-----|-------|---------------|
| Alpro   | 30/40/20/10 | 60  | 70, 80 |  80 | 41,00 | 72,50 untuk B (A butuh 110, mustahil) |
| Elektro | 30/30/30/10 | 85  | 90     | 100 | 62,50 | 75,00 untuk A |
| Ranglis | 25/50/15/10 | 100 | 100    | 100 | 50,00 | 70,00 untuk A |
| PAI     | 40/10/40/10 | 100 | 100    | 100 | 90,00 | -50,00, A sudah aman |

Urutan prioritas yang benar: elektr (75,00), alpro (72,50), ranglis (70,00), pai (aman).

**Data 2: mata kuliah dengan nilai rendah** (untuk menguji filter di bawah 60)

| Mata kuliah | Bobot       | Nilai UTS | Tugas  | Kehadiran | Nilai sementara | UAS dibutuhkan |
| fisika      | 30/30/30/10 | 50        | 55, 90 | 40        | 40,75           | 97,50 untuk B (A butuh 147,50) |

## 2. Kasus uji

### 2.1 Perhitungan dan urutan

| ID | Skenario | Output diharapkan | Hasil aktual | Status |
| H1 | Data 1, nilai sementara | alpro 41,00; elektr 62,50; ranglis 50,00; pai 90,00 | sama dengan harapan (output program) | ✔ |
| H2 | Data 1, kebutuhan UAS dan predikat | elektr 75,00 A; alpro 72,50 B; ranglis 70,00 A; pai aman A | sama dengan harapan (output program) | ✔ |
| S1 | Data 1, urutan prioritas | elektr, alpro, ranglis, pai | sama dengan harapan (output program) | ✔ |
| S2 | Data 1 dimasukkan dalam urutan terbalik | urutan hasil tetap sama | | ☐ |
| S3 | Data 1 + fisika | fisika (97,50) di urutan pertama | | ☐ |
| H3 | Tiga nilai tugas 80, 90, 100, bobot tugas 20 | nilai tugas 18,00 (rata-rata 90,00) | | ☐ |

### 2.2 Filtering (rekap nilai di bawah 60)

| ID | Skenario | Output diharapkan | Hasil aktual | Status |
|---|---|---|---|---|
| R1 | Data 1 saja | semua mata kuliah "Semua nilai sudah mencapai target" (UTS alpro tepat 60, tidak dianggap kurang) | | ☐ |
| R2 | Data 1 + fisika | fisika: UTS (50, kurang 10), tugas ke-1 (55, kurang 5), kehadiran (40, kurang 20); rata-rata tugas 72 50 tidak muncul; yang lain aman | | ☐ |
| R3 | UTS fisika diubah menjadi tepat 60 | baris UTS hilang dari rekap | | ☐ |

### 2.3 Validasi input

| ID | Skenario | Input | Output diharapkan | Hasil aktual | Status |
|---|---|---|---|---|---|
| V1 | Bukan angka | `abc` | ditolak, pertanyaan diulang, tidak macet | | ☐ |
| V2 | Di luar rentang | `150`, `-5` | ditolak | | ☐ |
| V3 | Total bobot kurang dari 100 | 30/30/20/10 | pesan "total harus tepat 100", empat bobot ditanya ulang | | ☐ |
| V4 | Total bobot di atas 100 | 40/40/20/10 | ditolak | | ☐ |
| V5 | Bobot di mata kuliah ke-2 | data kedua | bobot ditanya lagi (penghitung bobot di-reset per mata kuliah) | | ☐ |
| V6 | Bobot UAS nol | `0` | ditolak (minimal 1, mencegah pembagian nol) | | ☐ |
| V7 | Nama mata kuliah berspasi | `Basis Data` | tersimpan utuh | | ☐ |
| V8 | Jumlah nilai tugas di luar batas | `0` dan `21` | ditolak (lihat masalah terbuka) | | ☐ |

### 2.4 Belum dikerjakan (v9 dan seterusnya)

| ID | Skenario | Output diharapkan |
|---|---|---|
| M1 | Menu berulang | menu muncul kembali setelah tiap fitur, program berhenti hanya saat memilih keluar |
| M2 | Menu 2 atau 3 saat data kosong | pesan "Belum ada data", tidak crash |
| M3 | Menambah data belakangan | data baru otomatis masuk urutan yang benar |

## 3. Batasan program

| Batasan | Keterangan |
|---|---|
| Jumlah mata kuliah | maksimal 10 |
| Nilai tugas | maksimal 20 per mata kuliah |
| Nama mata kuliah | maksimal 49 karakter |
| Rentang nilai dan bobot | 0 sampai 100; bobot UAS minimal 1 |
| Total bobot | harus tepat 100 |
| Tipe bobot dan jumlah | bilangan bulat; input desimal dipotong (misal 2,7 menjadi 2) |
| Skala predikat | tabel contoh (A 85, B 70, C 55, E 0); hasil benar hanya bila sesuai kampus |
| Batas rekap | tetap 60; nilai tepat 60 tidak dianggap kurang |
| Pembulatan | belum ada pembulatan sebelum dicocokkan ke predikat |
| Penyimpanan | data hilang saat program ditutup |
| Komponen | tetap: UTS, tugas, kehadiran, UAS |
| Hasil rumus | bisa kurang dari 0 (sudah aman) atau lebih dari 100 (mustahil); keduanya ditangani oleh pemilihan predikat |

## 4. Masalah terbuka (hapus yang sudah diperbaiki)

- Pesan untuk predikat E bertuliskan "sudah aman", padahal E biasanya berarti tidak lulus. Perlu pesan khusus.
- Jumlah mata kuliah dan jumlah tugas: periksa bahwa rentang input tidak meloloskan angka 0.
- Menu berulang belum ada, jadi program selesai setelah rekap.