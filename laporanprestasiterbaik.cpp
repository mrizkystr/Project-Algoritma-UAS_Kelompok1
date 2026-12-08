#include "toko.h"

// ---------------- FITUR 3 ----------------
static const double BOBOT_PENJUALAN = 0.50;
static const double BOBOT_PRESENSI  = 0.25;
static const double BOBOT_REVIEW    = 0.25;

struct Prestasi {
    string nama;
    int    unit;
    double omzet;
    int    hariHadir, hariKerja;
    double persenHadir;
    double rataRating;
    int    jumlahReview;
    double skor;
};

static vector<Prestasi> hitungPrestasi() {
    vector<RekapKaryawan> rekap = kumpulkanRekapKaryawan(12);
    vector<Prestasi> hasil;

    for (size_t i = 0; i < rekap.size(); i++) {
        const RekapKaryawan& rk = rekap[i];
        Prestasi p = {};
        p.nama         = rk.nama;
        p.unit         = rk.totalUnit;
        p.omzet        = rk.totalOmzet;
        p.hariHadir    = rk.hariHadir;
        p.hariKerja    = rk.totalHariKerja;
        p.persenHadir  = rk.persenPresensi;
        p.rataRating   = rk.rataRating;
        p.jumlahReview = rk.jumlahReview;
        hasil.push_back(p);
    }

    int unitMax = 0;
    for (size_t i = 0; i < hasil.size(); i++) unitMax = max(unitMax, hasil[i].unit);

    for (size_t i = 0; i < hasil.size(); i++) {
        Prestasi& p = hasil[i];
        double sPenjualan = unitMax ? 100.0 * p.unit / unitMax : 0;
        double sPresensi  = p.persenHadir;
        double sReview    = p.rataRating / 5.0 * 100.0;
        p.skor = BOBOT_PENJUALAN * sPenjualan
               + BOBOT_PRESENSI  * sPresensi
               + BOBOT_REVIEW    * sReview;
    }

    sort(hasil.begin(), hasil.end(), [](const Prestasi& a, const Prestasi& b) {
        if (a.skor != b.skor) return a.skor > b.skor;
        if (a.unit != b.unit) return a.unit > b.unit;
        return a.omzet > b.omzet;
    });
    return hasil;
}

static void tampilkanMarketingTerbaik() {
    vector<Prestasi> r = hitungPrestasi();

    cout << "\n";
    garis('=', 74);
    cout << "   MARKETING PRESTASI TERBAIK - 1 TAHUN TERAKHIR\n";
    cout << "   Periode: " << tanggalMundurBulan(12)
         << " s.d. " << tanggalSekarang() << "\n";
    garis('=', 74);

    if (r.empty()) { cout << "Belum ada data marketing.\n"; return; }

    cout << "Bobot: Penjualan " << (int)(BOBOT_PENJUALAN * 100)
         << "% | Presensi " << (int)(BOBOT_PRESENSI * 100)
         << "% | Review " << (int)(BOBOT_REVIEW * 100) << "%\n\n";

    cout << left << setw(5) << "Rank" << setw(16) << "Nama"
         << right << setw(7) << "Unit" << setw(18) << "Omzet"
         << setw(10) << "Hadir%" << setw(9) << "Rating" << setw(9) << "Skor" << "\n";
    garis('-', 74);

    ios::fmtflags oldFlags = cout.flags();
    streamsize oldPrec = cout.precision();

    for (size_t i = 0; i < r.size(); i++) {
        cout << left << setw(5) << (i + 1) << setw(16) << r[i].nama.substr(0, 15)
             << right << setw(7) << r[i].unit << setw(18) << rupiah(r[i].omzet)
             << setw(9) << fixed << setprecision(1) << r[i].persenHadir << "%"
             << setw(9) << setprecision(2) << r[i].rataRating
             << setw(9) << setprecision(1) << r[i].skor << "\n";
    }
    garis('-', 74);

    const Prestasi& t = r[0];
    cout << "\n*** MARKETING TERBAIK: " << t.nama << " ***\n";
    cout << fixed;
    cout << "  Unit terjual   : " << t.unit << " unit (" << rupiah(t.omzet) << ")\n";
    cout << "  Kehadiran      : " << t.hariHadir << " dari " << t.hariKerja
         << " hari (" << setprecision(1) << t.persenHadir << "%)\n";
    cout << "  Rating customer: " << setprecision(2) << t.rataRating
         << " / 5 (" << t.jumlahReview << " review)\n";
    cout << "  Skor akhir     : " << setprecision(1) << t.skor << " / 100\n";

    cout.flags(oldFlags);
    cout.precision(oldPrec);
}

void laporanPrestasiTerbaik() {
    tampilkanMarketingTerbaik();
}
