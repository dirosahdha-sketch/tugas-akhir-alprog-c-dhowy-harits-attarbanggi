# Sistem Penentu Prioritas Belajar UAS

Nama / NIM: Dhowy Harits Attarbanggi (2605580)
Kelas : 1B MKB

Kode: https://github.com/dirosahdha-sketch/tugas-akhir-alprog-c-dhowy-harits-attarbanggi
Video: https://www.instagram.com/reel/DgsY8gqz9QB/?bqrl=MWR2M203bnV2d3Y5cw==
Dokumen lain: `usulan-masalah.md`, `rancangan.md`, `pengujian.md`, `catatan-proses.md`, `penggunaan-ai.md`, `laporan.md`

Aplikasi terminal berbahasa C yang menghitung nilai UAS yang dibutuhkan untuk mendapat predikat tertinggi yang masih mungkin dicapai pada tiap mata kuliah, mengurutkan mata kuliah menurut kebutuhan tersebut, dan merekap nilai komponen yang masih di bawah 60.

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

| Predikat          | A  | B  | C  | D  |
| Batas nilai akhir | 90 | 80 | 60 | 40 |

## 3. Cara menjalankan

**Urutan Input Data Program**

1. Pilih Menu 1 untuk melakukan input data lalu masukkan jumlah mata kuliah.

2. Untuk setiap mata kuliah, pengguna memasukkan:
   - Nama mata kuliah.
   - Bobot UTS, UAS, tugas, dan kehadiran (total bobot harus 100%).
   - Nilai UTS.
   - Jumlah nilai tugas, kemudian memasukkan setiap nilai tugas.
   - Nilai kehadiran.

3. Memilih menu program
    - Menu 2: Menampilkan Prioritas Belajar
        Menampilkan daftar mata kuliah yang telah diurutkan berdasarkan kebutuhan nilai UAS. Mata kuliah dengan kebutuhan nilai UAS yang lebih tinggi akan ditampilkan sebagai prioritas belajar yang lebih utama.

    - Menu 3: Menampilkan Rekap Nilai di Bawah Target
        Menampilkan seluruh komponen nilai mata kuliah yang belum mencapai target minimal 60, sehingga pengguna dapat mengetahui bagian yang masih perlu ditingkatkan.
        Menampilkan Rekap Nilai

    - Menu 4: Mencari Mata Kuliah
        Pengguna memasukkan nama mata kuliah yang ingin dicari. Jika ditemukan, program menampilkan detail nilai setiap komponen serta rekap nilai mata kuliah tersebut.

    - Menu 5: Menampilkan Rekap Nilai
        Menampilkan seluruh data mata kuliah beserta hasil perhitungan nilai sementara, yaitu nilai yang diperoleh dari UTS, tugas, dan kehadiran tanpa memasukkan nilai UAS.


## 4. Contoh hasil

Data uji: empat mata kuliah (bobot UTS/UAS/Tugas/Kehadiran).

| Mata kuliah | Bobot       | Nilai UTS | Tugas  | Kehadiran |
|-------------|-------------|-----------|--------|-----------|
| Algoritma   | 30/40/20/10 | 60        | 70, 80 | 80        |
| Elektronika | 30/30/30/10 | 85        | 90     | 100       |
| RL          | 25/50/15/10 | 100       | 100    | 100       |
| PP          | 40/10/40/10 | 100       | 100    | 100       |

Keluaran urutan prioritas:

```
Prioritas ke-1 : Elektronika
Nilai sementara (tanpa UAS) : 62.50
Kamu membutuhkan nilai UAS 75.00 untuk mendapat predikat A

Prioritas ke-2 : Algoritma
Nilai sementara (tanpa UAS) : 41.00
Kamu membutuhkan nilai UAS 72.50 untuk mendapat predikat B

Prioritas ke-3 : RL
Nilai sementara (tanpa UAS) : 50.00
Kamu membutuhkan nilai UAS 70.00 untuk mendapat predikat A

Prioritas ke-4 : PP
Nilai sementara (tanpa UAS) : 90.00
Predikat A sudah aman, UAS tidak perlu nilai tinggi.
```

Algoritma mendapat target B karena predikat A membutuhkan UAS 110 (mustahil). Pendidikan Pancasila berada paling bawah karena kebutuhannya negatif, artinya predikat A sudah aman tanpa UAS.

## 5. Struktur program

### Basis data

Array `struct matkul` menyimpan nama, bobot, nilai komponen, nilai sementara, UAS yang dibutuhkan, dan nomor predikat target. Tabel predikat berupa dua array paralel (`batasGrade` dan `namaGrade`), urut dari tertinggi ke terendah.

### Fungsi

| Fungsi                                            | Tugas |
|---|---|
| `inputAngka(min, max)`                            | membaca angka dan mengulang pertanyaan sampai input berupa angka dalam rentang |
| `rataRata(data, length)`                          | rata-rata nilai tugas |
| `bobotSatuNilai(nilai, bobot)`                    | nilai × bobot / 100 |
| `hitungKebutuhanUAS(sementara, bobotUAS, batas)`  | rumus UAS yang dibutuhkan |
| `urutkanPrioritas(data, jumlah)`                  | sorting |
| `tampilHasil(m, nomor)`                           | mencetak kebutuhan UAS dan predikat satu mata kuliah |
| `tampilRekap(data, jumlah, target)`               | filtering nilai komponen di bawah batas |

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

- Maksimal 20 mata kuliah dan 20 nilai tugas per mata kuliah; nama maksimal 49 karakter.
- Bobot berupa bilangan bulat; input desimal untuk bilangan bulat dipotong.
- Batas rekap tetap 60, dan nilai tepat 60 tidak dianggap kurang.
- Tidak ada pembulatan nilai akhir sebelum dicocokkan ke predikat.
- Data tersimpan di memori dan hilang saat program ditutup.
- Komponen penilaian tetap: UTS, tugas, kehadiran, UAS.

## 8. Isi repositori

| Berkas                                    | Isi                                                                                     |
|-------------------------------------------|-----------------------------------------------------------------------------------------|
| `main.c`                                  | kode program                                                                            |
| [`usulan-masalah.md`](usulan-masalah.md)  | masalah, pengguna, bukti konteks, solusi, batasan, rencana data, sorting, dan searching |
| [`rancangan.md`](rancangan.md)            | flowchart, pseudocode, rancangan struct, daftar fungsi, satu kendala dan perbaikannya   |
| [`laporan.md`](laporan.md)                | laporan proyek: pendahuluan, metode, implementasi, hasil, pemenuhan syarat, batasan     |
| [`pengujian.md`](pengujian.md)            | data uji, kasus uji, hasil, dan batasan program                                         |
| [`catatan-proses.md`](catatan-proses.md)  | metode kerja, daftar kendala dan perbaikan, keputusan desain                            |
| [`penggunaan-ai.md`](penggunaan-ai.md)    | pernyataan bantuan AI                                                                   |
