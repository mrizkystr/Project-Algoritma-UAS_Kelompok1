#ifndef TOKO_H
#define TOKO_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cmath>
#include <cctype>
#include <ctime>
#include <cstdlib>
using namespace std;

const double PPN = 0.11;
const int BATAS_STOK_MIN = 10;

struct Barang    { int id; string nama; string kategori; double hargaBeli; double hargaJual; int stok; int idSupplier; };
struct Pelanggan { int id; string nama; string hp; int poin; };
struct Supplier  { int id; string nama; string kota; string kontak; };
struct Karyawan  { int id; string nama; string username; string password; string role; int hariHadir; int totalHariKerja; };
struct Voucher   { string kode; double persen; double minBelanja; double maxDiskon; bool aktif; };
struct ItemTrx   { int idBarang; string nama; int qty; double harga; double modal; double subtotal; };
struct Transaksi {
    int id; string tanggal; int idPelanggan; int idKaryawan;
    vector<ItemTrx> items;
    double subtotal; double diskonMember; double diskonVoucher;
    double ppn; double total; double bayar; double kembali;
    string kodeVoucher; int poinDapat;
    int rating; string review;
};
struct Pembelian { int id; int idSupplier; int idBarang; int qty; double hargaSatuan; double total; string tanggal; };
struct RekapItem { string nama; string kategori; int qty; double omzet; };
struct RekapKaryawan {
    int id; string nama; string role;
    int hariHadir; int totalHariKerja; double persenPresensi;
    int jumlahTrx; int totalUnit; double totalOmzet;
    int jumlahReview; double rataRating; string reviewTerbaru;
    double skorAkhir;
};

extern vector<Barang>    gBarang;
extern vector<Pelanggan> gPelanggan;
extern vector<Supplier>  gSupplier;
extern vector<Karyawan>  gKaryawan;
extern vector<Voucher>   gVoucher;
extern vector<Transaksi> gTransaksi;
extern vector<Pembelian> gPembelian;
extern int gUser;

// barang.cpp
void menuBarang();
void tampilDaftarBarang();
// stok.cpp
void menuStok();
void tambahStok(int idx, int qty);
bool kurangiStok(int idx, int qty);
// pelanggan.cpp
void menuPelanggan();
string hitungTier(int poin);
double persenDiskonTier(const string& tier);
void tambahPoin(int idx, int poin);
// supplier.cpp
void menuSupplier();
// karyawan.cpp
bool login();
void menuKaryawan();
// promo.cpp
void menuPromo();
double hitungVoucher(const string& kode, double subtotal, string& pesan);
// transaksi.cpp
void menuKasir();
void cetakStruk(const Transaksi& t, ostream& os);
// pembelian.cpp
void menuPembelian();
// laporan.cpp
void menuLaporan();
vector<RekapItem> kumpulkanRekapBarang(int rentangBulan, int& jumlahTrx, int& totalUnit, double& totalOmzet);
vector<RekapKaryawan> kumpulkanRekapKaryawan(int rentangBulan);
// laporansatutahunterlaris.cpp
void laporanBarangTerlaris1Tahun();
// laporanpenjualanterbanyak3bulan.cpp
void laporanPenjualanTerbanyak3Bulan();
// laporanprestasimarketing1tahun.cpp
void laporanPrestasiMarketing1Tahun();
// laporanrewardmarketing.cpp
void laporanRewardMarketing();

inline bool isAdmin() { return gUser >= 0 && gKaryawan[gUser].role == "admin"; }

template <typename T>
int cariId(const vector<T>& v, int id) {
    for (size_t i = 0; i < v.size(); ++i) if (v[i].id == id) return (int)i;
    return -1;
}
template <typename T>
int idBaru(const vector<T>& v) {
    int m = 0;
    for (size_t i = 0; i < v.size(); ++i) if (v[i].id > m) m = v[i].id;
    return m + 1;
}

inline string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
inline string toUpper(string s) { for (size_t i = 0; i < s.size(); ++i) s[i] = toupper((unsigned char)s[i]); return s; }
inline string toLower(string s) { for (size_t i = 0; i < s.size(); ++i) s[i] = tolower((unsigned char)s[i]); return s; }
inline bool mengandung(const string& teks, const string& kata) { return toLower(teks).find(toLower(kata)) != string::npos; }

inline string rupiah(double v) {
    long long n = (long long)llround(v);
    bool neg = n < 0; if (neg) n = -n;
    string s = to_string(n), out;
    int c = 0;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        out.insert(out.begin(), s[i]);
        if (++c % 3 == 0 && i != 0) out.insert(out.begin(), '.');
    }
    return string("Rp ") + (neg ? "-" : "") + out;
}
inline int jumlahHariBulan(int tahun, int bulan1sd12) {
    static const int hari[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan1sd12 == 2) {
        bool kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
        return kabisat ? 29 : 28;
    }
    return hari[bulan1sd12 - 1];
}
inline string formatTanggal(const tm& t) {
    char buf[16];
    strftime(buf, sizeof buf, "%Y-%m-%d", &t);
    return string(buf);
}
inline string tanggalSekarang() {
    time_t t = time(NULL);
    return formatTanggal(*localtime(&t));
}
inline string tanggalMundurHari(int hari) {
    time_t now = time(NULL);
    tm t = *localtime(&now);
    t.tm_mday -= hari;
    mktime(&t);
    return formatTanggal(t);
}
inline string tanggalMundurBulan(int bulan) {
    time_t now = time(NULL);
    tm t = *localtime(&now);
    t.tm_mon -= bulan;
    while (t.tm_mon < 0) { t.tm_mon += 12; t.tm_year -= 1; }
    int maxHari = jumlahHariBulan(t.tm_year + 1900, t.tm_mon + 1);
    if (t.tm_mday > maxHari) t.tm_mday = maxHari;
    mktime(&t);
    return formatTanggal(t);
}
inline bool dalamRentangBulan(const string& tgl, int bulan) {
    if (tgl.size() != 10) return false;
    return tgl >= tanggalMundurBulan(bulan) && tgl <= tanggalSekarang();
}
inline void garis(char c = '=', int n = 60) { cout << string(n, c) << "\n"; }
inline void tekanEnter() { cout << "\nTekan ENTER untuk lanjut..."; string s; getline(cin, s); }

inline string bacaString(const string& prompt) {
    cout << prompt; string s;
    if (!getline(cin, s)) { cout << "\n"; exit(0); }
    return trim(s);
}
inline int bacaInt(const string& prompt) {
    while (true) {
        string s = bacaString(prompt);
        try { size_t p = 0; int v = stoi(s, &p); if (p == s.size()) return v; } catch (...) {}
        cout << "  Input harus berupa angka bulat!\n";
    }
}
inline double bacaDouble(const string& prompt) {
    while (true) {
        string s = bacaString(prompt);
        try { size_t p = 0; double v = stod(s, &p); if (p == s.size()) return v; } catch (...) {}
        cout << "  Input harus berupa angka!\n";
    }
}
#endif