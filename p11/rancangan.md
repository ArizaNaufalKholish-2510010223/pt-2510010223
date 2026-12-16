# Rancangan Top-Down: Penjualan Tiket Pesawat

| Identitas | Keterangan |
| --- | --- |
| Mata kuliah | Pemrograman Terstruktur |
| Pertemuan | 11 - Perancangan Top-Down dan Penyempurnaan Bertahap |
| Nama | Ariza Naufal Kholish |
| NPM | 2510010223 |

## 1. Masalah dan pengguna

Program terminal ini membantu petugas menjual tiket untuk lima rute penerbangan dari Banjar Baru. Petugas dapat melihat harga dan stok, melayani beberapa pembeli, mencetak struk, serta melihat rekap penjualan. Satu sesi dianggap selesai ketika transaksi yang sah mengurangi stok, menambah jumlah tiket terjual, dan menghasilkan total pendapatan serta rute terlaris yang benar.

## 2. Data yang disimpan

Larik `nama`, `harga`, `stok`, dan `terjual` sejajar: indeks yang sama menunjuk rute yang sama. Kapasitasnya `MAKS_MENU = 10`, dengan lima rute aktif. Larik `beli` hanya dipakai selama satu transaksi di dalam `layaniPembeli`.

| Data | Tipe | Isi | Berubah saat program berjalan? |
| --- | --- | --- | --- |
| `nama[MAKS_MENU]` | `string[10]` | Nama rute penerbangan; lima slot terpakai. | Tidak |
| `harga[MAKS_MENU]` | `int[10]` | Harga tiket setiap rute dalam rupiah. | Tidak |
| `stok[MAKS_MENU]` | `int[10]` | Jumlah kursi yang masih tersedia pada setiap rute. | Ya |
| `terjual[MAKS_MENU]` | `int[10]` | Jumlah tiket yang terjual sejak program dibuka. | Ya |
| `beli[MAKS_MENU]` | `int[10]` | Jumlah tiket yang dipesan satu pembeli; larik lokal di `layaniPembeli`. | Ya, selama transaksi |
| `jumlah_menu` | `int` | Jumlah rute aktif, yaitu 5. | Tidak |

Program ini tidak menggunakan berkas penyimpanan.

## 3. Bagan hierarki fungsi

```text
main() [menu utama berulang]
├── bacaBulat() [pilihan menu]
├── tampilkanMenu()
├── layaniPembeli()
│   ├── tampilkanMenu()
│   ├── bacaBulat() [nomor rute dan banyak tiket]
│   └── cetakStruk()
└── cetakRekap()
    └── indeksTerlaris()
```

`tampilkanMenu` dan `bacaBulat` digambar pada setiap tempat pemanggilannya. `main` mengatur menu dan memanggil fungsi; rincian transaksi, struk, serta rekap berada dalam fungsi masing-masing.

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter dan perubahan data | Kembalian | Tahap |
| --- | --- | --- | --- | ---: |
| `main()` | Menjalankan menu utama secara berulang. | Tidak ada parameter. | `int` | 1 |
| `bacaBulat()` | Membaca bilangan bulat dalam rentang yang diizinkan. | `label`: `string`; `bawah`, `atas`: `int`. | `int` | 2 |
| `tampilkanMenu()` | Menampilkan daftar rute beserta harga dan stok. | `nama`, `harga`, `stok`: larik hanya baca (`const`); `jumlah`: `int`. | `void` | 2 |
| `indeksTerlaris()` | Menentukan indeks rute dengan penjualan terbanyak. | `terjual`: larik hanya baca (`const`); `jumlah`: `int`. | `int` | 2 |
| `cetakRekap()` | Mencetak ringkasan penjualan beserta rute terlaris. | `nama`, `harga`, `terjual`: larik hanya baca (`const`); `jumlah`: `int`. | `void` | 2 |
| `cetakStruk()` | Mencetak struk dan mengembalikan total pembelian. | `nama`, `harga`, `beli`: larik hanya baca (`const`); `jumlah`: `int`. | `int` | 3 |
| `layaniPembeli()` | Memproses satu transaksi hingga data penjualan diperbarui. | `nama`, `harga`: larik hanya baca (`const`); `stok`, `terjual`: larik yang diubah; `jumlah`: `int`. | `void` | 3 |

## 5. Rencana tahap

| Tahap | Fungsi yang dirinci | Yang dapat dicoba setelah tahap ini |
| ---: | --- | --- |
| 1 | `main` lengkap; enam fungsi lain berupa *stub*. | Menu berulang dapat dipilih dan setiap pilihan memanggil *stub* terkait. |
| 2 | `bacaBulat`, `tampilkanMenu`, `indeksTerlaris`, `cetakRekap`. | Masukan divalidasi; daftar rute dan rekap dapat ditampilkan. |
| 3 | `cetakStruk`, `layaniPembeli`. | Pembelian, struk, perubahan stok, dan rekap dapat diuji bersama. |

Setiap tahap direncanakan tetap dapat dibangun dan dijalankan sebelum fungsi tahap berikutnya dirinci.

## 6. Uji yang direncanakan

Nominal pada keluaran program dicetak sebagai bilangan bulat rupiah tanpa awalan `Rp` atau pemisah ribuan.

| No. | Jenis uji | Masukan atau langkah | Hasil yang diharapkan |
| ---: | --- | --- | --- |
| 1 | Alur normal | Beli 2 tiket Jakarta, lalu lihat rekap. | Struk menunjukkan `2200000`; rekap mencatat 2 tiket Jakarta; stok Jakarta menjadi 18. |
| 2 | Salah tipe | Ketik `abc` pada pilihan menu utama. | Masukan ditolak dan petugas diminta mengisi ulang tanpa menghentikan program. |
| 3 | Batas stok | Minta 21 tiket Jakarta saat stok 20, kemudian isi 20; pilih Jakarta lagi. | Permintaan 21 ditolak; pembelian 20 diterima; pilihan Jakarta berikutnya menyatakan stok habis. |
| 4 | Perubahan larik | Pembeli pertama membeli 2 Jakarta; pembeli kedua membeli 1 Jakarta dan 1 Surabaya; lalu lihat rekap. | Stok Jakarta menjadi 17 dan Surabaya 24; total rekap `4150000`; Jakarta terlaris dengan 3 tiket. |
| 5 | Transaksi kosong | Akhiri transaksi tanpa memilih rute. | Tidak ada pembelian; rekap tetap `0` dan menampilkan "Belum ada penjualan." |
