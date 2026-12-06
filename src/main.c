#include <stdio.h>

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

float batasGrade[4] = {85, 70, 55, 0};
char  namaGrade[4][3] = {"A", "B", "C", "E"};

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

float inputAngka(float min, float max) {
    float nilai = 0;
    int hasil;

    hasil = scanf("%f", &nilai);
    while (hasil != 1 || nilai < min || nilai > max) {
        printf("Input salah, masukkan angka %.0f sampai %.0f: ", min, max);
        while (getchar() != '\n');
        hasil = scanf("%f", &nilai);
    }
    while (getchar() != '\n');    /* buang sisa ketikan setelah input benar */
    return nilai;
}


int main(){
    int jumlahMatkul;
    int totalBobot = 0;
    int g;
    float butuh;

    printf("Masukkan Jumlah Mata Kuliah : ");
    jumlahMatkul = inputAngka(0,10);

    struct matkul matakul[jumlahMatkul];

    for(int i = 0; i < jumlahMatkul; i++){
        totalBobot = 0;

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
        matakul[i].nilaiUTS = inputAngka(0,100);
        matakul[i].nilaiTotalUTS = bobotSatuNilai(matakul[i].nilaiUTS, matakul[i].bobotUTS);

        printf("Masukkan Jumlah Nilai Tugas : ");
        matakul[i].jumlahNilaiTugas = inputAngka(0,20);
        for(int j = 0; j < matakul[i].jumlahNilaiTugas; j++){
            printf("Masukkan Nilai Tugas ke-%d : ", j + 1);
            matakul[i].nilaiTugas[j] = inputAngka(0, 100);

        }
        
        matakul[i].nilaiTotalTugas = bobotSatuNilai(rataRata(matakul[i].nilaiTugas, matakul[i].jumlahNilaiTugas), matakul[i].bobotTugas);
    
        printf("Masukkan Nilai Kehadiran : ");
        matakul[i].nilaiKehadiran = inputAngka(0,100);
        matakul[i].nilaiTotalKehadiran = bobotSatuNilai(matakul[i].nilaiKehadiran, matakul[i].bobotKehadiran);

        matakul[i].nilaiSementara = matakul[i].nilaiTotalUTS + matakul[i].nilaiTotalTugas + matakul[i].nilaiTotalKehadiran;

                g = 0;
        butuh = hitungKebutuhanUAS(matakul[i].nilaiSementara, matakul[i].bobotUAS, batasGrade[g]);

        while (butuh > 100 && g < 4 - 1) {
            g = g + 1;
            butuh = hitungKebutuhanUAS(matakul[i].nilaiSementara, matakul[i].bobotUAS, batasGrade[g]);
        }

        matakul[i].indeksGrade = g;
        matakul[i].uasDibutuhkan = butuh;
    }

        printf("\n==== Hasil Perhitungan ====\n");

    for(int i = 0; i < jumlahMatkul; i++){
        g = matakul[i].indeksGrade;

        printf("\nMata Kuliah : %s\n", matakul[i].namaMatkul);
        printf("Nilai sementara (tanpa UAS) : %.2f\n", matakul[i].nilaiSementara);

        if (matakul[i].uasDibutuhkan <= 0) {
            printf("Predikat %s sudah aman, UAS tidak perlu nilai tinggi.\n", namaGrade[g]);
        } else {
            printf("Kamu membutuhkan nilai UAS %.2f untuk mendapat predikat %s\n",
                   matakul[i].uasDibutuhkan, namaGrade[g]);
        }
    }
}