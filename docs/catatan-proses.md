# Catatan Proses

## Ringkasan per Tahap

**Tahap 1: Ide dan Rancangan**  
Menentukan permasalahan yang ingin diselesaikan, yaitu penentuan prioritas belajar untuk menghadapi UAS. Menyusun rumus perhitungan nilai UAS yang dibutuhkan, struktur `struct`, daftar fungsi, dan flowchart.

**Tahap 2: Draf Kode dan Perbaikan Dasar (v1 sampai v3)**  
Membuat struktur `struct`, fitur input mata kuliah, serta fungsi untuk menghitung nilai setiap komponen.

    **KENDALA**
    - Nilai tidak tampil dengan benar (tercetak 0) akibat variabel `i` tertimpa pada perulangan tugas, bobot UAS masuk ke `bobotUTS`, dan hasil perhitungan kehadiran masuk ke field UTS.
    - Format `%d` digunakan pada nilai yang seharusnya menggunakan `%.2f`.
    - Penggunaan variabel `j` diperlukan untuk perulangan di dalam perulangan lainnya.

**Tahap 3: Membuat Validasi Input (v4)**  
Membuat fungsi `inputAngka` menggunakan `while` untuk memvalidasi masukan pengguna serta memastikan total bobot mencapai 100%.

    **KENDALA**
    - Pertanyaan harus dijawab dua kali karena sisa input dari `scanf` sebelumnya belum dibersihkan.
    - Variabel `totalBobot` tidak diatur ulang saat memasukkan mata kuliah kedua.

    **SOLUSI**
    - Mengganti penggunaan `scanf` dengan fungsi `inputAngka`.
    - Mengatur ulang `totalBobot = 0` pada awal proses input setiap mata kuliah.

**Tahap 4: Menambahkan Fungsi Perhitungan Kebutuhan UAS (v5 dan v6)**  
Menghapus input nilai UAS, menambahkan tabel predikat, serta membuat perulangan untuk mencari predikat berdasarkan nilai yang diperoleh.

    **KENDALA**
    - Penulisan isi `namaGrade` mencampurkan tanda kutip satu dan dua, seperti `'E'`.

    **SOLUSI**
    - Menyamakan seluruh penulisan isi `namaGrade` menggunakan tanda kutip dua.
    - Menambahkan variabel `nilaiSementara`, `uasDibutuhkan`, dan `indeksGrade` ke dalam `struct`.

**Tahap 5: Menambahkan Fungsi Sorting dan Filtering (v7 dan v8)**  
Membuat fungsi Bubble Sort `urutkanPrioritas` untuk mengurutkan mata kuliah berdasarkan prioritas belajar. Menambahkan fitur rekap nilai komponen yang berada di bawah 60.

    **KENDALA**
    - Pencarian berdasarkan nama tidak sesuai dengan kebutuhan karena program harus menampilkan seluruh nilai yang masih berada di bawah batas target.

    **SOLUSI**
    - Mengganti fitur pencarian menjadi filtering untuk menampilkan seluruh nilai yang belum mencapai target.
    - Menggunakan `TARGET_KOMPONEN` sebagai batas nilai, dengan nilai tetap 60.

**Tahap 6: Menambahkan Menu dan Fitur Pencarian (v9 dan v10)**  
Membuat menu utama yang berjalan berulang hingga pengguna memilih opsi keluar serta menambahkan fitur pencarian nama mata kuliah menggunakan `strcmp`.

    **KENDALA**
    - Menu 1 hanya dapat menambahkan satu mata kuliah setiap kali dipilih.

    **SOLUSI**
    - Menambahkan input jumlah mata kuliah sehingga pengguna dapat memasukkan beberapa mata kuliah dalam satu kali pemilihan menu.
    - Membuat fungsi `cariMataKuliah` untuk menangani proses pencarian.

**Tahap 7: Menambahkan Detail Menu 4 (v11)**  
Mengembangkan hasil pencarian agar menampilkan nilai setiap komponen dan rekap untuk mata kuliah yang ditemukan.

    **KEPUTUSAN**
    - Menggunakan kembali fungsi `tampilRekap` agar proses rekap satu mata kuliah tidak perlu ditulis ulang.

    **IMPLEMENTASI**
    - Menambahkan fungsi `tampilNilai`.
    - Memanggil `tampilRekap(&matakul[posisi], 1, TARGET_KOMPONEN)` untuk menampilkan rekap satu mata kuliah.