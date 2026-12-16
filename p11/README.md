# P11 - Penjualan Tiket Pesawat

Program terminal C++ untuk membantu petugas menjual tiket pada lima rute penerbangan dari Banjar Baru. Petugas dapat melihat harga dan stok, melayani pembeli, mencetak struk, serta melihat rekap penjualan.

## Berkas

| Berkas | Isi |
| --- | --- |
| `rancangan.md` | Enam bagian rancangan top-down: masalah, data, bagan hierarki, tabel fungsi, rencana tahap, dan uji. |
| `tiket_pesawat.cpp` | Implementasi program dengan menu berulang, larik sejajar, dan enam fungsi pembantu. |
| `contoh_masukan.txt` | Contoh satu sesi penggunaan, termasuk masukan salah tipe dan dua pembeli. |
| `rancangan.docx` | Lembar rancangan awal; berkas yang dikumpulkan sebagai rancangan adalah `rancangan.md`. |

## Menjalankan program

Dari folder `p11`, jalankan:

```powershell
g++ -std=c++20 -Wall -Wextra -Wpedantic tiket_pesawat.cpp -o tiket_pesawat.exe
.\tiket_pesawat.exe
```

Periksa hasil uji yang direncanakan pada bagian 6 di `rancangan.md`. Program mencetak nominal sebagai bilangan bulat rupiah tanpa awalan `Rp` atau pemisah ribuan.

## Deklarasi AI - Label AI 1

- **Alat:** ChatGPT (Quantic Agent).
- **Untuk apa:** Menjelaskan umpan balik tentang format pengumpulan, membandingkan rancangan DOCX yang sudah diisi dengan modul dan kode, menata isi rancangan tersebut ke Markdown, serta memeriksa README dan contoh masukan. AI tidak digunakan untuk menulis algoritme atau fungsi C++.
- **Cara memeriksa:** Bandingkan enam bagian `rancangan.md` dengan `rancangan.docx`, cocokkan bagan dan tabel fungsi dengan `tiket_pesawat.cpp`, bangun program dengan perintah di atas, lalu jalankan lima uji pada bagian 6 rancangan.
