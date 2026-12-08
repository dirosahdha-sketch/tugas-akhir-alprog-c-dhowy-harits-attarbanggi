# Laporan Akhir: Sistem Penentu Prioritas Belajar UAS

Nama / NIM: Dhowy Harits Attarbanggi (2605580)
Kelas : 1B MKB

## 1. Analisis masalah

Menjelang UAS, mahasiswa harus membagi waktu belajar untuk beberapa mata kuliah. Nilai UTS, tugas, dan kehadiran sudah diketahui, tetapi nilai UAS yang dibutuhkan untuk predikat tertentu tidak langsung terlihat. Akibatnya waktu belajar dibagi rata atau mengikuti perasaan. Program ini menghitung nilai UAS yang dibutuhkan, mengurutkan mata kuliah dari yang paling berat, dan menunjukkan nilai komponen yang masih rendah.

## 2. Bukti empathize

- **Dari pengguna:** [ISI: ringkasan wawancara atau pengamatan 2 sampai 3 mahasiswa, atau pengalaman sendiri: bagaimana mereka menentukan prioritas belajar dan kesulitan yang disebut.]
- **Dari contoh hitungan:** nilai sementara yang lebih tinggi tidak berarti kebutuhan UAS lebih rendah. Elektro bernilai sementara 62,50 tetapi butuh UAS 91,67 (untuk A), sedangkan ranglis bernilai sementara 50,00 tetapi hanya butuh UAS 80,00. Kebutuhan bergantung pada bobot UAS dan predikat yang dituju, sehingga sulit ditebak tanpa menghitung.

## 3. Solusi dan batasan

Aplikasi terminal berbahasa C dengan menu berulang: (1) tambah mata kuliah, (2) lihat urutan prioritas, (3) rekap nilai di bawah 60, (4) cari mata kuliah, (0) keluar. Nilai UAS tidak diminta sebagai input karena justru itu yang dicari.

**Batasan:**
- Skala predikat: A ≥ 90, B ≥ 80, C ≥ 60, D ≥ 40 (diubah di tiga baris kode jika kampus berbeda).
- Maksimal 10 mata kuliah, 20 nilai tugas per mata kuliah, nama maksimal 49 karakter.
- Total bobot harus 100, bobot UAS minimal 1, angka desimal memakai titik.
- Data hilang saat program ditutup.
- Pencarian harus persis sama (huruf besar-kecil dianggap berbeda); nama kembar hanya menampilkan yang pertama.
- Bobot dan jumlah berupa bilangan bulat (desimal dipotong).
- Input habis tiba-tiba (Ctrl+D atau Ctrl+Z) membuat program berputar sampai dihentikan manual.

## 4. Algoritma

1. **Nilai sementara** = jumlah (nilai komponen × bobot / 100) untuk UTS, rata-rata tugas, dan kehadiran.
2. **UAS dibutuhkan** = (batas predikat − nilai sementara) / (bobot UAS / 100).
3. **Memilih predikat:** mulai dari predikat tertinggi. Selama UAS dibutuhkan lebih dari 100 dan masih ada predikat di bawahnya, turun satu predikat dan hitung ulang. Hasil ≤ 0 berarti predikat itu sudah aman. Bila predikat terendah pun butuh lebih dari 100, program menyatakan tidak mungkin dicapai.
4. **Sorting:** bubble sort menurun berdasarkan UAS dibutuhkan.
5. **Rekap (filtering):** telusuri semua nilai komponen (UTS, rata-rata tugas, tiap tugas, kehadiran); yang kurang dari 60 dicetak.
6. **Pencarian:** telusuri mata kuliah satu per satu dengan `strcmp` sampai nama sama persis.
7. **Validasi:** `inputAngka` mengulang pertanyaan sampai input berupa angka dalam rentang tanpa karakter lain; total bobot harus tepat 100.

## 5. Rancangan data

| Data | Bentuk |
|---|---|
| Basis data | array `struct matkul matakul[10]` |
| Isi struct | nama, bobot dan nilai UTS, nilai tugas (array 20) dan jumlahnya, bobot dan nilai kehadiran, bobot UAS, nilai sementara, UAS dibutuhkan, nomor predikat target |
| Tabel predikat | dua array paralel: `batasGrade` = {90, 80, 60, 40} dan `namaGrade` = {"A", "B", "C", "D"}, urut dari tertinggi |
| Konstanta | `JML_GRADE` (jumlah predikat), `TARGET_KOMPONEN` (60) |

## 6. Pembagian fungsi

| Fungsi | Tugas |
|---|---|
| `inputAngka` | membaca dan memvalidasi angka |
| `rataRata` | rata-rata nilai tugas |
| `bobotSatuNilai` | nilai × bobot / 100 |
| `hitungKebutuhanUAS` | rumus UAS dibutuhkan |
| `urutkanPrioritas` | sorting |
| `cariMataKuliah` | searching nama |
| `tampilHasil` | cetak kebutuhan UAS dan predikat |
| `tampilNilai` | cetak nilai semua komponen satu mata kuliah |
| `tampilRekap` | filtering nilai di bawah 60 |
| `main` | menu berulang dan input mata kuliah |

## 7. Alasan memilih algoritma

- **Bubble sort:** data paling banyak 10, jadi kecepatan bukan masalah. Algoritmanya sederhana dan mudah dijelaskan. Sifatnya stabil, sehingga mata kuliah dengan kebutuhan sama tetap berurutan sesuai input.
- **Linear search (pencarian nama):** data tidak terurut menurut nama (terurut menurut kebutuhan UAS), sehingga binary search tidak bisa dipakai tanpa mengurutkan ulang. Untuk 10 data, penelusuran satu per satu sudah cukup.
- **Filtering linear (rekap):** semua nilai harus diperiksa karena yang dicari semua nilai di bawah 60, bukan satu hasil. Penelusuran tidak berhenti di temuan pertama.

## 8. Hasil pengujian

Rincian ada di `pengujian.md` (11 kasus). Contoh hasil yang sesuai hitungan manual:

| Mata kuliah | Nilai sementara | Hasil |
|---|---|---|
| alpro | 41,00 | UAS 97,50 untuk B |
| elektro | 62,50 | UAS 91,67 untuk A |
| ranglis | 50,00 | UAS 80,00 untuk A |
| batas | 75,00 | UAS 50,00 untuk B |
| pai | 90,00 | A sudah aman |

Pengujian menemukan dua kegagalan: angka berkoma (59,99) tersimpan sebagai 59 tanpa pesan, dan kebutuhan UAS di atas 100 tampil seolah mungkin. Keduanya diperbaiki (lihat `catatan-proses.md`).

## 9. Lampiran

Kode: `kode/v11.c` | Video: [ISI] | Dokumen lain: `usulan-masalah.md`, `rancangan.md`, `pengujian.md`, `catatan-proses.md`, `penggunaan-ai.md`, `README.md`