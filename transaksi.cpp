#include "toko.h"
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

void cetakStruk(const Transaksi& t, ostream& os) {
    int ip = cariId(gPelanggan, t.idPelanggan);
    int ik = cariId(gKaryawan, t.idKaryawan);
    auto baris = [&](const string& label, const string& nilai) {
        os << left << setw(26) << label << right << setw(20) << nilai << "\n";
    };
    os << string(46, '=') << "\n";
    os << "              TOKO SERBA ADA\n";
    os << string(46, '=') << "\n";
    os << right << "No. Transaksi : TRX-" << setfill('0') << setw(4) << t.id << setfill(' ') << "\n";
    os << "Tanggal       : " << t.tanggal << "\n";
    os << "Kasir         : " << (ik >= 0 ? gKaryawan[ik].nama : string("-")) << "\n";
    os << "Pelanggan     : " << (ip >= 0 ? gPelanggan[ip].nama + " (" + hitungTier(gPelanggan[ip].poin) + ")" : string("Umum")) << "\n";
    os << string(46, '-') << "\n";
    for (size_t i = 0; i < t.items.size(); ++i) {
        const ItemTrx& it = t.items[i];
        os << left << setw(18) << it.nama.substr(0, 17) << right << setw(4) << it.qty
           << setw(12) << rupiah(it.harga) << setw(12) << rupiah(it.subtotal) << "\n";
    }
    os << string(46, '-') << "\n";
    baris("Subtotal", rupiah(t.subtotal));
    if (t.diskonMember > 0) baris("Diskon member", "-" + rupiah(t.diskonMember));
    if (t.diskonVoucher > 0) baris("Voucher " + t.kodeVoucher, "-" + rupiah(t.diskonVoucher));
    baris("PPN 11%", rupiah(t.ppn));
    baris("TOTAL", rupiah(t.total));
    baris("Bayar", rupiah(t.bayar));
    baris("Kembali", rupiah(t.kembali));
    os << string(46, '-') << "\n";
    if (t.poinDapat > 0) os << "Poin didapat  : " << t.poinDapat << "\n";
    if (t.rating > 0) {
        os << "Rating        : " << t.rating << "/5\n";
        if (!t.review.empty()) os << "Review        : " << t.review << "\n";
    }
    os << "     Terima kasih, selamat berbelanja!\n";
    os << string(46, '=') << "\n";
}

static void transaksiBaru() {
    Transaksi t = {};
    t.id = idBaru(gTransaksi);
    t.tanggal = tanggalSekarang();
    t.idKaryawan = gKaryawan[gUser].id;
    t.idPelanggan = 0;

    int ip = -1;
    int idp = bacaInt("ID pelanggan (0 = umum): ");
    if (idp != 0) {
        ip = cariId(gPelanggan, idp);
        if (ip < 0) cout << "Pelanggan tidak ditemukan, dilanjutkan sebagai pelanggan umum.\n";
        else { t.idPelanggan = idp; cout << "Member: " << gPelanggan[ip].nama << " (" << hitungTier(gPelanggan[ip].poin) << ")\n"; }
    }

    tampilDaftarBarang();
    while (true) {
        int id = bacaInt("ID barang (0 = selesai): ");
        if (id == 0) break;
        int ib = cariId(gBarang, id);
        if (ib < 0) { cout << "Barang tidak ditemukan!\n"; continue; }
        int qty = bacaInt("Jumlah: ");
        if (qty <= 0) { cout << "Jumlah harus > 0!\n"; continue; }
        int sudah = 0;
        for (size_t i = 0; i < t.items.size(); ++i) if (t.items[i].idBarang == id) sudah += t.items[i].qty;
        if (qty + sudah > gBarang[ib].stok) { cout << "Stok tidak cukup! Sisa: " << (gBarang[ib].stok - sudah) << "\n"; continue; }
        bool ketemu = false;
        for (size_t i = 0; i < t.items.size(); ++i)
            if (t.items[i].idBarang == id) { t.items[i].qty += qty; t.items[i].subtotal = t.items[i].qty * t.items[i].harga; ketemu = true; }
        if (!ketemu) {
            ItemTrx it = { id, gBarang[ib].nama, qty, gBarang[ib].hargaJual, gBarang[ib].hargaBeli, qty * gBarang[ib].hargaJual };
            t.items.push_back(it);
        }
        cout << "  + " << gBarang[ib].nama << " x" << qty << "\n";
    }
    if (t.items.empty()) { cout << "Keranjang kosong, transaksi dibatalkan.\n"; return; }

    for (size_t i = 0; i < t.items.size(); ++i) t.subtotal += t.items[i].subtotal;
    if (ip >= 0) t.diskonMember = round(t.subtotal * persenDiskonTier(hitungTier(gPelanggan[ip].poin)));

    string kode = bacaString("Kode voucher (ENTER = lewati): ");
    if (!kode.empty()) {
        string pesan;
        double d = hitungVoucher(kode, t.subtotal - t.diskonMember, pesan);
        cout << "  " << pesan << "\n";
        if (d > 0) { t.diskonVoucher = d; t.kodeVoucher = toUpper(kode); }
    }
    double dpp = t.subtotal - t.diskonMember - t.diskonVoucher;
    t.ppn = round(dpp * PPN);
    t.total = dpp + t.ppn;
    cout << "\nTOTAL BAYAR: " << rupiah(t.total) << "\n";

    while (true) {
        t.bayar = bacaDouble("Uang bayar: ");
        if (t.bayar >= t.total) break;
        cout << "Uang kurang " << rupiah(t.total - t.bayar) << "!\n";
    }
    t.kembali = t.bayar - t.total;

    for (size_t i = 0; i < t.items.size(); ++i)
        kurangiStok(cariId(gBarang, t.items[i].idBarang), t.items[i].qty);
    t.poinDapat = 0;
    if (ip >= 0) { t.poinDapat = (int)(t.total / 10000); tambahPoin(ip, t.poinDapat); }
    while (true) {
        int r = bacaInt("Rating kepuasan pelanggan (1-5, 0 = lewati): ");
        if (r == 0) { t.rating = 0; t.review = ""; break; }
        if (r >= 1 && r <= 5) {
            t.rating = r;
            t.review = bacaString("Review pelanggan (opsional): ");
            break;
        }
        cout << "  Rating harus 1-5 atau 0 untuk melewati!\n";
    }
    gTransaksi.push_back(t);

    cout << "\n";
    cetakStruk(t, cout);
#ifdef _WIN32
    _mkdir("struk");
#else
    mkdir("struk", 0755);
#endif
    string namaFileStruk = "struk/struk_TRX" + to_string(t.id) + ".txt";
    ofstream f(namaFileStruk.c_str());
    if (f) { cetakStruk(t, f); cout << "Struk disimpan: " << namaFileStruk << "\n"; }
}

void menuKasir() {
    while (true) {
        garis(); cout << "  KASIR / TRANSAKSI PENJUALAN\n"; garis();
        cout << "1. Transaksi baru\n2. Riwayat transaksi\n3. Cetak ulang struk\n0. Kembali\n";
        int p = bacaInt("Pilih: ");
        if (p == 0) return;

        if (p == 1) transaksiBaru();
        else if (p == 2) {
            garis('-', 60);
            cout << left << setw(10) << "No" << setw(13) << "Tanggal" << setw(18) << "Pelanggan" << "Total\n";
            garis('-', 60);
            for (size_t i = 0; i < gTransaksi.size(); ++i) {
                int ip = cariId(gPelanggan, gTransaksi[i].idPelanggan);
                cout << left << setw(10) << ("TRX-" + to_string(gTransaksi[i].id)) << setw(13) << gTransaksi[i].tanggal
                     << setw(18) << (ip >= 0 ? gPelanggan[ip].nama.substr(0, 16) : string("Umum"))
                     << rupiah(gTransaksi[i].total) << "\n";
            }
            if (gTransaksi.empty()) cout << "(belum ada transaksi)\n";
        } else if (p == 3) {
            int i = cariId(gTransaksi, bacaInt("Nomor transaksi: "));
            if (i < 0) cout << "Transaksi tidak ditemukan!\n"; else cetakStruk(gTransaksi[i], cout);
        } else cout << "Pilihan tidak valid!\n";
        tekanEnter();
    }
}