#include "toko.h"

static string predikatReward(size_t rankIndex, double skor) {
    if (skor <= 0) return "Belum Ada Nilai";
    if (rankIndex == 0) return "BEST MARKETING AWARD";
    if (skor >= 80.0) return "Reward Gold (Bonus 10%)";
    if (skor >= 65.0) return "Reward Silver (Bonus 5%)";
    return "Standar / Pembinaan";
}

void laporanRewardMarketing() {
    garis('=', 92);
    cout << "LAPORAN REWARD MARKETING TERBAIK (1 TAHUN TERAKHIR)\n";
    cout << "Periode : " << tanggalMundurBulan(12) << " s.d. " << tanggalSekarang() << "\n";
    cout << "Bobot   : Presensi (30%) + Penjualan (45%) + Review Customer (25%)\n";
    garis('=', 92);

    vector<RekapKaryawan> daftar = kumpulkanRekapKaryawan(12);
    for (size_t i = 0; i < daftar.size(); ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < daftar.size(); ++j) {
            if (daftar[j].skorAkhir > daftar[best].skorAkhir) best = j;
        }
        if (best != i) swap(daftar[i], daftar[best]);
    }

    garis('-', 92);
    cout << left << setw(5) << "Rank" << setw(18) << "Nama"
         << setw(13) << "Presensi" << setw(16) << "Penjualan"
         << setw(11) << "Review" << setw(8) << "Skor" << "Reward\n";
    garis('-', 92);

    for (size_t i = 0; i < daftar.size(); ++i) {
        const RekapKaryawan& rk = daftar[i];
        ostringstream pres, rev, skor;
        pres << rk.hariHadir << "/" << rk.totalHariKerja
             << "(" << fixed << setprecision(0) << rk.persenPresensi << "%)";
        if (rk.jumlahReview > 0)
            rev << fixed << setprecision(1) << rk.rataRating << " (" << rk.jumlahReview << ")";
        else
            rev << "-";
        skor << fixed << setprecision(1) << rk.skorAkhir;

        cout << left << setw(5) << (i + 1)
             << setw(18) << rk.nama.substr(0, 16)
             << setw(13) << pres.str()
             << setw(16) << rupiah(rk.totalOmzet)
             << setw(11) << rev.str()
             << setw(8) << skor.str()
             << predikatReward(i, rk.skorAkhir) << "\n";
    }
    garis('-', 92);

    if (!daftar.empty() && daftar[0].skorAkhir > 0) {
        const RekapKaryawan& top = daftar[0];
        cout << "\nPENERIMA REWARD MARKETING TERBAIK:\n";
        cout << "  Nama            : " << top.nama << " (" << top.role << ")\n";
        cout << "  Presensi        : " << top.hariHadir << "/" << top.totalHariKerja
             << " hari (" << fixed << setprecision(1) << top.persenPresensi << "%)\n";
        cout << "  Penjualan 1 Thn : " << rupiah(top.totalOmzet)
             << " (" << top.jumlahTrx << " transaksi)\n";
        cout << "  Review Customer : " << fixed << setprecision(1) << top.rataRating
             << "/5.0 dari " << top.jumlahReview << " ulasan\n";
        if (!top.reviewTerbaru.empty())
            cout << "  Ulasan Terbaru  : \"" << top.reviewTerbaru << "\"\n";
        cout << "  Skor Akhir      : " << fixed << setprecision(1) << top.skorAkhir << " / 100.0\n";
        cout << "  Status Reward   : " << predikatReward(0, top.skorAkhir) << "\n";
    }
}
