#include <stdio.h>

struct matkul {
    char namaMatkul[50];

    float nilaiUTS;
    int bobotUTS;
    float nilaiTotalUTS;

    float nilaiUAS;
    int bobotUAS;
    float nilaiTotalUAS;

    float nilaiTugas[10];
    int jumlahNilaiTugas;
    int bobotTugas;
    float nilaiTotalTugas;

    float nilaiKehadiran;
    int bobotKehadiran;
    float nilaiTotalKehadiran;

    float nilaiTotal;

};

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

int main(){
    int jumlahMatkul;

    printf("Masukkan Jumlah Mata Kuliah : ");
    scanf("%d", &jumlahMatkul);

    struct matkul matakul[jumlahMatkul];

    for(int i = 0; i < jumlahMatkul; i++){
        printf("\nMasukkan Nama Matkul : ");
        scanf("%s", matakul[i].namaMatkul);

        printf("Masukkan Bobot Nilai UTS : ");
        scanf("%d", &matakul[i].bobotUTS);

        printf("Masukkan Bobot Nilai UAS : ");
        scanf("%d", &matakul[i].bobotUAS);

        printf("Masukkan Bobot Nilai Tugas : ");
        scanf("%d", &matakul[i].bobotTugas);

        printf("Masukkan Bobot Nilai Kehadiran : ");
        scanf("%d", &matakul[i].bobotKehadiran);


        printf("Masukkan Nilai UTS : ");
        scanf("%f", &matakul[i].nilaiUTS);
        matakul[i].nilaiTotalUTS = bobotSatuNilai(matakul[i].nilaiUTS, matakul[i].bobotUTS);
        
        printf("Masukkan Nilai UAS : ");
        scanf("%f", &matakul[i].nilaiUAS);
        matakul[i].nilaiTotalUAS = bobotSatuNilai(matakul[i].nilaiUAS, matakul[i].bobotUAS);

        printf("Masukkan Jumlah Nilai Tugas : ");
        scanf("%d", &matakul[i].jumlahNilaiTugas);
        for(int j = 0; j < matakul[i].jumlahNilaiTugas; j++){
            printf("Masukkan Nilai Tugas ke-%d : ", j + 1);
            scanf("%f", &matakul[i].nilaiTugas[j]);
        }
        
        matakul[i].nilaiTotalTugas = bobotSatuNilai(rataRata(matakul[i].nilaiTugas, matakul[i].jumlahNilaiTugas), matakul[i].bobotTugas);
       
        printf("Masukkan Nilai Kehadiran : ");
        scanf("%f", &matakul[i].nilaiKehadiran);
        matakul[i].nilaiTotalKehadiran = bobotSatuNilai(matakul[i].nilaiKehadiran, matakul[i].bobotKehadiran);

        matakul[i].nilaiTotal = matakul[i].nilaiTotalUTS + matakul[i].nilaiTotalUAS + matakul[i].nilaiTotalTugas + matakul[i].nilaiTotalKehadiran;
    }



    printf("\n==== Rapor Mahasiswa ====\n");

    for(int i = 0; i < jumlahMatkul; i++){
        printf("\nMata Kuliah : %s\n", matakul[i].namaMatkul);
        printf("Nilai UTS : %.2f\n", matakul[i].nilaiTotalUTS);
        printf("Nilai UAS : %.2f\n", matakul[i].nilaiTotalUAS);
        printf("Nilai Tugas : %.2f\n", matakul[i].nilaiTotalTugas);
        printf("Nilai Kehadiran : %.2f\n", matakul[i].nilaiTotalKehadiran);
        printf("\nNilai Akhir : %.2f\n", matakul[i].nilaiTotal); 
    }
}