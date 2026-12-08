#include "toko.h"

static bool cocokTanggal(const string& tgl, const string& filter) { return filter.empty() || tgl == filter; }

struct RekapItem {
    string nama;
    string kategori;
    int qty;
    double omzet;
};

struct RekapKaryawan {
    int id;
    string nama;
    string role;
    int hariHadir;
    int totalHariKerja;
    double persenPresensi;
    int jumlahTrx;
    int totalUnit;
    double totalOmzet;
    int jumlahReview;
    double rataRating;
    string reviewTerbaru;
    double skorAkhir;
};

static string kategoriDariIdBarang(int idBarang) {
    int ib = cariId(gBarang, idBarang);
    return (ib >= 0) ? gBarang[ib].kategori : string("Lainnya");
}

static vector<RekapItem> kumpulkanRekapBarang(int rentangBulan, int& jumlahTrx, int& totalUnit, double& totalOmzet) {
    map<string, RekapItem> peta;
    jumlahTrx = 0; totalUnit = 0; totalOmzet = 0.0;

    for (size_t i = 0; i < gTransaksi.size(); ++i) {
        const Transaksi& t = gTransaksi[i];
        if (!dalamRentangBulan(t.tanggal, rentangBulan)) continue;
        ++jumlahTrx;
        totalOmzet += t.total;
        for (size_t j = 0; j < t.items.size(); ++j) {
            const ItemTrx& it = t.items[j];
            RekapItem& r = peta[it.nama];
            if (r.nama.empty()) {
                r.nama = it.nama;
                r.kategori = kategoriDariIdBarang(it.idBarang);
            }
            r.qty += it.qty;
            r.omzet += it.subtotal;
            totalUnit += it.qty;
        }
    }

    vector<RekapItem> hasil;
    for (map<string, RekapItem>::iterator it = peta.begin(); it != peta.end(); ++it) hasil.push_back(it->second);

    // Selection sort descending berdasarkan qty terjual, lalu omzet
    for (size_t i = 0; i < hasil.size(); ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < hasil.size(); ++j) {
            if (hasil[j].qty > hasil[best].qty ||
                (hasil[j].qty == hasil[best].qty && hasil[j].omzet > hasil[best].omzet)) {
                best = j;
            }
        }
        if (best != i) swap(hasil[i], hasil[best]);
    }
    return hasil;
}

static vector<RekapKaryawan> kumpulkanRekapKaryawan(int rentangBulan) {
    vector<RekapKaryawan> daftar;
    for (size_t i = 0; i < gKaryawan.size(); ++i) {
        const Karyawan& k = gKaryawan[i];
        RekapKaryawan rk = {};
        rk.id = k.id;
        rk.nama = k.nama;
        rk.role = k.role;
        rk.hariHadir = k.hariHadir;
        rk.totalHariKerja = k.totalHariKerja;
        rk.persenPresensi = (k.totalHariKerja > 0) ? (double)k.hariHadir / k.totalHariKerja * 100.0 : 0.0;
        daftar.push_back(rk);
    }

    vector<long long> sumRating(daftar.size(), 0);
    for (size_t i = 0; i < gTransaksi.size(); ++i) {
        const Transaksi& t = gTransaksi[i];
        if (!dalamRentangBulan(t.tanggal, rentangBulan)) continue;
        int idx = cariId(daftar, t.idKaryawan);
        if (idx < 0) continue;

        daftar[idx].jumlahTrx += 1;
        daftar[idx].totalOmzet += t.total;
        for (size_t j = 0; j < t.items.size(); ++j) daftar[idx].totalUnit += t.items[j].qty;
        if (t.rating > 0) {
            sumRating[idx] += t.rating;
            daftar[idx].jumlahReview += 1;
            if (!t.review.empty()) daftar[idx].reviewTerbaru = t.review;
        }
    }

    double maxOmzet = 0.0;
    for (size_t i = 0; i < daftar.size(); ++i) {
        if (daftar[i].jumlahReview > 0)
            daftar[i].rataRating = (double)sumRating[i] / daftar[i].jumlahReview;
        if (daftar[i].totalOmzet > maxOmzet) maxOmzet = daftar[i].totalOmzet;
    }

    for (size_t i = 0; i < daftar.size(); ++i) {
        double skorPresensi = daftar[i].persenPresensi;
        double skorPenjualan = (maxOmzet > 0) ? (daftar[i].totalOmzet / maxOmzet * 100.0) : 0.0;
        double skorReview = (daftar[i].rataRating / 5.0) * 100.0;
        daftar[i].skorAkhir = 0.30 * skorPresensi + 0.45 * skorPenjualan + 0.25 * skorReview;
    }
    return daftar;
}

static void laporanPenjualanTerbanyak3Bulan() {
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

static void laporanBarangDanKategoriTerlaris1Tahun() {
    garis('=', 74);
    cout << "LAPORAN BARANG & KATEGORI TERLARIS (1 TAHUN TERAKHIR)\n";
    cout << "Periode: " << tanggalMundurBulan(12) << " s.d. " << tanggalSekarang() << "\n";
    garis('=', 74);

    int jumlahTrx = 0, totalUnit = 0;
    double totalOmzet = 0.0;
    vector<RekapItem> barang = kumpulkanRekapBarang(12, jumlahTrx, totalUnit, totalOmzet);

    if (barang.empty()) {
        cout << "Belum ada penjualan barang dalam 1 tahun terakhir.\n";
        return;
    }

    cout << "--- PERINGKAT BARANG TERLARIS (1 TAHUN TERAKHIR) ---\n";
    garis('-', 74);
    cout << left << setw(5) << "Rank" << setw(24) << "Nama Barang"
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
    cout << "Barang Terlaris #1 : " << barang[0].nama
         << " (" << barang[0].qty << " unit terjual)\n\n";

    map<string, RekapItem> petaKat;
    for (size_t i = 0; i < barang.size(); ++i) {
        RekapItem& k = petaKat[barang[i].kategori];
        k.kategori = barang[i].kategori;
        k.qty += barang[i].qty;
        k.omzet += barang[i].omzet;
    }
    vector<RekapItem> kategori;
    for (map<string, RekapItem>::iterator it = petaKat.begin(); it != petaKat.end(); ++it)
        kategori.push_back(it->second);
    for (size_t i = 0; i < kategori.size(); ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < kategori.size(); ++j) {
            if (kategori[j].qty > kategori[best].qty ||
                (kategori[j].qty == kategori[best].qty && kategori[j].omzet > kategori[best].omzet)) {
                best = j;
            }
        }
        if (best != i) swap(kategori[i], kategori[best]);
    }

    cout << "--- PERINGKAT KATEGORI BARANG TERLARIS (1 TAHUN TERAKHIR) ---\n";
    garis('-', 62);
    cout << left << setw(6) << "Rank" << setw(20) << "Kategori"
         << setw(14) << "Total Unit" << "Total Omzet\n";
    garis('-', 62);
    for (size_t i = 0; i < kategori.size(); ++i) {
        cout << left << setw(6) << (i + 1)
             << setw(20) << kategori[i].kategori
             << setw(14) << kategori[i].qty
             << rupiah(kategori[i].omzet) << "\n";
    }
    garis('-', 62);
    cout << "Kategori Terlaris #1 : " << kategori[0].kategori
         << " (" << kategori[0].qty << " unit terjual)\n";
}

static void laporanPrestasiMarketing1Tahun() {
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

static string predikatReward(size_t rankIndex, double skor) {
    if (skor <= 0) return "Belum Ada Nilai";
    if (rankIndex == 0) return "BEST MARKETING AWARD";
    if (skor >= 80.0) return "Reward Gold (Bonus 10%)";
    if (skor >= 65.0) return "Reward Silver (Bonus 5%)";
    return "Standar / Pembinaan";
}

static void laporanRewardMarketing() {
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

void menuLaporan() {
    while (true) {
        garis(); cout << "  LAPORAN\n"; garis();
        cout << "1. Rekap penjualan\n2. Laba kotor\n3. Barang terlaris (Top 5)\n"
             << "4. Rekap pembelian\n5. Ringkasan toko\n"
             << "6. Penjualan terbanyak (3 bulan terakhir)\n"
             << "7. Barang & kategori terlaris (1 tahun terakhir)\n"
             << "8. Prestasi marketing terbaik (1 tahun terakhir)\n"
             << "9. Reward marketing terbaik (presensi, penjualan, review)\n"
             << "0. Kembali\n";
        int p = bacaInt("Pilih: ");
        if (p == 0) return;

        if (p == 1 || p == 2) {
            string filter = bacaString("Tanggal (YYYY-MM-DD, ENTER = semua): ");
            int n = 0; double omzet = 0, sub = 0, dm = 0, dv = 0, ppn = 0, modal = 0;
            for (size_t i = 0; i < gTransaksi.size(); ++i) {
                const Transaksi& t = gTransaksi[i];
                if (!cocokTanggal(t.tanggal, filter)) continue;
                ++n; omzet += t.total; sub += t.subtotal; dm += t.diskonMember; dv += t.diskonVoucher; ppn += t.ppn;
                for (size_t j = 0; j < t.items.size(); ++j) modal += t.items[j].modal * t.items[j].qty;
            }
            if (n == 0) { cout << "Tidak ada transaksi.\n"; }
            else if (p == 1) {
                cout << "Jumlah transaksi : " << n << "\n";
                cout << "Penjualan kotor  : " << rupiah(sub) << "\n";
                cout << "Total diskon     : " << rupiah(dm + dv) << "\n";
                cout << "Total PPN        : " << rupiah(ppn) << "\n";
                cout << "Omzet (total)    : " << rupiah(omzet) << "\n";
                cout << "Rata-rata/trx    : " << rupiah(omzet / n) << "\n";
            } else {
                double laba = (sub - dm - dv) - modal;
                double pct = (sub - dm - dv) > 0 ? laba / (sub - dm - dv) * 100 : 0;
                cout << "Pendapatan bersih: " << rupiah(sub - dm - dv) << "\n";
                cout << "Harga pokok      : " << rupiah(modal) << "\n";
                cout << "Laba kotor       : " << rupiah(laba) << " (" << fixed << setprecision(1) << pct << "%)\n";
            }
        } else if (p == 3) {
            map<string, int> jumlah;
            for (size_t i = 0; i < gTransaksi.size(); ++i)
                for (size_t j = 0; j < gTransaksi[i].items.size(); ++j)
                    jumlah[gTransaksi[i].items[j].nama] += gTransaksi[i].items[j].qty;
            vector<pair<int, string> > urut;
            for (map<string, int>::iterator it = jumlah.begin(); it != jumlah.end(); ++it) urut.push_back(make_pair(it->second, it->first));
            sort(urut.rbegin(), urut.rend());
            if (urut.empty()) cout << "Belum ada penjualan.\n";
            for (size_t i = 0; i < urut.size() && i < 5; ++i) cout << (i + 1) << ". " << urut[i].second << " - " << urut[i].first << " terjual\n";
        } else if (p == 4) {
            double total = 0; int qty = 0;
            for (size_t i = 0; i < gPembelian.size(); ++i) { total += gPembelian[i].total; qty += gPembelian[i].qty; }
            cout << "Jumlah pembelian: " << gPembelian.size() << "\nTotal unit      : " << qty << "\nTotal biaya     : " << rupiah(total) << "\n";
        } else if (p == 5) {
            double aset = 0; int menipis = 0;
            for (size_t i = 0; i < gBarang.size(); ++i) { aset += gBarang[i].stok * gBarang[i].hargaBeli; if (gBarang[i].stok <= BATAS_STOK_MIN) ++menipis; }
            cout << "Jenis barang     : " << gBarang.size() << " (" << menipis << " stok menipis/habis)\n";
            cout << "Nilai persediaan : " << rupiah(aset) << "\n";
            cout << "Pelanggan        : " << gPelanggan.size() << "\n";
            cout << "Supplier         : " << gSupplier.size() << "\n";
            cout << "Transaksi        : " << gTransaksi.size() << "\n";
        } else if (p == 6) {
            laporanPenjualanTerbanyak3Bulan();
        } else if (p == 7) {
            laporanBarangDanKategoriTerlaris1Tahun();
        } else if (p == 8) {
            laporanPrestasiMarketing1Tahun();
        } else if (p == 9) {
            laporanRewardMarketing();
        } else cout << "Pilihan tidak valid!\n";
        tekanEnter();
    }
}