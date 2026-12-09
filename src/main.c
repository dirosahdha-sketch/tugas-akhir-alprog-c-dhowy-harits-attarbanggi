#include <stdio.h>
#include <string.h>

#define JML_GRADE 4
#define TARGET_KOMPONEN 60

struct matkul {
    char namaMatkul[50];

    float nilaiUTS;
    int bobotUTS;
    float nilaiTotalUTS;

    int bobotUAS;

    float nilaiTugas[20];
    int jumlahNilaiTugas;
    int bobotTugas;
    float nilaiTotalTugas;

    float nilaiKehadiran;
    int bobotKehadiran;
    float nilaiTotalKehadiran;

    float nilaiSementara;
    float nilaiTotal;

    float uasDibutuhkan;
    int indeksGrade;

};

float batasGrade[JML_GRADE] = {90, 80, 60, 40};
char  namaGrade[JML_GRADE][3] = {"A", "B", "C", "D"};
char cari[50];
int posisi;
float target;

float inputAngka(float min, float max) {
    float nilai = 0;
    int hasil;

    hasil = scanf("%f", &nilai);
    while (hasil != 1 || nilai < min || nilai > max) {
        printf("Input salah, masukkan angka %.0f sampai %.0f: ", min, max);
        while (getchar() != '\n');
        hasil = scanf("%f", &nilai);
    }
    while (getchar() != '\n');    
    return nilai;
}



float rataRata(float data[], int length){
    if (length <= 0) return 0;
    float total = 0;
    for (int i = 0; i < length; i++) total += data[i];
    return total / length;
}

float bobotSatuNilai(float nilai, int bobotNilai){
    float sum = nilai * (bobotNilai/100.0);

    return (float)sum;
}

float hitungKebutuhanUAS(float nilaiSementara, int bobotUAS, float batasNilai){
    float hasil;
    hasil = (batasNilai - nilaiSementara) / (bobotUAS / 100.0);
    return hasil;
}

void urutkanPrioritas(struct matkul data[], int jumlah){
    struct matkul temp;

    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - 1; j++) {
            if (data[j].uasDibutuhkan < data[j + 1].uasDibutuhkan) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

int cariMataKuliah(struct matkul data[], int jumlah, char cari[]){
    for (int i = 0; i < jumlah; i++){
        if (strcmp(data[i].namaMatkul, cari) == 0){
            return i;
        }
    }

    return -1;
}

void tampilNilai(struct matkul m){
    printf("\nNilai komponen:\n");
    printf("  UTS (bobot %d%%) : %.2f\n", m.bobotUTS, m.nilaiUTS);

    for (int j = 0; j < m.jumlahNilaiTugas; j++){
        printf("  Tugas ke-%d : %.2f\n", j + 1, m.nilaiTugas[j]);
    }

    printf("  Rata-rata tugas (bobot %d%%) : %.2f\n", m.bobotTugas, rataRata(m.nilaiTugas, m.jumlahNilaiTugas));
    printf("  Kehadiran (bobot %d%%) : %.2f\n", m.bobotKehadiran, m.nilaiKehadiran);
    printf("  UAS (bobot %d%%)\n", m.bobotUAS);
}

void tampilRekap(struct matkul data[], int jumlah, float target){
    int jumlahKurang;
    float rt;

    printf("\n==== Rekap Nilai yang Perlu Diperbaiki (target %.0f) ====\n", target);

    for (int i = 0; i < jumlah; i++){
        jumlahKurang = 0;
        printf("\nMata Kuliah : %s\n", data[i].namaMatkul);

        if (data[i].nilaiUTS < target){
            printf("  Nilai UTS perlu diperbaiki karena belum mencapai target (nilai %.2f)\n",
                   data[i].nilaiUTS);
            jumlahKurang = jumlahKurang + 1;
        }

        for (int j = 0; j < data[i].jumlahNilaiTugas; j++){
            if (data[i].nilaiTugas[j] < target){
                printf("  Tugas ke-%d perlu diperbaiki karena belum mencapai target (nilai %.2f)\n",
                       j + 1, data[i].nilaiTugas[j]);
                jumlahKurang = jumlahKurang + 1;
            }
        }

        if (data[i].nilaiKehadiran < target){
            printf("  Nilai kehadiran perlu diperbaiki karena belum mencapai target (nilai %.2f)\n",
                   data[i].nilaiKehadiran);
            jumlahKurang = jumlahKurang + 1;
        }

        if (jumlahKurang == 0){
            printf("  Semua nilai sudah mencapai target.\n");
        }
    }
}

void tampilHasil(struct matkul m, int nomor){
    int g = m.indeksGrade;

    printf("\nPrioritas ke-%d : %s\n", nomor, m.namaMatkul);
    printf("Nilai sementara (tanpa UAS) : %.2f\n", m.nilaiSementara);

    if (m.uasDibutuhkan > 100) {
        printf("Target predikat %s tidak dapat dicapai.\n", namaGrade[g]);
    }
    else if (m.uasDibutuhkan <= 0) {
        printf("Predikat %s sudah aman.\n", namaGrade[g]);
    }
    else {
        printf("Kamu membutuhkan nilai UAS %.2f untuk mendapat predikat %s\n",
            m.uasDibutuhkan, namaGrade[g]);
    }
}

void tampilSemuaMatkul(struct matkul data[], int jumlah) {
    for (int i = 0; i < jumlah; i++) {
        printf("\nMata Kuliah: %s\n", data[i].namaMatkul);
        tampilNilai(data[i]);
    }
}

int main(){
    struct matkul matakul[20];
    int jumlahMatkul = 0;
    int pilihan = -1;
    int totalBobot;
    int g;
    int i;
    int k;
    int sisa;
    int jumlahTambah;
    int posisi;
    float butuh;
    char cari[50];

    while (pilihan != 0){
        printf("\n===== PRIORITAS BELAJAR UAS =====\n");
        printf("1. Tambah mata kuliah\n");
        printf("2. Lihat urutan prioritas belajar\n");
        printf("3. Rekap nilai yang perlu diperbaiki\n");
        printf("4. Cari mata kuliah\n");
        printf("5. Lihat data yang telah diinput\n");
        printf("0. Keluar\n");
        printf("Pilihan : ");
        pilihan = inputAngka(0, 5);

        if (pilihan == 1){

            sisa = 20 - jumlahMatkul;

            if (sisa == 0){
                printf("\nData penuh (maksimal 20 mata kuliah).\n");
            } else {
                printf("\nBerapa mata kuliah yang ingin ditambahkan (1-%d) : ", sisa);
                jumlahTambah = inputAngka(1, sisa);

                for (k = 1; k <= jumlahTambah; k++){
                    i = jumlahMatkul;
                    totalBobot = 0;

                    printf("\n--- Mata kuliah ke-%d dari %d yang ditambahkan ---\n", k, jumlahTambah);
                    printf("Nama mata kuliah: ");
                    scanf(" %49[^\n]", matakul[i].namaMatkul);

                    while (totalBobot != 100)
                    {
                        printf("\nMasukkan Bobot Nilai UTS : ");
                        matakul[i].bobotUTS = inputAngka(0, 100);

                        printf("Masukkan Bobot Nilai UAS : ");
                        matakul[i].bobotUAS = inputAngka(1, 100);

                        printf("Masukkan Bobot Nilai Tugas : ");
                        matakul[i].bobotTugas = inputAngka(0, 100);

                        printf("Masukkan Bobot Nilai Kehadiran : ");
                        matakul[i].bobotKehadiran = inputAngka(0, 100);

                        totalBobot = matakul[i].bobotUTS + matakul[i].bobotUAS + matakul[i].bobotTugas + matakul[i].bobotKehadiran;

                        if(totalBobot != 100){
                            printf("Nilai tidak valid, Total Bobot = %d. Total harus tepat 100!!\n", totalBobot);
                        }
                    }

                    printf("\nMasukkan Nilai UTS : ");
                    matakul[i].nilaiUTS = inputAngka(0, 100);
                    matakul[i].nilaiTotalUTS = bobotSatuNilai(matakul[i].nilaiUTS, matakul[i].bobotUTS);

                    printf("Masukkan Jumlah Nilai Tugas (1-20) : ");
                    matakul[i].jumlahNilaiTugas = inputAngka(1, 20);
                    for(int j = 0; j < matakul[i].jumlahNilaiTugas; j++){
                        printf("Masukkan Nilai Tugas ke-%d : ", j + 1);
                        matakul[i].nilaiTugas[j] = inputAngka(0, 100);
                    }
                    matakul[i].nilaiTotalTugas = bobotSatuNilai(rataRata(matakul[i].nilaiTugas, matakul[i].jumlahNilaiTugas), matakul[i].bobotTugas);

                    printf("Masukkan Nilai Kehadiran : ");
                    matakul[i].nilaiKehadiran = inputAngka(0, 100);
                    matakul[i].nilaiTotalKehadiran = bobotSatuNilai(matakul[i].nilaiKehadiran, matakul[i].bobotKehadiran);

                    matakul[i].nilaiSementara = matakul[i].nilaiTotalUTS + matakul[i].nilaiTotalTugas + matakul[i].nilaiTotalKehadiran;

                    g = 0;
                    butuh = hitungKebutuhanUAS(matakul[i].nilaiSementara, matakul[i].bobotUAS, batasGrade[g]);
                    while (butuh > 100 && g < JML_GRADE - 1) {
                        g = g + 1;
                        butuh = hitungKebutuhanUAS(matakul[i].nilaiSementara, matakul[i].bobotUAS, batasGrade[g]);
                    }
                    matakul[i].indeksGrade = g;
                    matakul[i].uasDibutuhkan = butuh;

                    jumlahMatkul = jumlahMatkul + 1;
                    printf("\nData %s berhasil ditambahkan.\n", matakul[i].namaMatkul);
                }
            }

        } else if (pilihan == 2){

            if (jumlahMatkul == 0){
                printf("\nBelum ada data. Pilih menu 1 dulu.\n");
            } else {
                urutkanPrioritas(matakul, jumlahMatkul);
                printf("\n==== Urutan Prioritas Belajar ====\n");
                for (i = 0; i < jumlahMatkul; i++){
                    tampilHasil(matakul[i], i + 1);
                }
            }

        } else if (pilihan == 3){

            if (jumlahMatkul == 0){
                printf("\nBelum ada data. Pilih menu 1 dulu.\n");
            } else {
                urutkanPrioritas(matakul, jumlahMatkul);
                tampilRekap(matakul, jumlahMatkul, TARGET_KOMPONEN);
            }

        } else if (pilihan == 4){

            if (jumlahMatkul == 0){
                printf("\nBelum ada data. Pilih menu 1 dulu.\n");
            } else {
                urutkanPrioritas(matakul, jumlahMatkul);

                printf("\nMasukkan nama mata kuliah yang dicari : ");
                scanf(" %49[^\n]", cari);

                posisi = cariMataKuliah(matakul, jumlahMatkul, cari);

                if (posisi == -1){
                    printf("Mata kuliah %s tidak ditemukan.\n", cari);
                } else {
                    tampilHasil(matakul[posisi], posisi + 1);
                    tampilNilai(matakul[posisi]);
                    tampilRekap(&matakul[posisi], 1, TARGET_KOMPONEN);
                }
            } 

        } else if (pilihan == 5){

            if (jumlahMatkul == 0){
                printf("\nBelum ada data. Pilih menu 1 dulu.\n");
            } else {
                tampilSemuaMatkul(matakul, jumlahMatkul);
            }
        } else {
        printf("\nTerima kasih, program selesai.\n");
        }
    }

    return 0;
}