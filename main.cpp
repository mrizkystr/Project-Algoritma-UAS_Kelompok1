#include "toko.h"

vector<Barang>    gBarang;
vector<Pelanggan> gPelanggan;
vector<Supplier>  gSupplier;
vector<Karyawan>  gKaryawan;
vector<Voucher>   gVoucher;
vector<Transaksi> gTransaksi;
vector<Pembelian> gPembelian;
int gUser = -1;

static void seedData() {
    Supplier s1 = {1, "PT Sembako Jaya", "Bogor", "0251-111222"};
    Supplier s2 = {2, "CV Segar Makmur", "Jakarta", "021-333444"};
    Supplier s3 = {3, "UD Minuman Sejuk", "Depok", "0812-9990001"};
    gSupplier.push_back(s1); gSupplier.push_back(s2); gSupplier.push_back(s3);

    Barang b[] = {
        {1, "Beras 5kg",        "Sembako", 60000, 65000, 40, 1},
        {2, "Minyak Goreng 1L", "Sembako", 15000, 17500, 60, 1},
        {3, "Gula Pasir 1kg",   "Sembako", 14000, 16000, 8,  1},
        {4, "Telur 1kg",        "Segar",   26000, 29000, 25, 2},
        {5, "Susu UHT 1L",      "Minuman", 16000, 18500, 30, 3},
        {6, "Air Mineral 600ml","Minuman", 2500,  3500,  100, 3},
        {7, "Mie Instan",       "Makanan", 2800,  3500,  5,  1},
        {8, "Sabun Mandi",      "Rumah",   3500,  4500,  45, 2}
    };
    for (int i = 0; i < 8; ++i) gBarang.push_back(b[i]);

    Pelanggan c1 = {1, "Budi Santoso", "081234567890", 250};
    Pelanggan c2 = {2, "Siti Aminah",  "082198765432", 520};
    gPelanggan.push_back(c1); gPelanggan.push_back(c2);

    Karyawan k1 = {1, "Administrator",  "admin", "admin123", "admin", 22, 24};
    Karyawan k2 = {2, "Kasir Satu",     "kasir", "kasir123", "kasir", 23, 24};
    Karyawan k3 = {3, "Rina Marketing", "rina",  "rina123",  "kasir", 24, 24};
    Karyawan k4 = {4, "Doni Marketing", "doni",  "doni123",  "kasir", 18, 24};
    gKaryawan.push_back(k1); gKaryawan.push_back(k2);
    gKaryawan.push_back(k3); gKaryawan.push_back(k4);

    Voucher v1 = {"HEMAT10", 10, 50000, 20000, true};
    Voucher v2 = {"BARU5",   5,  0,     10000, true};
    Voucher v3 = {"PROMO50", 50, 100000, 50000, false};
    gVoucher.push_back(v1); gVoucher.push_back(v2); gVoucher.push_back(v3);

    auto tambahTrxSeed = [&](const string& tgl, int idPel, int idKar,
                             const vector<pair<int, int> >& daftarItem,
                             int rating, const string& review) {
        Transaksi t = {};
        t.id = idBaru(gTransaksi);
        t.tanggal = tgl;
        t.idPelanggan = idPel;
        t.idKaryawan = idKar;
        for (size_t i = 0; i < daftarItem.size(); ++i) {
            int ib = cariId(gBarang, daftarItem[i].first);
            if (ib < 0) continue;
            int qty = daftarItem[i].second;
            ItemTrx it = { gBarang[ib].id, gBarang[ib].nama, qty, gBarang[ib].hargaJual, gBarang[ib].hargaBeli, qty * gBarang[ib].hargaJual };
            t.items.push_back(it);
            t.subtotal += it.subtotal;
        }
        t.ppn = round(t.subtotal * PPN);
        t.total = t.subtotal + t.ppn;
        t.bayar = t.total;
        t.kembali = 0;
        t.poinDapat = (idPel > 0) ? (int)(t.total / 10000) : 0;
        t.rating = rating;
        t.review = review;
        gTransaksi.push_back(t);
    };

    // Transaksi dalam 3 bulan terakhir
    tambahTrxSeed(tanggalMundurHari(5),  1, 3, { {1, 3}, {2, 4}, {6, 12} }, 5, "Pelayanan sangat ramah dan cepat");
    tambahTrxSeed(tanggalMundurHari(18), 2, 3, { {4, 5}, {5, 6}, {6, 10} }, 5, "Barang lengkap, kasir sigap");
    tambahTrxSeed(tanggalMundurHari(35), 0, 2, { {1, 2}, {3, 4}, {7, 15} }, 4, "Cukup cepat meski antri");
    tambahTrxSeed(tanggalMundurHari(62), 1, 4, { {6, 20}, {8, 5} },         3, "Agak lama saat proses input");

    // Transaksi 4 - 11 bulan terakhir (masuk 1 tahun terakhir, di luar 3 bulan terakhir)
    tambahTrxSeed(tanggalMundurHari(125), 2, 3, { {1, 4}, {2, 6}, {5, 8} }, 5, "Penawaran promo sangat membantu");
    tambahTrxSeed(tanggalMundurHari(210), 1, 2, { {4, 6}, {6, 18} },        4, "Pelayanan baik dan rapi");
    tambahTrxSeed(tanggalMundurHari(300), 0, 4, { {7, 25}, {8, 4} },        4, "Stok tersedia lengkap");

    // Transaksi > 1 tahun lalu (di luar jendela 1 tahun terakhir)
    tambahTrxSeed(tanggalMundurHari(410), 1, 4, { {1, 10}, {2, 10} },       5, "Transaksi tahun lalu");
}

int main() {
    seedData();
    garis('=', 46);
    cout << "     SISTEM MANAJEMEN TOKO SERBA ADA\n";
    garis('=', 46);
    cout << "(akun contoh: admin/admin123 atau kasir/kasir123)\n";
    if (!login()) { cout << "Gagal login 3x. Program berhenti.\n"; return 1; }

       while (true) {
        cout << "\n"; garis('=', 46);
        cout << "  MENU UTAMA  |  " << gKaryawan[gUser].nama << " (" << gKaryawan[gUser].role << ")\n";
        garis('=', 46);
        cout << "1. Karyawan (admin)\n2. Pelanggan (Registrasi)\n3. Data Barang\n4. Manajemen Stok\n"
             << "5. Supplier\n6. Pembelian / Restock\n7. Voucher & Promo\n8. Kasir / Transaksi\n"
             << "9. Laporan\n0. Keluar\n";
        int p = bacaInt("Silahkan pilih [0-9] : ");
        switch (p) {
            case 1: menuKaryawan(); break;
            case 2: menuPelanggan(); break;
            case 3: menuBarang(); break;
            case 4: menuStok(); break;
            case 5: menuSupplier(); break;
            case 6: menuPembelian(); break;
            case 7: menuPromo(); break;
            case 8: menuKasir(); break;
            case 9: menuLaporan(); break;
            case 0: cout << "Terima kasih!\n"; return 0;
            default: cout << "Pilihan tidak valid!\n";
        }
    }
}