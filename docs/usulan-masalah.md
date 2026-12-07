# Usulan Masalah: Sistem Penentu Prioritas Belajar UAS

Nama / NIM: Dhowy Harits Attarbanggi (2605580)
Kelas : 1B MKB


**Masalah.** 
Menjelang UAS, mahasiswa mengikuti beberapa mata kuliah sekaligus dengan waktu belajar terbatas. Nilai UTS, tugas, dan kehadiran sudah diketahui, tetapi nilai UAS yang dibutuhkan untuk mendapat predikat tertentu tidak langsung terlihat. Akibatnya waktu belajar dibagi rata atau mengikuti perasaan, bukan kebutuhan.

**Pengguna.** 
Mahasiswa yang mengambil dua mata kuliah atau lebih dengan komponen penilaian berbobot (UTS, tugas, kehadiran, UAS).

**Bukti konteks.** 
[ISI dengan sumber nyata, misalnya bobot penilaian dari RPS/silabus, tangkapan layar nilai di SIAKAD, atau pengalaman pribadi yang bisa dijelaskan]. Contoh hitungan dengan skala contoh (A ≥ 85, B ≥ 70): mata kuliah dengan nilai sementara 41,00 dan bobot UAS 40% butuh UAS 72,50 untuk B (A butuh 110, mustahil), sedangkan nilai sementara 62,50 dan bobot UAS 30% butuh UAS 75,00 untuk A. Kebutuhan tiap mata kuliah berbeda dan sulit ditebak tanpa menghitung.

**Solusi.** 
Aplikasi terminal berbahasa C. Pengguna memasukkan nama, bobot, dan nilai komponen (nilai UAS tidak diminta). Program menghitung nilai sementara, lalu nilai UAS yang dibutuhkan untuk predikat tertinggi yang masih mungkin dicapai, mengurutkan mata kuliah dari kebutuhan terbesar, dan merekap nilai komponen yang masih di bawah target.

```
UAS dibutuhkan = (batas nilai predikat − nilai sementara) / (bobot UAS / 100)
```

**Batasan.** 
Berjalan di terminal tanpa tampilan grafis. Skala predikat memakai tabel contoh yang harus disesuaikan dengan kampus. Maksimal 10 mata kuliah dan 20 nilai tugas per mata kuliah. Komponen tetap (UTS, tugas, kehadiran, UAS), total bobot harus 100.

**Rencana data.** 
Array `struct matkul` sebagai basis data (nama, bobot, nilai, hasil hitung). Tabel predikat berupa dua array paralel (nama dan batas nilai), urut dari tertinggi.

**Rencana sorting.** 
Bubble sort menurun berdasarkan `uasDibutuhkan` (fungsi `urutkanPrioritas`), sehingga mata kuliah yang paling berat muncul pertama.

**Rencana searching.** 
Filtering: penelusuran linear (linear search) ke seluruh data dengan syarat nilai komponen < 60, lalu semua yang cocok dicetak sebagai rekap "perlu diperbaiki" (fungsi `tampilRekap`). Berbeda dari pencarian satu hasil, penelusuran tidak berhenti di temuan pertama.