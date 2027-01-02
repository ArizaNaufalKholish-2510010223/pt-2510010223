# Rancangan Top-Down — Tiket Bus Antarkota

| Identitas | Keterangan |
| --- | --- |
| Mata kuliah | Pemrograman Terstruktur |
| Pertemuan | 15 — Rancangan dan Fitur Inti |
| Nama | Ariza Naufal Kholish |
| NPM | 2510010223 |
| Tema | Tiket Bus Antarkota, Modul 15–16 bagian B |

## 1. Masalah dan pengguna

Petugas loket di Banjarmasin perlu mengetahui berapa kursi yang masih bisa dijual untuk setiap keberangkatan. Petugas memilih kode rute, memasukkan jumlah tiket yang dipesan atau dibatalkan, lalu memeriksa sisa kursi dan nilai transaksi. Pekerjaan selesai ketika jumlah kursi dan rekap penjualan sesuai dengan transaksi, lalu data tersimpan dan dapat dibuka kembali. Program menghitung tiket per keberangkatan tanpa menyimpan identitas penumpang.

## 2. Data yang disimpan

Satu `Rute` mewakili satu keberangkatan. Larik `Rute daftar[MAKS]` menampung paling banyak 100 rute. Variabel `int jumlah` menyatakan banyaknya rute yang terisi. Indeks yang dipakai mulai dari 0 sampai `jumlah - 1`.

| Ruang struct | Tipe | Isi | Berubah setelah rute dibuat? |
| --- | --- | --- | --- |
| `kode` | `string` | Kode unik B00 sampai B99 | Tidak |
| `jam` | `string` | Jam berangkat dalam format 24 jam, misalnya 08:30 | Tidak |
| `kapasitas` | `int` | Jumlah kursi bus, 1 sampai 100 | Tidak |
| `tersedia` | `int` | Kursi yang belum terjual, dari 0 sampai kapasitas | Ya, saat pesan dan batal |
| `harga` | `int` | Harga satu tiket dalam rupiah, 1 sampai 1000000 | Tidak |
| `tujuan` | `string` | Kota tujuan, maksimal 24 karakter dan boleh berspasi | Tidak |

Format satu baris pada `rute.txt` adalah `kode jam kapasitas tersedia harga tujuan`. Program membaca satu baris dengan `getline`, memisahkan lima kolom pertama, lalu memakai sisa baris sebagai tujuan. Jika satu rute terpotong ke baris berikutnya, program berhenti tanpa menimpa berkas.

```text
B01 08:00 30 28 85000 Palangka Raya
```

Pada contoh itu, 30 − 28 = 2 tiket masih terjual. Pendapatan bersih rute tersebut adalah 2 × Rp85.000 = Rp170.000. Jumlah terjual dan pendapatan dihitung kembali dari data kursi sehingga pembatalan langsung mengurangi rekap.

## 3. Bagan hierarki

```text
main
├── muatDaftar
│   ├── adaIsi
│   ├── bacaRute
│   │   ├── adaIsi
│   │   ├── nilaiBulat
│   │   ├── kodeSah
│   │   └── jamSah
│   └── cariRute
├── bacaBulat
│   └── nilaiBulat
├── tampilkanRute
├── pesanTiket
│   ├── tampilkanRute
│   ├── bacaKode
│   │   └── kodeSah
│   ├── cariRute
│   └── bacaBulat
│       └── nilaiBulat
├── batalkanTiket
│   ├── tampilkanRute
│   ├── bacaKode
│   │   └── kodeSah
│   ├── cariRute
│   └── bacaBulat
│       └── nilaiBulat
├── cetakRekap
├── tambahRute
│   ├── bacaKode
│   │   └── kodeSah
│   ├── cariRute
│   ├── adaIsi
│   ├── jamSah
│   └── bacaBulat
│       └── nilaiBulat
└── simpanDaftar
```

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter | Kembalian | Tahap |
| --- | --- | --- | --- | ---: |
| `main` | Memuat rute, mengulang menu, dan memanggil penyimpanan saat memilih 0. | Tidak ada | `int` | 1 |
| `bacaBulat` | Meminta bilangan bulat dalam rentang sampai sah. | `string label, int bawah, int atas` | `int`, −1 jika input berakhir | 1 |
| `nilaiBulat` | Mengubah teks berisi digit menjadi bilangan dalam rentang yang ditentukan. | `string teks, int bawah, int atas` | `int`, −1 bila tidak sah | 1 |
| `adaIsi` | Memeriksa apakah ada karakter selain spasi, tab, atau akhir baris. | `string teks` | `bool` | 1 |
| `kodeSah` | Memeriksa huruf B dan dua angka. | `string kode` | `bool` | 2 |
| `bacaKode` | Meminta kode rute sampai formatnya sah. | Tidak ada | `string` | 2 |
| `cariRute` | Mencari indeks berdasarkan kode atau mengembalikan −1 bila tidak ada. | `const Rute daftar[], int jumlah, string dicari` | `int` | 2 |
| `tampilkanRute` | Menampilkan jadwal, harga, kapasitas, dan kursi tersedia. | `const Rute daftar[], int jumlah` | `void` | 2 |
| `pesanTiket` | Mengurangi kursi sesuai pesanan dan mencetak nilai pembelian. | `Rute daftar[], int jumlah` | `void` | 2 |
| `batalkanTiket` | Mengembalikan kursi yang terjual dan mencetak nilai pengembalian. | `Rute daftar[], int jumlah` | `void` | 2 |
| `cetakRekap` | Menjumlahkan tiket terjual dan pendapatan seluruh rute. | `const Rute daftar[], int jumlah` | `void` | 2 |
| `jamSah` | Memeriksa format jam dari 00:00 sampai 23:59. | `string jam` | `bool` | 3 |
| `tambahRute` | Menambahkan rute unik dengan semua kursi tersedia. | `Rute daftar[], int& jumlah` | `void` | 3 |
| `bacaRute` | Memisahkan satu baris menjadi enam ruang dan memeriksa isi setiap ruang. | `string baris, Rute& r` | `bool` | 3 |
| `muatDaftar` | Membaca dan memeriksa data setiap rute dari berkas. | `Rute daftar[], string nama_berkas` | `int`, jumlah rute atau −1 bila data rusak | 3 |
| `simpanDaftar` | Menulis seluruh rute ke berkas dan memeriksa keberhasilannya. | `const Rute daftar[], int jumlah, string nama_berkas` | `bool` | 3 |

## 5. Rencana tahap

| Tahap | Fungsi yang dirinci | Yang dapat dicoba |
| ---: | --- | --- |
| 1 | Sesuaikan `kerangka_awal.cpp` dengan `Rute`, prototipe, menu, `bacaBulat`, `nilaiBulat`, dan `adaIsi`. Fungsi lain masih berupa stub. | Pilihan di luar 0–5 ditolak dan setiap pilihan sah memanggil satu fungsi. |
| 2 | Lengkapi daftar rute, pencarian kode, pemesanan, pembatalan, dan rekap. | Data uji di larik berubah setelah transaksi dan totalnya dapat diperiksa. |
| 3 | Untuk pengembangan Pertemuan 16, lengkapi `bacaRute`, `muatDaftar`, `simpanDaftar`, dan fitur tambahan `tambahRute` dengan pemeriksaan `jamSah`. | Jalankan dari daftar kosong, tambah rute, simpan, lalu buka kembali. |

## 6. Uji yang direncanakan

Mulai setiap uji secara terpisah dengan B01 memiliki 30 kursi tersedia dan harga Rp85.000 per tiket, kecuali jika disebutkan lain.

| Uji | Langkah | Hasil yang diharapkan |
| --- | --- | --- |
| Normal | Pilih 2, masukkan B01 dan 3, lalu pilih 4. | Tersisa 27 kursi dan pendapatan Rp255.000. |
| Salah tipe | Masukkan `abc` pada menu, lalu 2, B01, `2.5`, dan 2. | Kedua masukan salah ditolak. Hanya 2 tiket dipesan. |
| Batas | Pesan 30 tiket B01, coba pesan lagi, lalu batalkan 31 sebelum memasukkan 30. | Bus penuh menolak pesanan. Pembatalan 31 ditolak dan 30 diterima. |
| Perubahan larik | Pesan 3 tiket B01 lalu batalkan 1. Periksa B01 dan B02. | B01 tersisa 28 kursi dengan pendapatan Rp170.000. B02 tetap. |
| Berkas | Pesan 2 tiket B01, pilih 0, buka ulang, lalu pilih 1 dan 4. | B01 tetap memiliki 28 kursi tersedia dan 2 tiket terjual. |
| Larik penuh | Dengan 100 rute, pilih 5. | Program menolak penambahan sebelum meminta kode. |
| Masukan panjang | Saat memesan B01, masukkan 1.000 huruf x diikuti angka 3 tanpa spasi. Setelah ditolak, masukkan 2. | Sisa kursi 28. Angka 3 di ujung baris pertama ikut ditolak. |
| Baris terpotong | Pada salinan data uji, pisahkan kapasitas dan kursi tersedia dengan Enter, lalu buka program. | Program menolak data dan tidak menimpa berkas. |
