#include "toko.h"

void menuPembelian() {
    while (true) {
        garis(); cout << "  PEMBELIAN / RESTOCK DARI SUPPLIER\n"; garis();
        cout << "1. Restock barang\n2. Riwayat pembelian\n0. Kembali\n";
        int p = bacaInt("Pilih: ");
        if (p == 0) return;

        if (p == 1) {
            tampilDaftarBarang();
            int ib = cariId(gBarang, bacaInt("ID barang: "));
            if (ib < 0) { cout << "Barang tidak ditemukan!\n"; tekanEnter(); continue; }
            Barang& b = gBarang[ib];

            int is = cariId(gSupplier, b.idSupplier);
            if (is < 0) {
                for (size_t i = 0; i < gSupplier.size(); ++i) cout << " " << gSupplier[i].id << ". " << gSupplier[i].nama << "\n";
                is = cariId(gSupplier, bacaInt("ID supplier: "));
                if (is < 0) { cout << "Supplier tidak ditemukan!\n"; tekanEnter(); continue; }
                b.idSupplier = gSupplier[is].id;
            } else cout << "Supplier: " << gSupplier[is].nama << "\n";

            int qty = bacaInt("Jumlah beli: ");
            double harga = bacaDouble("Harga beli satuan: ");
            if (qty <= 0 || harga <= 0) { cout << "Jumlah dan harga harus > 0!\n"; tekanEnter(); continue; }

            double rata = (b.stok * b.hargaBeli + qty * harga) / (b.stok + qty);
            Pembelian pb = {}; pb.id = idBaru(gPembelian); pb.idSupplier = gSupplier[is].id; pb.idBarang = b.id;
            pb.qty = qty; pb.hargaSatuan = harga; pb.total = qty * harga; pb.tanggal = tanggalSekarang();
            b.hargaBeli = rata;
            tambahStok(ib, qty);
            gPembelian.push_back(pb);

            cout << "Pembelian dicatat. Total: " << rupiah(pb.total) << "\n";
            cout << "Stok baru: " << b.stok << " | Harga beli rata-rata: " << rupiah(b.hargaBeli) << "\n";
            if (b.hargaJual < b.hargaBeli) cout << "Peringatan: harga jual sekarang di bawah harga beli rata-rata!\n";
        } else if (p == 2) {
            garis('-', 72);
            cout << left << setw(6) << "No" << setw(13) << "Tanggal" << setw(20) << "Barang" << setw(6) << "Qty" << "Total\n";
            garis('-', 72);
            for (size_t i = 0; i < gPembelian.size(); ++i) {
                int ib = cariId(gBarang, gPembelian[i].idBarang);
                cout << left << setw(6) << gPembelian[i].id << setw(13) << gPembelian[i].tanggal
                     << setw(20) << (ib >= 0 ? gBarang[ib].nama.substr(0, 18) : string("(dihapus)"))
                     << setw(6) << gPembelian[i].qty << rupiah(gPembelian[i].total) << "\n";
            }
            if (gPembelian.empty()) cout << "(belum ada pembelian)\n";
        } else cout << "Pilihan tidak valid!\n";
        tekanEnter();
    }
}