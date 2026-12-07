# Catatan Proses

## 1. Metode kerja

Program dikerjakan bertahap dengan pola **coding, pengujian, coding, pengujian**. Setiap langkah punya checkpoint: lanjut hanya bila uji lulus, dan versi yang berhasil disimpan sebagai cadangan. Bagian baru dicoba lebih dulu di program kecil terpisah, baru ditempel ke program besar sedikit demi sedikit.

## 2. Linimasa

| Tahap | Kegiatan | Hasil |
|---|---|---|
| Ide | menentukan masalah (prioritas belajar UAS), rumus, struct, fungsi, flowchart | rancangan awal |
| Draf kode | menulis struct dan input mata kuliah sendiri | berjalan, tetapi ada beberapa kesalahan (bagian 3) |
| Perbaikan dasar | memperbaiki loop, tipe data, cara cetak, cara hitung | nilai per komponen dan nilai akhir sesuai hitungan manual |
| Validasi | merancang `inputAngka` dengan `while`, cek total bobot 100 | input salah ditolak dan diulang |
| Penyederhanaan | meminta penjelasan dan kode yang lebih sederhana, dipecah jadi potongan kecil | program kecil untuk validator, rumus, dan loop predikat |
| Kebutuhan UAS | menghapus input nilai UAS, menambah tabel grade dan loop predikat | nilai sementara dan UAS dibutuhkan benar (4 mata kuliah) |
| Sorting | bubble sort `urutkanPrioritas` | urutan elektr, alpro, ranglis, pai sesuai harapan |
| Filtering | mengganti searching nama menjadi filtering nilai di bawah 60 | `tampilRekap` dengan batas tetap `TARGET_KOMPONEN` |
| Berikutnya | menu berulang, skala nilai kampus, pesan predikat E, dokumentasi final | direncanakan (v9) |

Penomoran versi mengikuti checkpoint yang dianjurkan: v4 (validasi), v5 (nilai sementara tanpa UAS), v6 (kebutuhan UAS), v7 (sorting), v8 (filtering). [Sesuaikan dengan nama file milikmu.]

## 3. Catatan kendala dan perbaikan

### Kelompok A: input dan struktur

| No | Gejala | Penyebab | Perbaikan |
|---|---|---|---|
| 1 | Nilai tugas tersimpan di mata kuliah yang salah | `for(int i...)` di dalam loop mata kuliah menimpa variabel `i` | gunakan nama berbeda (`j`) untuk loop dalam |
| 2 | Bobot UTS berubah, bobot UAS berisi angka acak | bobot UAS dibaca ke `bobotUTS` | baca ke `bobotUAS` |
| 3 | Bobot UAS berisi angka acak (kasus lain) | pertanyaan bobot UAS terlewat saat bobot dipindah ke atas | tambahkan input `bobotUAS` |
| 4 | Program menerima satu nilai tugas lebih banyak dari jumlah | nilai pertama dibaca sebelum jumlah ditanya, lalu loop berjalan sejumlah penuh | tanya jumlah dulu, lalu satu loop dari 0 |
| 5 | Risiko menulis di luar array | jumlah tugas tidak dibatasi | batasi sesuai ukuran array |
| 6 | Nama "Basis Data" terpotong dan input berikutnya kacau | `scanf("%s")` berhenti di spasi | `scanf(" %49[^\n]", ...)` |
| 7 | Pertanyaan harus dijawab dua kali | `inputAngka` dipasang tetapi `scanf` lama tidak dihapus | satu pertanyaan = satu pembacaan |
| 8 | Bobot tidak ditanya untuk mata kuliah ke-2 | penghitung `totalBobot` dibuat sekali dan tidak di-reset | `totalBobot = 0` di awal tiap putaran mata kuliah |

### Kelompok B: perhitungan dan tampilan

| No | Gejala | Penyebab | Perbaikan |
|---|---|---|---|
| 9 | Rata-rata tugas 72 padahal seharusnya 72,5 | total bertipe `int`, pembagian bilangan bulat | total bertipe `float` |
| 10 | Nilai desimal terpotong masuk fungsi | parameter `bobotSatuNilai` bertipe `int` | ubah ke `float` |
| 11 | Semua nilai tercetak `0` | `printf` memakai `%d` untuk nilai `float` | gunakan `%.2f` |
| 12 | Teks rapor menyambung, label ganda | tidak ada `\n`, label salah salin | tambah `\n`, perbaiki label |
| 13 | Nilai kehadiran menimpa nilai UTS | baris disalin dari UTS tetapi nama field tidak diganti | tulis ke `nilaiTotalKehadiran` |
| 14 | Peringatan tipe saat menghitung total tugas | array dikirim ke fungsi yang meminta satu `float` | kirim `rataRata(...)` |
| 15 | Peringatan di tabel grade | `'E'` (satu karakter) bercampur dengan `"A"` (teks) | semua isi memakai kutip dua |

### Kelompok C: desain

| No | Masalah | Keputusan |
|---|---|---|
| 16 | Program meminta nilai UAS, padahal tujuannya mencari nilai UAS | input nilai UAS dihapus; yang disimpan hanya bobotnya |

**Pelajaran utama:**
- Setelah menyalin sebuah baris, baca ulang setiap nama field satu per satu (kendala 3, 13).
- Variabel penghitung yang dipakai berulang harus di-reset di awal tiap putaran (kendala 8).
- Warning compiler sering menunjuk langsung ke penyebab (kendala 11, 14, 15).
- Pasang fungsi baru dengan mengganti pemanggilan lama, jangan menambah di sampingnya (kendala 7).

## 4. Keputusan desain

| Keputusan | Alasan |
|---|---|
| Validasi memakai `while`, bukan `if` | `if` hanya memeriksa sekali dan input salah tetap terpakai |
| Dua lapis validasi bobot | `inputAngka` menjaga tiap angka (0 sampai 100), `while` menjaga total bobot = 100 |
| Validator disederhanakan menjadi `scanf` + `while` + `getchar` | lebih mudah dipahami dibanding versi yang memakai fungsi baca baris dan konversi; konsekuensinya input seperti `12abc` diterima sebagai 12 |
| Bobot UAS minimal 1 | bobot 0 membuat rumus membagi dengan nol |
| Tabel grade berupa dua array paralel | sederhana; ganti skala cukup mengubah isi array dan `JML_GRADE` |
| Pencarian predikat dengan loop `while` dari predikat tertinggi | menghasilkan predikat tertinggi yang masih mungkin dicapai |
| Bubble sort dengan variabel `temp` bertipe `struct` | satu baris menyalin seluruh data satu mata kuliah |
| Searching diganti filtering | tujuan program adalah rekap semua nilai yang perlu diperbaiki, bukan mencari satu mata kuliah; filtering adalah linear search yang tidak berhenti di temuan pertama |
| Batas rekap tetap 60 lewat `#define TARGET_KOMPONEN 60` | permintaan pengguna; fungsi `tampilRekap` menerima batas sebagai parameter, jadi mudah diganti |
| Kode dibuat sederhana | agar mudah dipahami dan dipelajari |
