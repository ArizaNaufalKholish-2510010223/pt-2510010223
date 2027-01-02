# Tiket Bus Antarkota

Program konsol C++ untuk loket bus di Banjarmasin. Lima rute pada `rute.txt` dibuat dengan menu 5. Jam, kapasitas, dan tarif merupakan data latihan.

## Menjalankan di Git Bash

Buka folder `tugas_besar` di VS Code. Gunakan terminal Git Bash dari folder tersebut agar program membaca `rute.txt` yang disertakan.

```bash
export PATH="/c/msys64/ucrt64/bin:$PATH"
g++ -std=c++20 -Wall -Wextra -Wpedantic -g tiket_bus.cpp -o tiket_bus
./tiket_bus
```

Baris pertama mendahulukan pustaka MSYS2 UCRT64 untuk sesi terminal ini. Jika MSYS2 dipasang di lokasi lain, sesuaikan jalurnya. Pilih **0** untuk menyimpan sebelum menutup program. Berkas yang belum ada menghasilkan daftar kosong.

## Mencoba satu transaksi

1. Pilih **1** dan lihat rute **B01** ke Palangka Raya. Pada data awal tersedia 30 kursi.
2. Pilih **2**, ketik **B01**, lalu masukkan **3**. Nilai pembelian Rp255.000 dan kursi tersisa 27.
3. Pilih **3**, ketik **B01**, lalu masukkan **1**. Nilai pengembalian Rp85.000 dan kursi tersisa 28.
4. Pilih **4**. Rekap B01 menunjukkan 2 tiket dengan pendapatan Rp170.000.
5. Pilih **0**, jalankan kembali `./tiket_bus`, lalu pilih **1**. B01 tetap memiliki 28 kursi tersedia.

Untuk mencoba menu **5**, gunakan kode yang belum terpakai seperti `B06`, lalu isi kota tujuan, jam, kapasitas, dan harga. Kode memakai huruf B kapital dan dua angka. Satu kode mewakili satu keberangkatan. Pembatalan berdasarkan jumlah tiket terjual pada rute tersebut. Program belum mencatat nama penumpang atau nomor kursi.

## Asal materi setiap fungsi

P berarti pertemuan. Nomor halaman mengacu pada modul praktikum di [e-learning](https://elearning.uniska-bjm.ac.id/course/view.php?id=14310). Tabel mengikuti urutan definisi fungsi di `tiket_bus.cpp`. Nama fungsi khusus bus mengikuti [rancangan](rancangan.md) dan tema pada [Modul 15–16 bagian B](https://elearning.uniska-bjm.ac.id/mod/url/view.php?id=58589).

| Fungsi | Pertemuan dan halaman | Contoh kelas dan penerapannya |
| --- | --- | --- |
| `main` | P1 hlm. 3, P4 hlm. 7, P5, P11 hlm. 4, P14 hlm. 10 | Menu kasir memakai `do-while` dan `switch`. Program bus juga memuat rute saat dibuka. |
| `adaIsi` | P5, P7 hlm. 2–4 dan 9 | Telusuri karakter seperti validasi nama. `isspace` membantu menolak tujuan yang hanya berisi spasi atau tab. |
| `bacaBulat` | P2 hlm. 4, P7 hlm. 6–9, P9 hlm. 11, P11 hlm. 3–6 | P9 memberi latihan fungsi dengan batas bawah dan atas. Di sini satu baris dibaca utuh supaya `2abc` ditolak. |
| `nilaiBulat` | P3 hlm. 2, P5–6, P7 hlm. 2–4, P10 hlm. 6 | Terapkan pencarian berurutan seperti `cariNama` pada deretan digit, lalu hitung nilainya. |
| `kodeSah` | P4, P7 hlm. 9 dan 15 | Adaptasi latihan pemeriksaan NPM. Kode harus terdiri dari B dan dua digit. |
| `bacaKode` | P2 hlm. 4, P5, P7 hlm. 9, P14 hlm. 5 | Baca satu baris dan ulangi jika format kode keliru. |
| `cariRute` | P10 hlm. 6, P13 hlm. 7 | Adaptasi `cariNama` dan `cariNpm`. Kembalikan indeks atau −1 jika kode tidak ditemukan. |
| `tampilkanRute` | P6 hlm. 6, P11 hlm. 3–6, P13 hlm. 6 | Seperti `tampilkanMenu`, tampilkan setiap elemen larik dengan lebar kolom tetap. |
| `pesanTiket` | P3–4, P11 hlm. 5–6, P13 hlm. 6 | Adaptasi `layaniPembeli`. Jumlah tiket dibatasi stok, lalu kursi dikurangi dan biaya dihitung. |
| `batalkanTiket` | P3–4, P11 hlm. 6, P13 hlm. 6 | Balik perubahan stok pada contoh kasir. Batas pembatalan adalah kapasitas dikurangi kursi tersedia. |
| `cetakRekap` | P3, P5, P6 hlm. 6, P11 hlm. 5–7 | Seperti rekap kasir, akumulasikan jumlah terjual dan pendapatan semua rute. |
| `jamSah` | P4, P5, P7 hlm. 2–4 dan 9 | Periksa panjang, posisi titik dua, digit, dan batas waktu 00:00–23:59. |
| `tambahRute` | P9 hlm. 4–5, P10 hlm. 5, P13 hlm. 5–6, P14 hlm. 10 | Tambahkan satu `struct` selama larik belum penuh. `int& jumlah` memperbarui jumlah di `main`. |
| `bacaRute` | P7 hlm. 2–4, P10 hlm. 2, P13 hlm. 5, P14 hlm. 5–7 | Pisahkan satu baris ke dalam larik enam teks. Masukkan hasilnya ke parameter `Rute&`. |
| `muatDaftar` | P13 hlm. 6, P14 hlm. 5–7 | Gabungkan cara baca per baris pada `baca_berkas.cpp` dengan pemuatan larik pada `daftar_berkas.cpp`. |
| `simpanDaftar` | P14 hlm. 2 dan 7 | Ikuti `daftar_berkas.cpp`. Tulis satu rute per baris dan tempatkan nama kota paling akhir. |

### Contoh penelusuran

Saat petugas memasukkan `25`, `nilaiBulat` mencari posisi setiap karakter dalam `0123456789`. Digit pertama berada di indeks 2. Setelah membaca digit kedua, nilai menjadi 2 × 10 + 5 = 25. Jika batasnya 20, fungsi mengembalikan −1 sehingga `bacaBulat` meminta masukan baru. Ini penerapan pencarian dan akumulator untuk tiket bus.

### Fungsi pustaka dan pengaturan tampilan

| Materi | Pemakaian dalam program |
| --- | --- |
| P2 hlm. 4 dan P14 hlm. 5 | `getline` membaca satu baris dari papan ketik atau berkas. |
| P6 hlm. 6 | `setw`, `left`, `right`, `fixed`, dan `setprecision` mengatur kolom dan angka. Contoh kelas memakai dua angka desimal. Rekap memakai nol karena harga dalam rupiah utuh. |
| P7 hlm. 2 dan 9 | `length()` memberi panjang teks. Contoh validasi nama memakai `isdigit`. Penjelasan keluarga `<cctype>` juga mencantumkan `isspace`. |
| P14 hlm. 2 dan 5–7 | `ifstream` dan `ofstream` menangani berkas. `is_open()`, `fail()`, `eof()`, dan `close()` memeriksa atau menutup aliran berkas. |

P8 merupakan UTS. P12 membahas rekursi. Pencarian kode rute memakai perulangan karena larik tidak harus terurut.

## Penggunaan AI dan pemeriksaan

Tidak Memakai AI, AI 0
