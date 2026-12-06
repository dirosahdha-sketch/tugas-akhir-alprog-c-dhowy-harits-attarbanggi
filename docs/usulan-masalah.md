# Usulan Masalah

**Judul proyek:** Sistem Penentu Prioritas Belajar UAS (Aplikasi Terminal)
**Nama / NIM:** [ISI]
**Mata kuliah / Dosen:** [ISI]
**Terakhir diperbarui:** 6 Desember 2026

---

## 1. Latar Belakang

Menjelang Ujian Akhir Semester (UAS), mahasiswa biasanya mengikuti beberapa mata kuliah sekaligus dengan waktu belajar yang terbatas. Pada saat itu nilai komponen lain (tugas, UTS, kehadiran) sudah diketahui, tetapi mahasiswa sering tidak tahu **berapa nilai UAS yang sebenarnya dibutuhkan** untuk mendapat predikat yang diinginkan di setiap mata kuliah.

Akibatnya, waktu belajar dibagi rata atau mengikuti perasaan, padahal kebutuhan tiap mata kuliah berbeda. Mata kuliah yang membutuhkan nilai UAS sangat tinggi seharusnya mendapat porsi belajar lebih banyak dibanding yang kebutuhannya rendah.

## 2. Rumusan Masalah

1. Bagaimana menghitung nilai UAS minimum yang dibutuhkan agar mendapat predikat tertentu pada suatu mata kuliah, berdasarkan nilai dan bobot komponen penilaian yang sudah ada?
2. Bagaimana mengurutkan mata kuliah berdasarkan kebutuhan nilai UAS agar mahasiswa tahu mata kuliah mana yang perlu diprioritaskan?
3. Bagaimana mengetahui komponen penilaian mana yang masih bisa ditingkatkan?

## 3. Tujuan

- Membuat aplikasi terminal sederhana yang menghitung kebutuhan nilai UAS per mata kuliah.
- Menghasilkan urutan prioritas belajar (kebutuhan terbesar lebih dulu).
- Menghasilkan rekap komponen yang belum mencapai target.
- Memastikan input pengguna divalidasi agar hasil perhitungan tidak salah.

## 4. Solusi yang Diusulkan

Program menerima data mata kuliah (nama, bobot, dan nilai komponen selain UAS), menghitung nilai sementara, lalu menghitung nilai UAS yang dibutuhkan untuk mencapai predikat tertentu. Hasil semua mata kuliah diurutkan dari kebutuhan terbesar ke terkecil, dan program menampilkan rekap komponen yang perlu diperbaiki.

### Rumus

```
nilaiSementara = Σ (nilai komponen × bobot komponen / 100)      (tanpa UAS)
UASdibutuhkan  = (batasNilaiPredikat − nilaiSementara) / (bobotUAS / 100)
```

Aturan membaca hasil:
- `UASdibutuhkan ≤ 0` → predikat tersebut sudah aman.
- `UASdibutuhkan > 100` → predikat tersebut tidak mungkin dicapai, program turun ke predikat di bawahnya.
- Target yang ditampilkan adalah predikat tertinggi yang masih mungkin dicapai.

### Contoh output yang diharapkan

```
Algoritma Pemrograman : butuh nilai UAS 96.25 untuk predikat A-
Basis Data            : butuh nilai UAS 80.00 untuk predikat A
Statistika            : butuh nilai UAS 70.00 untuk predikat A

Nilai Tugas perlu diperbaiki karena belum mencapai target.
```

## 5. Fitur Program

| No | Fitur | Keterangan |
|---|---|---|
| 1 | Tambah data mata kuliah | input nama, bobot, nilai komponen dengan validasi |
| 2 | Hitung kebutuhan UAS | menerapkan rumus di atas |
| 3 | Urutan prioritas | sorting menurun berdasarkan nilai UAS yang dibutuhkan |
| 4 | Cari mata kuliah | searching berdasarkan nama |
| 5 | Rekap komponen | menandai komponen yang belum mencapai target |
| 6 | Keluar | program berjalan terus sampai pengguna memilih keluar |

## 6. Kesesuaian dengan Syarat Tugas

| Syarat | Rencana pemenuhan | Status |
|---|---|---|
| Menyelesaikan masalah nyata | prioritas belajar UAS mahasiswa | direncanakan |
| Minimal 4 fungsi | tambah data, hitung kebutuhan UAS, sorting, searching, rekap, serta fungsi validasi | sebagian (fungsi hitung dasar dan validasi sudah ada) |
| Basis data (array/struct) | array `struct matkul` | sudah dibuat |
| Algoritma sorting | urutkan prioritas | belum |
| Algoritma searching | cari mata kuliah | belum |
| Program berulang sampai input keluar | menu utama dengan perulangan | belum |
| Validasi input | `inputAngka`, `inputTeks`, pengecekan total bobot = 100 | sebagian |

## 7. Ruang Lingkup dan Batasan Awal

- Aplikasi berjalan di terminal tanpa tampilan grafis.
- Skala predikat (batas nilai tiap huruf) mengikuti ketentuan kampus dan perlu diisi di tabel grade: **[ISI skala nilai kampus]**.
- Data tidak disimpan ke file (hilang saat program ditutup), kecuali nanti ditambahkan sebagai fitur lanjutan.
- Komponen penilaian yang didukung saat ini: UTS, tugas (beberapa nilai), kehadiran, dan UAS.

## 8. Pengembangan Lanjutan (opsional)

- Penyimpanan data ke file.
- Prioritas berbobot SKS, karena IPK dihitung dengan SKS.
- Komponen penilaian yang dapat diatur pengguna (misalnya kuis atau praktikum).