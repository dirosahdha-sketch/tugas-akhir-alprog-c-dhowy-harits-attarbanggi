## Pernyataan Penggunaan AI

Saya menggunakan AI sebagai alat bantu dalam proses pengembangan program. Bantuan yang saya peroleh berupa arahan step-by-step, contoh dasar logika dan konsep pemrograman yang dapat diterapkan ke dalam program, serta bantuan debugging ketika saya mengalami kesulitan menemukan kesalahan dalam kode.

**Bagian yang terpengaruh** adalah proses perancangan logika, penyusunan algoritma, implementasi beberapa fungsi, serta proses debugging dan perbaikan kode.

**Kontribusi saya** adalah menentukan ide dan konsep awal program, merancang fitur yang ingin dikembangkan, memahami dan menginterpretasikan dasar logika yang diberikan AI ke dalam kode program, serta melakukan penyesuaian sesuai kebutuhan program.

**Cara saya memeriksa hasilnya** adalah dengan memahami kembali logika dan kode yang dihasilkan, memeriksa kesesuaian antara kode dengan tujuan program, melakukan pengujian menggunakan berbagai variasi data, serta memastikan hasil perhitungan dan fitur program berjalan sesuai dengan yang diharapkan. 

1. Prompt awal: meminta mentor merancang program

    Saya mahasiswa yang mengerjakan proyek tugas akhir, dan kamu adalah mentor yang membimbing saya. Saya diminta membuat aplikasi terminal sederhana yang menyelesaikan masalah nyata, dengan 4 fungsi, basis data (array atau struct), sorting dan searching, program yang tidak selesai sampai pengguna memilih keluar, dan validasi input. Ide saya: sistem prioritas belajar UAS yang menghitung nilai yang dibutuhkan untuk predikat lebih baik dari nilai komponen (tanpa UAS), mengurutkan mata kuliah dari kebutuhan terbesar, dan merekap nilai komponen yang perlu diperbaiki. Jelaskan langkah, logika, tipe data, fungsi, alur input, dan buatkan flowchart.

    Ringkasan keluaran: rumus nilai sementara dan UAS yang dibutuhkan, cara memilih predikat (dari tertinggi, turun bila kebutuhan lebih dari 100), usulan struct dan daftar fungsi, urutan input yang ramah pengguna

    Diterima: rumus, cara memilih predikat, daftar fungsi, alur input, dan rencana bertahap.
    Diubah: struct disederhanakan menjadi satu struct matkul dengan komponen tetap (UTS, tugas, kehadiran, UAS); tabel predikat memakai skala (A 90, B 80, C 60, D 40).
    Tidak dipakai: usulan struct terpisah untuk komponen dan untuk predikat.

2. Prompt konsep: membuat validator yang mengulang pertanyaan

    Prompt:
    bagaimana caranya membuat fungsi validator yang ketika inputnya tidak valid otomatis mengulang pertanyaan yang inputnya tidak valid tersebut??

    Ringkasan keluaran: polanya adalah perulangan while di dalam fungsi, pertanyaan ditampilkan lagi selama input salah, dan return hanya dijalankan saat input valid. Diberikan dua versi: scanf + while + membuang sisa ketikan. Dijelaskan juga bahwa pengulangan memakai while, bukan if, dan total bobot dicek dengan while terpisah.

    Diterima: pola while dan versi sederhana inputAngka(min, max).
    Diubah: rentang disesuaikan tiap pertanyaan (bobot UAS minimal 1, jumlah tugas 1 sampai 20), dan fungsi dipasang di semua input.

3. Prompt perubahan konsep: dari searching menjadi filtering

    Prompt:
    saya ingin mengubah searching menjadi filtering, saya ingin memfilter semua nilai termasuk nilai komponen bukan hanya hasil akhir menjadi sebuah rekap nilai apa saja yang perlu diperbaiki bukan sekedar hanya mencari nilai akhir dari suatu mata kuliah. saya ingin memfilter bukan hanya mencari

    Ringkasan keluaran: penjelasan beda searching (berhenti di temuan pertama) dan filtering (memeriksa semua data dengan satu syarat dan menghitung yang cocok), program kecil untuk memahaminya, lalu fungsi tampilRekap yang memeriksa UTS, nilai tugas, dan kehadiran terhadap batas nilai. Disebutkan bahwa filtering adalah penelusuran linear sehingga tetap dapat dianggap searching, dan sebaiknya dikonfirmasi ke dosen.

    Diterima: konsep filtering dan fungsi tampilRekap.
    Diubah: batas ditetapkan tetap 60 dan pencarian nama ditambahkan kembali sebagai menu 4.