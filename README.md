Final Project Dasar Pemrograman
Inventory Toko Bangunan

Nama : Nashita Althafunnisa
NRP : 5025261169
Kelas : Dasprog C

Tentang Program

Program ini dibuat untuk membantu mengelola data
barang di sebuah toko bangunan. Di Programnya,
Kita bisa nambahin barang baru, mengubah data
barang, hapus barang yang udah ngga dijual,
dan lihat seluruh daftar barang yang ada.

Barangnya dibagi jadi 5 kelompok, yaitu
semen, cat, keramik, sanitasi, dan elektronik.

Data barang disimpan dalam file teks, jadi saat
program ditutup dan dijalankan kembali, data yang
sebelumnya udah dimasukin masih bisa diakses.

Isi File

- main.c (isinya codingan utama program)
- inventory.txt (tempat nyimpan data barang)
- README.md ( penjelasan dan cara pakai program)

Format Penyimpanan Data

Dlm file inventory.txt nya itu, 1 baris ngewakilin satu
barang, dan setiap data dipisahkan menggunakan tanda "|".

Format:
Kategori|Nama Barang|Deskripsi|Harga

Cnth:
Semen|Semen Gresik|50 kg|70000
Cat|Nippon Paint|Putih 5 kg|150000

Cara ngejalain Program

1. Simpan main.c dan inventory.txt dalam satu folder.
2. Buka file main.c menggunakan Code::Blocks.
3. Pilih Build and Run atau tekan F9 buat compile
   dan ngejalanin program.

Cara pakai

Setelah program dijalankan, akan muncul 5 pilihan menu.
Untuk memilih menu, pengguna bisa menggunakan tombol
panah atas dan bawah lalu menekan Enter, atau langsung tekan huruf yang ada di dalam tanda kurung.

- (T)ambah Data

  Pilih kelompok barang dulu, terus
  Masukin nama barang, deskripsi, sama harga.

- (U)bah Data

  Pilih nomor barang yang ingin diubah, kemudian pilih
  Kalo pengen mengubah nama, deskripsi, atau harganya.

- (H)apus Data

  Nanti Pilih nomor barang yang ingin dihapus. Programnya bakalan minta konfirmasi sblm menghapus barang tersebut.

- Tampi(L)kan Data

  Daftar barang bakalan ditampilin sesuai sama
  kelompoknya masing-masing.

- (K)eluar

  Pilih menu yg ini kalo udah selesai pake program.

Data di inventory.txt otomatis diperbarui setiap
kali ada barang yg ditambahin, diubah, atau dihapus.