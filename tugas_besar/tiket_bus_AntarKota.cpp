// Tiket Bus Antarkota - Pemrograman Terstruktur, Pertemuan 15.
// Dikembangkan dari kerangka_awal.cpp dengan pola berkas SiNilai v1.1.
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 100;
const int MAKS_KURSI = 100;
const int MAKS_HARGA = 1000000;
const int MAKS_TUJUAN = 24;
const string BERKAS = "rute.txt";

// Satu rute mewakili satu keberangkatan dari Banjarmasin.
struct Rute {
    string kode;
    string jam;
    int kapasitas;
    int tersedia;
    int harga;
    string tujuan;
};

// Pembantu umum
int bacaBulat(string label, int bawah, int atas);
int nilaiBulat(string teks, int bawah, int atas);
bool adaIsi(string teks);
bool kodeSah(string kode);
bool jamSah(string jam);
string bacaKode();
int cariRute(const Rute daftar[], int jumlah, string dicari);

// Satu fungsi untuk setiap pilihan menu
void tampilkanRute(const Rute daftar[], int jumlah);
void pesanTiket(Rute daftar[], int jumlah);
void batalkanTiket(Rute daftar[], int jumlah);
void cetakRekap(const Rute daftar[], int jumlah);
void tambahRute(Rute daftar[], int& jumlah);

// Berkas teks (Pertemuan 14)
bool bacaRute(string baris, Rute& r);
int muatDaftar(Rute daftar[], string nama_berkas);
bool simpanDaftar(const Rute daftar[], int jumlah, string nama_berkas);

int main() {
    Rute daftar[MAKS];
    cout << "=== Tiket Bus Antarkota | Loket Banjarmasin ===\n";
    int jumlah = muatDaftar(daftar, BERKAS);
    if (jumlah < 0) {
        cout << "Periksa " << BERKAS << ". Data lama tidak ditimpa.\n";
        return 1;
    }
    if (jumlah > 0) {
        cout << "Dimuat " << jumlah << " rute dari " << BERKAS << ".\n";
    } else {
        cout << "Daftar kosong. Gunakan menu 5 untuk menambah rute.\n";
    }

    int pilihan = 0;
    do {
        cout << "\n1. Daftar rute\n";
        cout << "2. Pesan tiket\n";
        cout << "3. Batalkan tiket\n";
        cout << "4. Rekap penjualan\n";
        cout << "5. Tambah rute\n";
        cout << "0. Simpan dan selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 5);

        switch (pilihan) {
            case 1:
                tampilkanRute(daftar, jumlah);
                break;
            case 2:
                pesanTiket(daftar, jumlah);
                break;
            case 3:
                batalkanTiket(daftar, jumlah);
                break;
            case 4:
                cetakRekap(daftar, jumlah);
                break;
            case 5:
                tambahRute(daftar, jumlah);
                break;
            case 0:
                if (!simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Gagal menyimpan ke " << BERKAS << ".\n";
                    return 1;
                }
                cout << "Tersimpan " << jumlah << " rute ke " << BERKAS << ".\n";
                break;
            default:
                cout << "\nMasukan berakhir. Perubahan belum disimpan.\n";
                return 1;
        }
    } while (pilihan != 0);
    return 0;
}

// P7: periksa karakter satu per satu. isspace juga mengenali tab.
bool adaIsi(string teks) {
    int panjang = teks.length();
    for (int i = 0; i < panjang; i++) {
        int karakter = teks[i];
        if (karakter < 0 || !isspace(karakter)) {
            return true;
        }
    }
    return false;
}

// P7 dan P11: ulangi pertanyaan sampai seluruh baris berisi angka yang sah.
int bacaBulat(string label, int bawah, int atas) {
    string teks;
    int nilai;
    do {
        cout << label << " (" << bawah << " sampai " << atas << "): ";
        if (!getline(cin, teks)) {
            return -1;
        }
        nilai = nilaiBulat(teks, bawah, atas);
        if (nilai == -1) {
            cout << "Masukkan bilangan bulat dari " << bawah << " sampai " << atas << ".\n";
        }
    } while (nilai == -1);
    return nilai;
}

// P7 dan P10: cari posisi setiap karakter di deretan angka. Posisi '5' adalah 5.
// Nilai -1 menandakan teks kosong, karakter salah, atau angka di luar rentang.
int nilaiBulat(string teks, int bawah, int atas) {
    const string ANGKA = "0123456789";
    int panjang = teks.length();
    int awal = 0;
    int akhir = panjang - 1;
    while (awal < panjang && teks[awal] >= 0 && isspace(teks[awal])) {
        awal++;
    }
    while (akhir >= awal && teks[akhir] >= 0 && isspace(teks[akhir])) {
        akhir--;
    }
    if (awal > akhir) {
        return -1;
    }

    int nilai = 0;
    for (int i = awal; i <= akhir; i++) {
        int digit = 0;
        while (digit < 10 && ANGKA[digit] != teks[i]) {
            digit++;
        }
        if (digit == 10) {
            return -1;
        }
        nilai = nilai * 10 + digit;
        // Batas terbesar adalah MAKS_HARGA. Berhenti sebelum membaca digit berikutnya.
        if (nilai > atas) {
            return -1;
        }
    }
    if (nilai < bawah) {
        return -1;
    }
    return nilai;
}

// ---------- Fitur inti ----------

bool kodeSah(string kode) {
    if (kode.length() != 3 || kode[0] != 'B') {
        return false;
    }
    for (int i = 1; i < 3; i++) {
        if (kode[i] < 0 || !isdigit(kode[i])) {
            return false;
        }
    }
    return true;
}

string bacaKode() {
    string kode;
    cout << "Kode rute (contoh B01): ";
    while (getline(cin, kode)) {
        if (kodeSah(kode)) {
            return kode;
        }
        cout << "Gunakan huruf B dan dua angka. Kode rute: ";
    }
    return "";
}

// Pencarian berurutan seperti cariNpm pada larik dari struct.
int cariRute(const Rute daftar[], int jumlah, string dicari) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].kode == dicari) {
            return i;
        }
    }
    return -1;
}

void tampilkanRute(const Rute daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada rute. Tambahkan lewat menu 5.\n";
        return;
    }
    cout << "\n--- Keberangkatan dari Banjarmasin ---\n";
    cout << left << setw(7) << "Kode" << setw(26) << "Tujuan" << setw(7) << "Jam"
         << right << setw(11) << "Kapasitas" << setw(10) << "Tersedia" << setw(13) << "Harga (Rp)" << "\n";
    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(7) << daftar[i].kode << setw(26) << daftar[i].tujuan
             << setw(7) << daftar[i].jam << right << setw(11) << daftar[i].kapasitas
             << setw(10) << daftar[i].tersedia << setw(13) << daftar[i].harga << "\n";
    }
}

void pesanTiket(Rute daftar[], int jumlah) {
    tampilkanRute(daftar, jumlah);
    if (jumlah == 0) {
        return;
    }
    string kode = bacaKode();
    int i = cariRute(daftar, jumlah, kode);
    if (i == -1) {
        cout << "Rute tidak ditemukan.\n";
        return;
    }
    if (daftar[i].tersedia == 0) {
        cout << "Kursi sudah habis.\n";
        return;
    }

    int banyak = bacaBulat("Jumlah tiket", 1, daftar[i].tersedia);
    if (banyak == -1) {
        return;
    }
    daftar[i].tersedia -= banyak;
    cout << "\n--- Struk pemesanan " << kode << " ---\n";
    cout << "Banjarmasin - " << daftar[i].tujuan << ", pukul " << daftar[i].jam << "\n";
    cout << banyak << " tiket x Rp" << daftar[i].harga << " = Rp" << banyak * daftar[i].harga << "\n";
    cout << "Sisa kursi: " << daftar[i].tersedia << "\n";
}

void batalkanTiket(Rute daftar[], int jumlah) {
    tampilkanRute(daftar, jumlah);
    if (jumlah == 0) {
        return;
    }
    string kode = bacaKode();
    int i = cariRute(daftar, jumlah, kode);
    if (i == -1) {
        cout << "Rute tidak ditemukan.\n";
        return;
    }

    // Hanya tiket yang sudah terjual yang boleh dikembalikan.
    int terjual = daftar[i].kapasitas - daftar[i].tersedia;
    if (terjual == 0) {
        cout << "Belum ada tiket yang terjual pada rute ini.\n";
        return;
    }
    int banyak = bacaBulat("Jumlah tiket yang dibatalkan", 1, terjual);
    if (banyak == -1) {
        return;
    }
    daftar[i].tersedia += banyak;
    cout << banyak << " tiket " << kode << " dibatalkan.\n";
    cout << "Pengembalian: Rp" << banyak * daftar[i].harga << "\n";
    cout << "Sisa kursi: " << daftar[i].tersedia << "\n";
}

void cetakRekap(const Rute daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada rute.\n";
        return;
    }
    int total_tiket = 0;
    double total_pendapatan = 0;  // Total seluruh bus dapat melebihi batas int.
    cout << "\n--- Rekap penjualan setelah pembatalan ---\n";
    cout << left << setw(7) << "Kode" << setw(26) << "Tujuan" << right
         << setw(10) << "Terjual" << setw(19) << "Pendapatan (Rp)" << "\n";
    for (int i = 0; i < jumlah; i++) {
        int terjual = daftar[i].kapasitas - daftar[i].tersedia;
        int pendapatan = terjual * daftar[i].harga;
        cout << left << setw(7) << daftar[i].kode << setw(26) << daftar[i].tujuan
             << right << setw(10) << terjual << setw(19) << pendapatan << "\n";
        total_tiket += terjual;
        total_pendapatan += pendapatan;
    }
    cout << "Total tiket terjual: " << total_tiket << "\n";
    cout << "Total pendapatan   : Rp" << fixed << setprecision(0) << total_pendapatan << "\n";
}

// ---------- Penambahan rute dan berkas teks ----------

bool jamSah(string jam) {
    if (jam.length() != 5 || jam[2] != ':') {
        return false;
    }
    for (int i = 0; i < 5; i++) {
        if (i != 2 && (jam[i] < 0 || !isdigit(jam[i]))) {
            return false;
        }
    }
    // Jam paling besar 23. Angka puluhan menit paling besar 5.
    if (jam[0] > '2' || (jam[0] == '2' && jam[1] > '3')) {
        return false;
    }
    return jam[3] <= '5';
}

void tambahRute(Rute daftar[], int& jumlah) {
    if (jumlah == MAKS) {
        cout << "Daftar rute sudah penuh.\n";
        return;
    }

    Rute baru;
    baru.kode = bacaKode();
    if (baru.kode == "") {
        return;
    }
    if (cariRute(daftar, jumlah, baru.kode) != -1) {
        cout << "Kode rute sudah digunakan.\n";
        return;
    }

    do {
        cout << "Kota tujuan (1 sampai " << MAKS_TUJUAN << " karakter): ";
        if (!getline(cin, baru.tujuan)) {
            return;
        }
    } while (!adaIsi(baru.tujuan) || baru.tujuan.length() > MAKS_TUJUAN);

    do {
        cout << "Jam berangkat (HH:MM, 00:00 sampai 23:59): ";
        if (!getline(cin, baru.jam)) {
            return;
        }
    } while (!jamSah(baru.jam));

    baru.kapasitas = bacaBulat("Kapasitas kursi", 1, MAKS_KURSI);
    if (baru.kapasitas == -1) {
        return;
    }
    baru.harga = bacaBulat("Harga per tiket dalam rupiah", 1, MAKS_HARGA);
    if (baru.harga == -1) {
        return;
    }

    // Tambahkan ke larik hanya setelah semua data lengkap.
    baru.tersedia = baru.kapasitas;
    daftar[jumlah] = baru;
    jumlah++;
    cout << "Rute " << baru.kode << " ke " << baru.tujuan << " ditambahkan.\n";
}

// Urutan satu baris: kode jam kapasitas tersedia harga tujuan.
// Pisahkan lima kolom pertama. Sisa baris adalah tujuan yang boleh berspasi.
bool bacaRute(string baris, Rute& r) {
    string bagian[6];
    int kolom = 0;
    int panjang = baris.length();
    for (int i = 0; i < panjang; i++) {
        if (kolom < 5 && baris[i] == ' ') {
            if (bagian[kolom] != "") {
                kolom++;
            }
        } else {
            // Batas panjang kota hanya berlaku untuk kolom tujuan.
            if (kolom == 5 && bagian[kolom].length() >= MAKS_TUJUAN) {
                return false;
            }
            bagian[kolom] = bagian[kolom] + baris[i];
        }
    }
    if (kolom != 5 || !adaIsi(bagian[5])) {
        return false;
    }
    r.kode = bagian[0];
    r.jam = bagian[1];
    r.kapasitas = nilaiBulat(bagian[2], 1, MAKS_KURSI);
    r.tersedia = nilaiBulat(bagian[3], 0, r.kapasitas);
    r.harga = nilaiBulat(bagian[4], 1, MAKS_HARGA);
    r.tujuan = bagian[5];
    return kodeSah(r.kode) && jamSah(r.jam)
        && r.kapasitas != -1 && r.tersedia != -1 && r.harga != -1;
}

int muatDaftar(Rute daftar[], string nama_berkas) {
    ifstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return 0;
    }

    int jumlah = 0;
    string baris;
    while (getline(berkas, baris)) {
        if (!adaIsi(baris)) {
            continue;
        }
        if (jumlah == MAKS) {
            cout << "Isi berkas melebihi " << MAKS << " rute.\n";
            return -1;
        }
        Rute r;
        if (!bacaRute(baris, r) || cariRute(daftar, jumlah, r.kode) != -1) {
            cout << "Data rute ke-" << jumlah + 1 << " tidak sah atau kode ganda.\n";
            return -1;
        }
        daftar[jumlah] = r;
        jumlah++;
    }
    if (berkas.fail() && !berkas.eof()) {
        cout << "Pembacaan berkas terhenti sebelum akhir berkas.\n";
        return -1;
    }
    berkas.close();
    return jumlah;
}

bool simpanDaftar(const Rute daftar[], int jumlah, string nama_berkas) {
    ofstream berkas(nama_berkas);
    if (!berkas.is_open()) {
        return false;
    }
    for (int i = 0; i < jumlah; i++) {
        berkas << daftar[i].kode << " " << daftar[i].jam << " "
               << daftar[i].kapasitas << " " << daftar[i].tersedia << " "
               << daftar[i].harga << " " << daftar[i].tujuan << "\n";
    }
    berkas.close();
    return !berkas.fail();
}
