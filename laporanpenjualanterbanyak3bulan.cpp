#include "toko.h"

void laporanPenjualanTerbanyak3Bulan() {
    garis('=', 74);
    cout << "LAPORAN PENJUALAN TERBANYAK (3 BULAN TERAKHIR)\n";
    cout << "Periode: " << tanggalMundurBulan(3) << " s.d. " << tanggalSekarang() << "\n";
    garis('=', 74);

    int jumlahTrx = 0, totalUnit = 0;
    double totalOmzet = 0.0;
    vector<RekapItem> barang = kumpulkanRekapBarang(3, jumlahTrx, totalUnit, totalOmzet);

    if (jumlahTrx == 0) {
        cout << "Belum ada transaksi penjualan dalam 3 bulan terakhir.\n";
        return;
    }

    cout << "Total Transaksi : " << jumlahTrx << " transaksi\n";
    cout << "Total Unit      : " << totalUnit << " unit terjual\n";
    cout << "Total Omzet     : " << rupiah(totalOmzet) << "\n\n";

    cout << "--- BARANG DENGAN PENJUALAN TERBANYAK (3 BULAN TERAKHIR) ---\n";
    garis('-', 74);
    cout << left << setw(5) << "No" << setw(24) << "Nama Barang"
         << setw(14) << "Kategori" << setw(12) << "Terjual" << "Omzet\n";
    garis('-', 74);
    for (size_t i = 0; i < barang.size(); ++i) {
        cout << left << setw(5) << (i + 1)
             << setw(24) << barang[i].nama.substr(0, 22)
             << setw(14) << barang[i].kategori.substr(0, 12)
             << setw(12) << barang[i].qty
             << rupiah(barang[i].omzet) << "\n";
    }
    garis('-', 74);

    vector<Transaksi> trx3Bulan;
    for (size_t i = 0; i < gTransaksi.size(); ++i) {
        if (dalamRentangBulan(gTransaksi[i].tanggal, 3)) trx3Bulan.push_back(gTransaksi[i]);
    }
    for (size_t i = 0; i < trx3Bulan.size(); ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < trx3Bulan.size(); ++j) {
            if (trx3Bulan[j].total > trx3Bulan[best].total) best = j;
        }
        if (best != i) swap(trx3Bulan[i], trx3Bulan[best]);
    }

    cout << "\n--- TRANSAKSI PENJUALAN TERBESAR (3 BULAN TERAKHIR) ---\n";
    garis('-', 74);
    cout << left << setw(10) << "No Trx" << setw(13) << "Tanggal"
         << setw(20) << "Karyawan" << setw(10) << "Unit" << "Total\n";
    garis('-', 74);
    for (size_t i = 0; i < trx3Bulan.size() && i < 5; ++i) {
        const Transaksi& t = trx3Bulan[i];
        int ik = cariId(gKaryawan, t.idKaryawan);
        int unit = 0;
        for (size_t j = 0; j < t.items.size(); ++j) unit += t.items[j].qty;
        cout << left << setw(10) << ("TRX-" + to_string(t.id))
             << setw(13) << t.tanggal
             << setw(20) << (ik >= 0 ? gKaryawan[ik].nama.substr(0, 18) : string("-"))
             << setw(10) << unit
             << rupiah(t.total) << "\n";
    }
    garis('-', 74);
}
