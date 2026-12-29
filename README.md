# BANTUIN
### Sistem Donasi dan Penggalangan Dana Berbasis Konsol dengan Antrean Verifikasi Kampanye

## Deskripsi
BANTUIN merupakan aplikasi donasi dan penggalangan dana berbasis konsol yang dikembangkan menggunakan bahasa pemrograman C++. Aplikasi ini dirancang untuk membantu pengelolaan kampanye donasi, proses verifikasi pengajuan kampanye, pencatatan transaksi donasi, serta pengelolaan data secara terstruktur.

## Fitur Utama
1. Menampilkan daftar kampanye donasi.
2. Mengajukan kampanye penggalangan dana.
3. Memverifikasi kampanye melalui antrean.
4. Melakukan donasi pada kampanye yang telah disetujui.
5. Menampilkan riwayat transaksi donasi.
6. Membatalkan transaksi donasi terakhir.
7. Mencari kampanye berdasarkan ID.
8. Mengurutkan kampanye berdasarkan dana terkumpul.
9. Menghapus data kampanye.

## Struktur Data dan Algoritma
- **Struct dan Pointer:** Merepresentasikan data kampanye dan transaksi serta mengelola data melalui pointer.
- **Singly Linked List:** Mengelola daftar kampanye.
- **Queue (FIFO):** Mengatur antrean verifikasi kampanye.
- **Stack (LIFO):** Mengelola transaksi dan pembatalan donasi terakhir.
- **Sequential Search:** Mencari kampanye berdasarkan ID.
- **Bubble Sort:** Mengurutkan kampanye berdasarkan jumlah dana terkumpul.

## Teknologi
- Bahasa pemrograman: C++
- Compiler: GCC / G++
- Penyimpanan data: File teks lokal (.txt)

## Cara Menjalankan Program

Kompilasi program menggunakan perintah:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o bantuin
```

Jalankan program:

```bash
./bantuin
```

## Penyimpanan Data
Aplikasi menggunakan empat file teks lokal:
- `kampanye.txt`
- `antrean.txt`
- `donasi.txt`
- `nomor_transaksi.txt`

File tersebut dibuat dan dikelola secara lokal oleh aplikasi saat dijalankan. File data lokal tidak disertakan dalam repository.

## Tujuan Proyek
Proyek ini dikembangkan sebagai pemenuhan tugas proyek mata kuliah Struktur Data, Program Studi Sistem Informasi, Universitas Amikom Yogyakarta.

## Repository
https://github.com/b-alvaro/BANTUIN
