#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <time.h>
#include <string.h>

#define MAX 26

int n;
char papan[MAX][MAX];
char solusi[MAX][MAX];

long long total_case = 0;
clock_t start_time;

bool validasi_ratu(int row[], int col[], int count) {
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (row[i] == row[j] || col[i] == col[j]) return false;
            if (abs(row[i] - row[j]) == 1 && abs(col[i] - col[j]) == 1) return false;
            if (abs(row[i] - row[j]) == 2 && abs(col[i] - col[j]) == 2) return false;
        }
    }
    return true;
}

bool pilih_ratu(int jenis, int row[], int col[], int total_jenis, int posisi_count[], int posisi_row[][MAX], int posisi_col[][MAX]){
    if (jenis == total_jenis){
        total_case++;
        if (total_case % 10000 == 0){
            double durasi = (double)(clock() - start_time) / CLOCKS_PER_SEC * 1000;

            printf("Sudah cek %lld kasus | Waktu: %.2f ms\n", total_case, durasi);
        }
        return validasi_ratu(row, col, total_jenis);
    }

    for (int i = 0; i < posisi_count[jenis]; i++) {
        row[jenis] = posisi_row[jenis][i];
        col[jenis] = posisi_col[jenis][i];

        if (pilih_ratu(jenis + 1, row, col, total_jenis, posisi_count, posisi_row, posisi_col)) return true;
    }

    return false;
}

int main(){
    char filename[100];

    printf("Masukkan nama file: ");
    if (scanf("%99s", filename) != 1){
        return 1;
    }

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("File tidak bisa dibuka.\n");
        return 1;
    }

    char line[100];
    n = 0;

    if (fgets(line, sizeof(line), fp) == NULL) {
        printf("File kosong.\n");
        fclose(fp);
        return 1;
    }

    n = strcspn(line, "\n");

    if (n <= 0 || n > 26) {
        printf("Ukuran tidak valid (1-26).\n");
        fclose(fp);
        return 1;
    }

    rewind(fp);

    bool huruf_ada[MAX] = {0};
    int jumlah_jenis = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fscanf(fp, " %c", &papan[i][j]);

            if (papan[i][j] < 'A' || papan[i][j] > 'Z') {
                printf("Karakter tidak valid.\n");
                fclose(fp);
                return 1;
            }

            if (!huruf_ada[papan[i][j] - 'A']) {
                huruf_ada[papan[i][j] - 'A'] = 1;
                jumlah_jenis++;
            }
        }
    }

    fclose(fp);

    if (jumlah_jenis != n) {
        printf("Jumlah jenis huruf harus sama dengan n.\n");
        return 1;
    }

    int freq[MAX] = {0};

    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            freq[papan[i][j] - 'A']++;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char temp = papan[i][j];

            if (freq[temp - 'A'] == 1) continue;

            bool ada = false;

            if (i > 0 && papan[i-1][j] == temp) ada = true;
            if (i < n-1 && papan[i+1][j] == temp) ada = true;
            if (j > 0 && papan[i][j-1] == temp) ada = true;
            if (j < n-1 && papan[i][j+1] == temp) ada = true;

            if (!ada) {
                printf("Huruf %c tidak bertetangga.\n", temp);
                return 1;
            }
        }
    }

    int jenis_list[MAX];
    int idx = 0;

    for (int i = 0; i < 26; i++){
        if (huruf_ada[i]){
            jenis_list[idx++] = 'A' + i;
        }
    }

    int posisi_row[MAX][MAX];
    int posisi_col[MAX][MAX];
    int posisi_count[MAX] = {0};

    for (int k = 0; k < jumlah_jenis; k++) {
        char huruf = jenis_list[k];

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (papan[i][j] == huruf) {

                    int id = posisi_count[k];
                    posisi_row[k][id] = i;
                    posisi_col[k][id] = j;
                    posisi_count[k]++;
                }
            }
        }
    }

    int row[MAX], col[MAX];

    total_case = 0;
    start_time = clock();

    bool ditemukan = false;

    ditemukan = pilih_ratu(0, row, col, jumlah_jenis, posisi_count, posisi_row, posisi_col);

    if (ditemukan) {
        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                solusi[i][j] = papan[i][j];
            }
        }

        for (int i = 0; i < jumlah_jenis; i++){
            solusi[row[i]][col[i]] = tolower(solusi[row[i]][col[i]]);
        }

        printf("\nKonfigurasi solusi:\n");

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++){
                printf("%c", solusi[i][j]);
            }
            printf("\n");
        }

        double durasi = (double)(clock() - start_time) / CLOCKS_PER_SEC * 1000;

        printf("Waktu pencarian: %.2f ms\n", durasi);
        printf("Banyak kasus yang ditinjau:  %lld kasus\n", total_case); 

        char jawab;
        printf("\nApakah Anda ingin menyimpan solusi? (Y/N): ");
        if (scanf(" %c", &jawab) != 1)
            return 1;

        if (jawab == 'Y' || jawab == 'y') {

            char outname[100];

            printf("\nNama file output: ");
            if (scanf("%99s", outname) != 1)
                return 1;

            FILE *out = fopen(outname, "w");
            if (!out) {
                printf("\nGagal membuat file.\n");
                return 1;
            }

            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++){
                    fprintf(out, "%c", solusi[i][j]);
                }
                fprintf(out, "\n");
            }

            fclose(out);
            printf("File berhasil disimpan.\n");
        }

    } else {
        printf("Tidak ditemukan solusi.\n");
    }

    return 0;
}