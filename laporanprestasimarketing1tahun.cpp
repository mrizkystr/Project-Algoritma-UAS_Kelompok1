#include "toko.h"

void laporanPrestasiMarketing1Tahun() {
    garis('=', 80);
    cout << "LAPORAN PRESTASI MARKETING / KARYAWAN TERBAIK (1 TAHUN TERAKHIR)\n";
    cout << "Periode: " << tanggalMundurBulan(12) << " s.d. " << tanggalSekarang() << "\n";
    garis('=', 80);

    vector<RekapKaryawan> daftar = kumpulkanRekapKaryawan(12);
    for (size_t i = 0; i < daftar.size(); ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < daftar.size(); ++j) {
            if (daftar[j].totalOmzet > daftar[best].totalOmzet ||
                (daftar[j].totalOmzet == daftar[best].totalOmzet && daftar[j].jumlahTrx > daftar[best].jumlahTrx)) {
                best = j;
            }
        }
        if (best != i) swap(daftar[i], daftar[best]);
    }

    garis('-', 80);
    cout << left << setw(5) << "Rank" << setw(20) << "Nama Karyawan"
         << setw(9) << "Role" << setw(8) << "Trx"
         << setw(10) << "Unit" << setw(16) << "Total Omzet" << "Avg Rating\n";
    garis('-', 80);

    for (size_t i = 0; i < daftar.size(); ++i) {
        const RekapKaryawan& rk = daftar[i];
        ostringstream rat;
        if (rk.jumlahReview > 0) rat << fixed << setprecision(1) << rk.rataRating << "/5";
        else rat << "-";

        cout << left << setw(5) << (i + 1)
             << setw(20) << rk.nama.substr(0, 18)
             << setw(9) << rk.role
             << setw(8) << rk.jumlahTrx
             << setw(10) << rk.totalUnit
             << setw(16) << rupiah(rk.totalOmzet)
             << rat.str() << "\n";
    }
    garis('-', 80);

    if (!daftar.empty() && daftar[0].totalOmzet > 0) {
        cout << "Marketing Prestasi Terbaik : " << daftar[0].nama
             << " | Omzet: " << rupiah(daftar[0].totalOmzet)
             << " (" << daftar[0].jumlahTrx << " transaksi, "
             << daftar[0].totalUnit << " unit)\n";
    } else {
        cout << "Belum ada transaksi penjualan dalam 1 tahun terakhir.\n";
    }
}
