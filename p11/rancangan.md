# Rancangan Top-Down: Penjualan Tiket Pesawat

| Identitas | Isi |
| --- | --- |
| Nama / NPM | Ariza Naufal Kholish / 2510010223 |
| Pertemuan | 11 |
| Judul program | Penjualan Tiket Pesawat |

## 1. Masalah dan Pengguna

Program ini dipakai petugas untuk menjual tiket pesawat dari Banjar Baru ke lima tujuan. Petugas bisa melihat harga dan sisa kursi sebelum melayani pembeli. Setelah pembelian selesai, program mencetak struk, mengurangi stok, dan mencatat tiket yang terjual. Petugas juga bisa melihat total pendapatan serta rute yang paling laris.

## 2. Data yang Disimpan

Data tiap rute disimpan pada indeks yang sama di larik `nama`, `harga`, `stok`, dan `terjual`. Daya tampungnya 10 rute, tetapi yang dipakai saat ini hanya 5. Larik `beli` dipakai sementara untuk mencatat pesanan seorang pembeli.

| Larik atau variabel | Tipe | Isi | Berubah? |
| --- | --- | --- | --- |
| `nama[MAKS_MENU]` | `string[10]` | Nama tujuan penerbangan | Tidak |
| `harga[MAKS_MENU]` | `int[10]` | Harga satu tiket | Tidak |
| `stok[MAKS_MENU]` | `int[10]` | Sisa kursi untuk tiap rute | Ya |
| `terjual[MAKS_MENU]` | `int[10]` | Banyak tiket yang sudah terjual | Ya |
| `beli[MAKS_MENU]` | `int[10]` | Banyak tiket yang dipilih satu pembeli | Ya, selama transaksi |
| `jumlah_menu` | `int` | Banyak rute yang dipakai, yaitu 5 | Tidak |

Program tidak menyimpan data ke berkas; data penjualan hanya ada selama program berjalan.

## 3. Bagan Hierarki

```text
main() [menu berulang]
├── bacaBulat() [pilihan menu]
├── tampilkanMenu()
├── layaniPembeli()
│   ├── tampilkanMenu()
│   ├── bacaBulat() [nomor rute dan banyak tiket]
│   └── cetakStruk()
└── cetakRekap()
    └── indeksTerlaris()
```

## 4. Tabel Fungsi

| Fungsi | Tugas | Parameter (const?) | Kembalian | Tahap |
| --- | --- | --- | --- | ---: |
| `main()` | Menampilkan menu utama sampai petugas memilih selesai | Tidak ada | `int` | 1 |
| `tampilkanMenu()` | Menunjukkan harga dan sisa kursi tiap rute | `nama`, `harga`, `stok`: const; `jumlah`: int | `void` | 2 |
| `layaniPembeli()` | Mengurus pesanan satu pembeli | `nama`, `harga`: const; `stok`, `terjual`: diubah; `jumlah`: int | `void` | 3 |
| `cetakRekap()` | Menampilkan hasil penjualan dan rute terlaris | `nama`, `harga`, `terjual`: const; `jumlah`: int | `void` | 2 |
| `bacaBulat()` | Meminta angka sampai masuk ke rentang yang benar | `label`: string; `bawah`, `atas`: int | `int` | 2 |
| `cetakStruk()` | Menampilkan rincian pesanan dan menghitung totalnya | `nama`, `harga`, `beli`: const; `jumlah`: int | `int` | 3 |
| `indeksTerlaris()` | Mencari posisi rute dengan penjualan terbanyak | `terjual`: const; `jumlah`: int | `int` | 2 |

## 5. Rencana Tahap

| Tahap | Fungsi yang dirinci | Yang bisa dicoba |
| ---: | --- | --- |
| 1 | `main` dibuat lengkap; enam fungsi lainnya masih stub | Menu bisa dipilih berulang kali dan memanggil fungsi sementara |
| 2 | `bacaBulat`, `tampilkanMenu`, `indeksTerlaris`, `cetakRekap` | Masukan diperiksa; daftar rute dan rekap bisa dilihat |
| 3 | `cetakStruk`, `layaniPembeli` | Pembelian dan struk bisa dicoba; stok serta rekap ikut berubah |

## 6. Uji yang Direncanakan

1. **Pembelian biasa:** beli 2 tiket Jakarta. Total pada struk harus `2200000`, stok Jakarta tinggal 18, dan rekap mencatat 2 tiket terjual.
2. **Salah ketik:** masukkan `abc` saat memilih menu utama. Program harus meminta angka lagi, bukan berhenti.
3. **Melebihi stok:** coba beli 21 tiket Jakarta saat stoknya 20, lalu masukkan 20. Angka 21 harus ditolak. Setelah membeli 20 tiket, rute Jakarta harus dinyatakan habis.
4. **Dua pembeli:** pembeli pertama mengambil 2 tiket Jakarta. Pembeli kedua mengambil 1 tiket Jakarta dan 1 tiket Surabaya. Stok akhirnya 17 dan 24; total pendapatan `4150000`; Jakarta menjadi rute terlaris dengan 3 tiket.
5. **Tidak jadi membeli:** akhiri transaksi tanpa memilih rute. Rekap tetap menunjukkan pendapatan 0 dan pesan `Belum ada penjualan.`
