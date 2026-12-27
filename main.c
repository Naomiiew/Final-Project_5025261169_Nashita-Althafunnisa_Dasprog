#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include <conio.h>
#include <windows.h>

#define MAX 100
typedef struct {
    char kategori[20], nama[50], deskripsi[100];
    int harga;
} Barang;

Barang data[MAX];
int jumlahBarang = 0;
char kategori[5][20] = {"Semen","Cat","Keramik","Sanitasi","Elektronik"};

// Angka positif tanpa titik atau huruf.
int angka(const char *s) {
    if (!*s || strspn(s,"0123456789") != strlen(s)) return 0;
    errno = 0;
    long n = strtol(s,NULL,10);
    if (errno || n > INT_MAX) return 0;
    return (int)n;
}

int teksValid(const char *s) {
    return s[strspn(s," \t")] && !strpbrk(s,"|\r\n");
}

int bacaData(void) {
    FILE *f = fopen("inventory.txt","r");
    if (!f) return 0;
    jumlahBarang = 0;
    char baris[256], harga[32];
    while (fgets(baris,sizeof baris,f)) {
        Barang b;
        baris[strcspn(baris,"\r\n")] = 0;
        char ekstra;
        int hasil = sscanf(baris,"%19[^|]|%49[^|]|%99[^|]|%31[0-9]%c",
                           b.kategori,b.nama,b.deskripsi,harga,&ekstra);
        if (hasil != 4 || jumlahBarang == MAX) {
            fclose(f);
            return 0;
        }

        int cocok = 0;
        for (int i=0; i<5; i++) {
            if (strcmp(b.kategori,kategori[i]) == 0) cocok = 1;
        }
        b.harga = angka(harga);
        if (!cocok || !b.harga || !teksValid(b.nama) || !teksValid(b.deskripsi)) {
            fclose(f);
            return 0;
        }
        data[jumlahBarang] = b;
        jumlahBarang++;
    }
    int berhasil = !ferror(f);
    fclose(f);
    return berhasil;
}

// Ganti file lama hanya setelah semua baris berhasil ditulis.
int simpanData(void) {
    FILE *f = fopen("inventory.tmp","w");
    if (!f) return 0;
    int ok = 1;
    for (int i=0; i<jumlahBarang; i++) {
        Barang b = data[i];
        if (fprintf(f,"%s|%s|%s|%d\n",b.kategori,b.nama,b.deskripsi,b.harga)<0)
            ok = 0;
    }
    if (fclose(f) != 0) ok = 0;
    if (ok) {
        ok = MoveFileExA("inventory.tmp","inventory.txt",MOVEFILE_REPLACE_EXISTING);
    }
    if (!ok) remove("inventory.tmp");
    return ok;
}

void input(const char *pesan, char *hasil, size_t ukuran) {
    char s[256];
    while (1) {
        printf("%s",pesan);
        fflush(stdout);
        if (!fgets(s,sizeof s,stdin)) exit(0);
        if (!strchr(s,'\n') && !feof(stdin)) {
            int c;
            while ((c=getchar())!='\n' && c!=EOF) {}
        } else {
            s[strcspn(s,"\r\n")] = 0;
            if (teksValid(s) && strlen(s)<ukuran) {
                strcpy(hasil,s);
                return;
            }
        }
        puts("Input kosong, terlalu panjang, atau mengandung |. Ulangi.");
    }
}

int nomor(const char *pesan, int batas) {
    char s[32];
    while (1) {
        input(pesan,s,sizeof s);
        int n = angka(s);
        if (n>=1 && n<=batas) return n;
        printf("Masukkan angka 1 sampai %d.\n",batas);
    }
}

void tampilkanData(void) {
    for (int k=0; k<5; k++) {
        printf("\n=== %s ===\n",kategori[k]);
        int ada = 0;
        for (int i=0; i<jumlahBarang; i++) {
            if (strcmp(data[i].kategori,kategori[k])==0) {
                printf("%d. %s | %s | Rp%d\n",i+1,data[i].nama,
                       data[i].deskripsi,data[i].harga);
                ada = 1;
            }
        }
        if (!ada) puts("Belum ada barang.");
    }
    printf("\nTotal barang: %d\n",jumlahBarang);
}

int tambahData(void) {
    if (jumlahBarang==MAX) { puts("Kapasitas penuh."); return 0; }
    Barang b;
    for (int i=0; i<5; i++) printf("%d. %s\n",i+1,kategori[i]);
    int k = nomor("Kategori: ",5)-1;
    strcpy(b.kategori,kategori[k]);
    input("Nama: ",b.nama,sizeof b.nama);
    input("Deskripsi: ",b.deskripsi,sizeof b.deskripsi);
    b.harga = nomor("Harga: ",INT_MAX);
    data[jumlahBarang] = b;
    jumlahBarang++;
    return 1;
}

int ubahData(void) {
    tampilkanData();
    if (!jumlahBarang) return 0;
    int i = nomor("Nomor barang: ",jumlahBarang)-1;
    printf("Ubah %s\n",data[i].nama);
    switch (nomor("1 Nama | 2 Deskripsi | 3 Harga | 4 Batal: ",4)) {
        case 1: input("Nama baru: ",data[i].nama,sizeof data[i].nama); break;
        case 2: input("Deskripsi baru: ",data[i].deskripsi,sizeof data[i].deskripsi); break;
        case 3: data[i].harga = nomor("Harga baru: ",INT_MAX); break;
        default: return 0;
    }
    return 1;
}

int hapusData(void) {
    tampilkanData();
    if (!jumlahBarang) return 0;
    int i = nomor("Nomor barang: ",jumlahBarang)-1;
    printf("Hapus %s? ",data[i].nama);
    char jawab[8];
    input("(Y/N): ",jawab,sizeof jawab);
    if (strcmp(jawab,"y") && strcmp(jawab,"Y")) return 0;
    // Geser barang setelah posisi yang dihapus.
    for (; i<jumlahBarang-1; i++) data[i]=data[i+1];
    jumlahBarang--;
    return 1;
}

int menu(void) {
    char judul[5][30] = {"(T)ambah Data", "(U)bah Data", "(H)apus Data",
                         "Tampi(L)kan Data", "(K)eluar"};
    int pilihan = 0;
    while (1) {
        system("cls");
        puts("=== TOKO BANGUNAN ===\n");
        for (int i=0; i<5; i++) {
            if (i == pilihan) printf(" >> %s\n", judul[i]);
            else printf("    %s\n", judul[i]);
        }
        puts("\nGunakan panah dan Enter atau huruf dalam kurung.");
        int tombol = _getch();
        if (tombol == 0 || tombol == 224) {
            tombol = _getch();
            if (tombol == 72) pilihan--;
            if (tombol == 80) pilihan++;
            if (pilihan < 0) pilihan = 4;
            if (pilihan > 4) pilihan = 0;
        } else {
            switch (tolower(tombol)) {
                case 13:  return pilihan;
                case 't': return 0;
                case 'u': return 1;
                case 'h': return 2;
                case 'l': return 3;
                case 'k': return 4;
            }
        }
    }
}

int main(void) {
    if (!bacaData()) {
        puts("Gagal membaca inventory.txt. Periksa folder dan format file.");
        return 1;
    }
    while (1) {
        int berubah=0;
        switch (menu()) {
            case 0: berubah=tambahData(); break;
            case 1: berubah=ubahData(); break;
            case 2: berubah=hapusData(); break;
            case 3: tampilkanData(); break;
            case 4: puts("Terima kasih!"); return 0;
        }
        if (berubah) {
            if (!simpanData()) {
                puts("Gagal menyimpan. Perubahan terakhir tidak tersimpan.");
                return 1;
            }
            puts("Perubahan tersimpan.");
        }
        puts("Tekan Enter untuk kembali.");
        while (_getch() != 13) {}
    }
}
