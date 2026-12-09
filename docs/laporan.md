# Laporan Akhir: Sistem Penentu Prioritas Belajar UAS

Nama / NIM: Dhowy Harits Attarbanggi (2605580)
Kelas : 1B MKB

## 1. Analisis masalah

Menjelang UAS, mahasiswa harus membagi waktu belajar untuk beberapa mata kuliah. Nilai UTS, tugas, dan kehadiran sudah diketahui, tetapi nilai UAS yang dibutuhkan untuk predikat tertentu tidak langsung terlihat. Akibatnya waktu belajar dibagi rata atau mengikuti perasaan. Program ini menghitung nilai UAS yang dibutuhkan, mengurutkan mata kuliah dari yang paling berat, dan menunjukkan nilai komponen yang masih di bawah 60.

## 2. Bukti empathize

Ide pembuatan program ini berawal dari pengalaman pribadi ketika menghadapi UAS. Saya sering mengalami kesulitan dalam menentukan mata kuliah yang harus diprioritaskan untuk dipelajari. Selain itu, saya juga kesulitan memperkirakan nilai UAS yang harus diperoleh untuk mencapai target nilai akhir tertentu. Akibatnya, saya terkadang kesulitan mengatur waktu dan menentukan strategi belajar yang tepat.

## 3. Solusi dan batasan

Aplikasi terminal berbahasa C dengan menu berulang: (1) tambah mata kuliah, (2) urutan prioritas, (3) rekap nilai di bawah 60, (4) cari mata kuliah, (5) lihat data yang telah diinput, (0) keluar. 

**Batasan:**
- Skala predikat: A ≥ 90, B ≥ 80, C ≥ 60, D ≥ 40.
- Maksimal 20 mata kuliah, 20 nilai tugas per mata kuliah, nama maksimal 49 karakter.
- Total bobot harus 100, bobot UAS minimal 1, angka desimal memakai titik. Angka berkoma tidak ditolak: `59,99` terbaca 59.
- Bobot dan jumlah berupa bilangan bulat (desimal dipotong).
- Data hilang saat program ditutup.
- Pencarian harus persis sama (huruf besar-kecil dianggap berbeda); nama kembar hanya menampilkan yang pertama.

## 4. Algoritma

1. **Nilai sementara** = jumlah (nilai komponen × bobot / 100) untuk UTS, rata-rata tugas, dan kehadiran.
2. **UAS dibutuhkan** = (batas predikat − nilai sementara) / (bobot UAS / 100).
3. **Memilih predikat:** mulai dari predikat tertinggi. Selama UAS dibutuhkan lebih dari 100 dan masih ada predikat di bawahnya, turun satu predikat dan hitung ulang. Hasil ≤ 0 berarti predikat itu sudah aman.
4. **Sorting:** bubble sort menurun berdasarkan UAS dibutuhkan.
5. **Rekap (filtering):** telusuri nilai UTS, tiap nilai tugas, dan nilai kehadiran; yang di bawah 60 dicetak.
6. **Pencarian:** telusuri mata kuliah satu per satu dengan `strcmp` sampai nama sama persis.
7. **Validasi:** `inputAngka` mengulang pertanyaan sampai input berupa angka dalam rentang; total bobot harus tepat 100.

Flowchart dan pseudocode lengkap ada di `rancangan.md`.

## 5. Rancangan data

| Data | Bentuk |
|---|---|
| Basis data | array `struct matkul matakul[20]` |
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
| `tampilNilai` | cetak nilai semua komponen satu mata kuliah |
| `tampilRekap` | filtering nilai di bawah 60 |
| `tampilHasil` | cetak nomor prioritas, nilai sementara, dan kebutuhan UAS |
| `tampilSemuaMatkul` | cetak nilai komponen semua mata kuliah (menu 5) |
| `main` | menu berulang dan input mata kuliah |

## 7. Alasan memilih algoritma

- **Bubble sort:** data paling banyak 20, jadi kecepatan bukan masalah. Algoritmanya sederhana, mudah dijelaskan, dan stabil: mata kuliah dengan kebutuhan sama tetap berurutan sesuai input.
- **Linear search (pencarian nama):** data terurut menurut kebutuhan UAS, bukan menurut nama, sehingga binary search tidak bisa dipakai tanpa mengurutkan ulang. Untuk 20 data, penelusuran satu per satu sudah cukup.
- **Filtering linear (rekap):** semua nilai harus diperiksa karena yang dicari semua nilai di bawah 60, bukan satu hasil. Penelusuran tidak berhenti di temuan pertama.

## 8. Hasil pengujian

Pengujian memakai lima mata kuliah (rincian di `pengujian.md`). Hasil sesuai hitungan manual:

| Mata kuliah | Nilai sementara | Hasil |
|---|---|---|
| Matematika Teknik | 53,25 | UAS 89,17 untuk B |
| Elektronika | 37,00 | UAS 76,67 untuk C |
| Algoritma Pemrograman | 69,00 | UAS 70,00 untuk A |
| Rangkaian Listrik | 38,75 | UAS 60,71 untuk C |
| Pendidikan Pancasila | 24,00 | UAS 53,33 untuk D |

Dari 13 kasus uji, 11 berhasil (alur normal, belum ada data, pencarian ditemukan dan tidak ditemukan, pengurutan, rekap, menu 5, validasi menu, rentang, total bobot, dan kapasitas). Dua kasus gagal dan tercatat sebagai batasan: angka berkoma terpotong, dan program berhenti merespons saat input habis.

## 9. Lampiran

Kode: https://github.com/dirosahdha-sketch/tugas-akhir-alprog-c-dhowy-harits-attarbanggi
Video: https://www.instagram.com/reel/DgsY8gqz9QB/?bqrl=MWR2M203bnV2d3Y5cw==
Dokumen lain: `usulan-masalah.md`, `rancangan.md`, `pengujian.md`, `catatan-proses.md`, `penggunaan-ai.md`, `README.md`