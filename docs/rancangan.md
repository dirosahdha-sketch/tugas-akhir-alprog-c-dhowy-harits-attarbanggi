# Rancangan dan Progres
## 1. Pseudocode

```
PROSEDUR tambahMataKuliah
    baca nama
    ULANGI
        baca bobotUTS, bobotUAS (1..100), bobotTugas, bobotKehadiran
        total = jumlah keempat bobot
    SAMPAI total = 100
    baca nilaiUTS
    baca jumlahTugas (1..20)
    UNTUK j = 1 .. jumlahTugas: baca nilai tugas ke-j
    baca nilaiKehadiran
    nilaiSementara = UTS x bobotUTS/100
                   + rataRata(tugas) x bobotTugas/100
                   + kehadiran x bobotKehadiran/100
    g = 0
    butuh = (batas[g] - nilaiSementara) / (bobotUAS/100)
    SELAMA butuh > 100 DAN g < jumlahGrade - 1
        g = g + 1
        butuh = (batas[g] - nilaiSementara) / (bobotUAS/100)
    simpan g dan butuh

PROSEDUR urutkanPrioritas (bubble sort menurun)
    UNTUK i = 0 .. n-2
        UNTUK j = 0 .. n-2
            JIKA data[j].butuh < data[j+1].butuh
                tukar data[j] dan data[j+1]

PROSEDUR tampilRekap (filtering, batas = 60)
    UNTUK setiap mata kuliah
        kurang = 0
        JIKA nilaiUTS < batas: cetak, kurang = kurang + 1
        JIKA rataRata(tugas) < batas: cetak, kurang = kurang + 1
        UNTUK setiap nilai tugas: JIKA < batas: cetak, kurang = kurang + 1
        JIKA nilaiKehadiran < batas: cetak, kurang = kurang + 1
        JIKA kurang = 0: cetak "semua nilai sudah mencapai target"

PROSEDUR menuTambah
    sisa = 10 - jumlahMatkul
    JIKA sisa = 0: cetak "data penuh"
    LAIN:
        baca jumlahTambah (1..sisa)
        ULANGI sebanyak jumlahTambah
            tambahMataKuliah ke posisi jumlahMatkul
            jumlahMatkul = jumlahMatkul + 1

FUNGSI cariMataKuliah(nama)
    UNTUK i = 0 .. n-1
        JIKA data[i].nama sama persis dengan nama: kembalikan i
    kembalikan -1
```

## 2. Rancangan struct dan data pendukung

```c
struct matkul {
    char  namaMatkul[50];

    float nilaiUTS;       int bobotUTS;       float nilaiTotalUTS;
                          int bobotUAS;       /* nilai UAS tidak disimpan: itu yang dicari */
    float nilaiTugas[20]; int jumlahNilaiTugas; int bobotTugas; float nilaiTotalTugas;
    float nilaiKehadiran; int bobotKehadiran; float nilaiTotalKehadiran;

    float nilaiSementara;   /* UTS + tugas + kehadiran (tanpa UAS) */
    float uasDibutuhkan;    /* hasil rumus */
    int   indeksGrade;      /* posisi predikat target di tabel grade */
};

#define JML_GRADE 4
#define TARGET_KOMPONEN 60

float batasGrade[JML_GRADE]   = {85, 70, 55, 0};          /* contoh, ganti sesuai kampus */
char  namaGrade[JML_GRADE][3] = {"A", "B", "C", "E"};
```

Basis data: array `struct matkul`. Tabel predikat: dua array paralel, nomor yang sama menunjuk batas dan hurufnya, urut dari tertinggi ke terendah.

## 3. Daftar fungsi

| Fungsi | Masukan | Hasil | Status v8 |
|---|---|---|---|
| `inputAngka(min, max)` | batas bawah dan atas | angka valid (mengulang sampai benar) | selesai |
| `rataRata(data, length)` | array nilai, jumlah | rata-rata | selesai |
| `bobotSatuNilai(nilai, bobot)` | nilai, bobot persen | nilai × bobot / 100 | selesai |
| `hitungKebutuhanUAS(sementara, bobotUAS, batas)` | tiga angka | UAS yang dibutuhkan | selesai |
| `urutkanPrioritas(data, jumlah)` | array matkul | array terurut menurun (sorting) | selesai |
| `tampilHasil(m, nomor)` | satu matkul, nomor urut | cetak kebutuhan UAS dan predikat | selesai |
| `tampilRekap(data, jumlah, target)` | array matkul, batas | cetak komponen di bawah batas (filtering) | selesai |
| menu utama (di `main`) | pilihan 0 sampai 3 | perulangan sampai pilih keluar | belum (v9) |
| simpan dan baca file | – | data tetap ada setelah program ditutup | opsional |

## 4. Kode non-final yang bisa dijalankan

Yang sudah bekerja di v8: input beberapa mata kuliah dengan validasi (angka dalam rentang, total bobot 100), hitung nilai sementara, hitung UAS yang dibutuhkan dan predikat target, urutan prioritas, dan rekap nilai komponen di bawah 60. Yang belum: menu berulang (program selesai setelah rekap) dan penyimpanan file.

## 5. Satu kendala dan upaya perbaikan

**Kendala:** semua nilai rapor tercetak `0`, padahal input sudah benar.

```c
printf("Nilai UTS : %d\n", bobotSatuNilai(matakul[i].nilaiUTS, matakul[i].bobotUTS));
```

**Penyebab:** `bobotSatuNilai` mengembalikan `float`, tetapi `printf` memakai `%d` (untuk bilangan bulat). Angka desimal dan bilangan bulat dibaca dari tempat yang berbeda, sehingga yang terbaca bukan nilai yang dimaksud. Data di variabel sebenarnya sudah benar.

**Perbaikan:** ganti `%d` dengan `%.2f`, dan tambahkan `\n`. Setelah itu nilai tercetak sesuai hitungan manual. Compiler sebenarnya sudah memberi warning pada baris ini saat memakai `-Wall -Wextra`.

**Pelajaran:** input yang salah tampil belum tentu input yang salah simpan. Periksa dulu apakah masalahnya di penyimpanan atau di cara mencetak, dan baca warning compiler.