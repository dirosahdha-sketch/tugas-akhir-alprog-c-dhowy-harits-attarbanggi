# Sistem Penentu Prioritas Belajar UAS

Aplikasi terminal berbahasa C yang menghitung nilai UAS yang dibutuhkan untuk mendapat predikat tertinggi yang masih mungkin dicapai pada tiap mata kuliah, mengurutkan mata kuliah menurut kebutuhan tersebut, dan merekap nilai komponen yang masih di bawah 60.

Nama / NIM: Dhowy Harits Attarbanggi (2605580)
Kelas : 1B MKB

---

## 1. Masalah dan solusi

Menjelang UAS, mahasiswa harus membagi waktu belajar untuk beberapa mata kuliah. Nilai UTS, tugas, dan kehadiran sudah diketahui, tetapi nilai UAS yang dibutuhkan untuk predikat tertentu tidak langsung terlihat, sehingga waktu belajar sering dibagi rata atau mengikuti perasaan.

Program ini menerima bobot dan nilai komponen (nilai UAS tidak diminta), lalu menghasilkan:

1. nilai UAS yang dibutuhkan untuk predikat tertinggi yang masih mungkin, contoh: *"Kamu membutuhkan nilai UAS 72.50 untuk mendapat predikat B"*;
2. urutan prioritas belajar, kebutuhan UAS terbesar di urutan pertama;
3. rekap nilai komponen yang kurang dari 60, contoh: *"Nilai UTS perlu diperbaiki karena belum mencapai target"*.

## 2. Cara perhitungan

```
nilaiSementara = Σ (nilai komponen × bobot / 100)        (UTS, rata-rata tugas, kehadiran)
UAS dibutuhkan = (batas predikat − nilaiSementara) / (bobotUAS / 100)
```

- Predikat dicoba dari yang tertinggi. Program berhenti pada predikat pertama yang UAS-nya tidak lebih dari 100.
- UAS dibutuhkan ≤ 0 berarti predikat itu sudah aman tanpa UAS.
- Tabel predikat bawaan (contoh, dapat diganti sesuai kampus):

| Predikat | A | B | C | E |
|---|---|---|---|---|
| Batas nilai akhir | 85 | 70 | 55 | 0 |

## 3. Cara menjalankan

Syarat: compiler C (misalnya `gcc`).

```
gcc -Wall -Wextra -o uas kode/v8.c
./uas
```

Urutan input:

1. jumlah mata kuliah;
2. untuk tiap mata kuliah: nama; bobot UTS, UAS, tugas, kehadiran (total harus 100); nilai UTS; jumlah nilai tugas lalu tiap nilainya; nilai kehadiran.

Setelah semua data dimasukkan, program mencetak urutan prioritas lalu rekap nilai di bawah 60.

## 4. Contoh hasil

Data uji: empat mata kuliah (bobot UTS/UAS/Tugas/Kehadiran).

| Mata kuliah | Bobot | Nilai UTS | Tugas | Kehadiran |
|---|---|---|---|---|
| alpro | 30/40/20/10 | 60 | 70, 80 | 80 |
| elektr | 30/30/30/10 | 85 | 90 | 100 |
| ranglis | 25/50/15/10 | 100 | 100 | 100 |
| pai | 40/10/40/10 | 100 | 100 | 100 |

Keluaran urutan prioritas:

```
Prioritas ke-1 : elektr
Nilai sementara (tanpa UAS) : 62.50
Kamu membutuhkan nilai UAS 75.00 untuk mendapat predikat A

Prioritas ke-2 : alpro
Nilai sementara (tanpa UAS) : 41.00
Kamu membutuhkan nilai UAS 72.50 untuk mendapat predikat B

Prioritas ke-3 : ranglis
Nilai sementara (tanpa UAS) : 50.00
Kamu membutuhkan nilai UAS 70.00 untuk mendapat predikat A

Prioritas ke-4 : pai
Nilai sementara (tanpa UAS) : 90.00
Predikat A sudah aman, UAS tidak perlu nilai tinggi.
```

Alpro mendapat target B karena predikat A membutuhkan UAS 110 (mustahil). Pai berada paling bawah karena kebutuhannya negatif, artinya predikat A sudah aman tanpa UAS.

## 5. Struktur program

### Basis data

Array `struct matkul` menyimpan nama, bobot, nilai komponen, nilai sementara, UAS yang dibutuhkan, dan nomor predikat target. Tabel predikat berupa dua array paralel (`batasGrade` dan `namaGrade`), urut dari tertinggi ke terendah.

### Fungsi

| Fungsi | Tugas |
|---|---|
| `inputAngka(min, max)` | membaca angka dan mengulang pertanyaan sampai input berupa angka dalam rentang |
| `rataRata(data, length)` | rata-rata nilai tugas |
| `bobotSatuNilai(nilai, bobot)` | nilai × bobot / 100 |
| `hitungKebutuhanUAS(sementara, bobotUAS, batas)` | rumus UAS yang dibutuhkan |
| `urutkanPrioritas(data, jumlah)` | sorting |
| `tampilHasil(m, nomor)` | mencetak kebutuhan UAS dan predikat satu mata kuliah |
| `tampilRekap(data, jumlah, target)` | filtering nilai komponen di bawah batas |

### Algoritma

- **Sorting:** bubble sort menurun berdasarkan `uasDibutuhkan`. Pertukaran data memakai variabel sementara bertipe `struct matkul`.
- **Searching (filtering):** penelusuran linear atas seluruh mata kuliah dan seluruh nilai komponennya. Setiap nilai yang kurang dari `TARGET_KOMPONEN` (60) dicetak beserta selisihnya. Penelusuran tidak berhenti di temuan pertama.

### Validasi input

- Semua angka dibaca lewat `inputAngka`: huruf atau angka di luar rentang ditolak dan pertanyaan yang sama diulang.
- Total bobot keempat komponen harus tepat 100, jika tidak semua bobot ditanya ulang.
- Bobot UAS minimal 1 agar rumus tidak membagi dengan nol.
- Nama mata kuliah boleh berisi spasi.

## 6. Pengujian

Hasil perhitungan empat mata kuliah di atas sesuai dengan hitungan manual, begitu juga urutan prioritasnya. Kasus uji untuk rekap nilai di bawah 60, validasi input, dan urutan input terbalik beserta hasil yang diharapkan ada di [`pengujian.md`](pengujian.md).

## 7. Batasan

- Program memproses satu sesi: data dimasukkan, hasil dicetak, lalu program selesai. Tidak ada menu berulang.
- Skala predikat memakai tabel contoh dan harus disesuaikan dengan kampus.
- Maksimal 10 mata kuliah dan 20 nilai tugas per mata kuliah; nama maksimal 49 karakter.
- Bobot berupa bilangan bulat; input desimal untuk bilangan bulat dipotong.
- Batas rekap tetap 60, dan nilai tepat 60 tidak dianggap kurang.
- Pesan untuk predikat E ("sudah aman") tidak membedakan E sebagai predikat tidak lulus.
- Tidak ada pembulatan nilai akhir sebelum dicocokkan ke predikat.
- Data tersimpan di memori dan hilang saat program ditutup.
- Komponen penilaian tetap: UTS, tugas, kehadiran, UAS.

## 8. Isi repositori

| Berkas | Isi |
|---|---|
| `kode/v8.c` | kode program |
| [`usulan-masalah.md`](usulan-masalah.md) | masalah, pengguna, bukti konteks, solusi, batasan, rencana data, sorting, dan searching |
| [`rancangan.md`](rancangan.md) | flowchart, pseudocode, rancangan struct, daftar fungsi, satu kendala dan perbaikannya |
| [`laporan.md`](laporan.md) | laporan proyek: pendahuluan, metode, implementasi, hasil, pemenuhan syarat, batasan |
| [`pengujian.md`](pengujian.md) | data uji, kasus uji, hasil, dan batasan program |
| [`catatan-proses.md`](catatan-proses.md) | metode kerja, daftar kendala dan perbaikan, keputusan desain |
| [`penggunaan-ai.md`](penggunaan-ai.md) | pernyataan bantuan AI dan pembagian peran |

## 9. Penggunaan AI

AI (Claude, Anthropic) dipakai sebagai mentor untuk menjelaskan logika, memeriksa kode, dan memberi contoh kode yang dipasang serta diuji sendiri oleh penulis. Rincian pembagian peran ada di [`penggunaan-ai.md`](penggunaan-ai.md).