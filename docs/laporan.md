# Laporan Proyek: Sistem Penentu Prioritas Belajar UAS

Nama / NIM: Dhowy Harits Attarbanggi (2605580)
Kelas : 1B MKB

## 1. Pendahuluan

### 1.1 Latar belakang
Menjelang UAS, mahasiswa harus membagi waktu belajar untuk beberapa mata kuliah. Nilai komponen lain (UTS, tugas, kehadiran) sudah diketahui, tetapi nilai UAS yang dibutuhkan untuk predikat tertentu tidak langsung terlihat. Program ini menghitungnya dan menjadikannya dasar urutan prioritas belajar.

### 1.2 Rumusan masalah
1. Berapa nilai UAS yang dibutuhkan untuk mendapat predikat tertinggi yang masih mungkin pada tiap mata kuliah?
2. Mata kuliah mana yang perlu diprioritaskan?
3. Nilai komponen mana yang masih di bawah target dan perlu diperbaiki?

### 1.3 Tujuan
Membuat aplikasi terminal sederhana (bahasa C) yang menjawab ketiga pertanyaan tersebut, dengan basis data array/struct, sorting, searching, validasi input, dan program yang berjalan sampai pengguna memilih keluar.

## 2. Metode perhitungan

```
nilaiSementara = Σ (nilai komponen × bobot / 100)      (tanpa UAS)
UAS dibutuhkan = (batas predikat − nilaiSementara) / (bobotUAS / 100)
```

Aturan:
- Predikat dicoba dari yang tertinggi. Berhenti pada predikat pertama yang UAS-nya tidak lebih dari 100.
- UAS dibutuhkan ≤ 0 berarti predikat itu sudah aman tanpa UAS.
- Rekap memakai batas tetap 60: nilai komponen yang kurang dari 60 dicetak sebagai "perlu diperbaiki" (nilai tepat 60 tidak dianggap kurang).

Tabel predikat yang dipakai (contoh, perlu disesuaikan dengan kampus): A ≥ 85, B ≥ 70, C ≥ 55, E ≥ 0.

## 3. Rancangan dan implementasi

Rancangan lengkap (flowchart, pseudocode, struct, daftar fungsi) ada di `rancangan.md`. Ringkasnya:

| Komponen | Implementasi |
|---|---|
| Basis data | array `struct matkul` (nama, bobot, nilai komponen, hasil hitung) |
| Sorting | bubble sort menurun berdasarkan `uasDibutuhkan` (`urutkanPrioritas`) |
| Searching | filtering: penelusuran linear atas semua data dengan syarat nilai < 60 (`tampilRekap`) |
| Validasi | `inputAngka(min, max)` mengulang pertanyaan sampai input angka dan dalam rentang; total bobot harus tepat 100 |
| Fungsi | `inputAngka`, `rataRata`, `bobotSatuNilai`, `hitungKebutuhanUAS`, `urutkanPrioritas`, `tampilHasil`, `tampilRekap` |
| Perulangan program | menu berulang sampai pilih keluar [UPDATE: belum dipasang di v8, direncanakan v9] |

Hal teknis yang dipilih:
- Validasi memakai `while`, bukan `if`, karena `if` hanya memeriksa sekali dan input salah tetap terpakai.
- Nilai UAS tidak diminta sebagai input, karena itu yang dicari program.
- Pencarian predikat memakai tabel dua array paralel dan satu loop, sehingga skala nilai kampus mudah diganti.

## 4. Hasil

Contoh jalannya program (v8) dengan empat mata kuliah:

| Mata kuliah | Bobot UTS/UAS/Tugas/Kehadiran | Nilai UTS | Tugas | Kehadiran |
|---|---|---|---|---|
| Alpro | 30/40/20/10 | 60 | 70, 80 | 80 |
| Elektro | 30/30/30/10 | 85 | 90 | 100 |
| Ranglis | 25/50/15/10 | 100 | 100 | 100 |
| PAI | 40/10/40/10 | 100 | 100 | 100 |

Hasil yang tercetak:

```
Prioritas ke-1 : Elektro
Nilai sementara (tanpa UAS) : 62.50
Kamu membutuhkan nilai UAS 75.00 untuk mendapat predikat A

Prioritas ke-2 : Alpro
Nilai sementara (tanpa UAS) : 41.00
Kamu membutuhkan nilai UAS 72.50 untuk mendapat predikat B

Prioritas ke-3 : Ranglis
Nilai sementara (tanpa UAS) : 50.00
Kamu membutuhkan nilai UAS 70.00 untuk mendapat predikat A

Prioritas ke-4 : PAI
Nilai sementara (tanpa UAS) : 90.00
Predikat A sudah aman, UAS tidak perlu nilai tinggi.
```

Pembahasan: hasil sesuai hitungan manual. Alpro mendapat target B karena predikat A membutuhkan UAS 110 (mustahil). Pai paling bawah karena kebutuhannya negatif (-50), artinya predikat A sudah aman tanpa UAS. Dengan skala ini, mata kuliah yang nilai sementaranya terendah belum tentu paling berat, karena kebutuhan UAS juga bergantung pada bobot UAS dan predikat yang masih mungkin. Hasil rekap nilai di bawah 60 dan pengujian lain ada di `pengujian.md`.

## 5. Pemenuhan syarat tugas

| Syarat | Pemenuhan | Status |
|---|---|---|
| Menyelesaikan masalah nyata | prioritas belajar UAS | terpenuhi |
| Minimal 4 fungsi | tujuh fungsi (lihat bagian 3) | terpenuhi |
| Basis data array/struct | array `struct matkul` | terpenuhi |
| Sorting | bubble sort `urutkanPrioritas` | terpenuhi |
| Searching | filtering linear `tampilRekap` [KONFIRMASI dosen] | terpenuhi, menunggu konfirmasi |
| Program berjalan sampai input keluar | menu berulang | [UPDATE] belum di v8 |
| Validasi input | `inputAngka`, cek total bobot | terpenuhi (dengan batasan di bawah) |

## 6. Batasan

- Skala predikat memakai tabel contoh; hasil hanya berlaku bila disesuaikan dengan kampus.
- Maksimal 10 mata kuliah dan 20 nilai tugas per mata kuliah.
- Bobot berupa bilangan bulat; input desimal untuk bilangan bulat dipotong.
- Data tersimpan di memori saja dan hilang saat program ditutup.
- Pesan untuk predikat E ("sudah aman") bisa menyesatkan karena E biasanya berarti tidak lulus.
- Belum ada pembulatan nilai akhir sebelum dicocokkan ke predikat.
- Komponen penilaian tetap: UTS, tugas, kehadiran, UAS.

## 7. Kesimpulan dan pengembangan

Program menjawab ketiga rumusan masalah: menghitung UAS yang dibutuhkan, mengurutkan prioritas, dan merekap nilai komponen yang perlu diperbaiki. Pengembangan lanjutan: menu berulang (v9), skala nilai kampus yang sebenarnya, perbaikan pesan predikat E, penyimpanan data ke file, prioritas yang mempertimbangkan SKS, dan komponen yang dapat diatur pengguna.

## 8. Lampiran

- Kode: https://github.com/dirosahdha-sketch/tugas-akhir-alprog-c-dhowy-harits-attarbanggi
- Tautan video: 
- Dokumen terkait: `usulan-masalah.md`, `rancangan.md`, `pengujian.md`, `catatan-proses.md`, `penggunaan-ai.md`