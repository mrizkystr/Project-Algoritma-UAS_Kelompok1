#include "toko.h"

double hitungVoucher(const string& kode, double subtotal, string& pesan) {
    string k = toUpper(kode);
    for (size_t i = 0; i < gVoucher.size(); ++i) {
        const Voucher& v = gVoucher[i];
        if (v.kode != k) continue;
        if (!v.aktif) { pesan = "Voucher tidak aktif."; return 0; }
        if (subtotal < v.minBelanja) { pesan = "Minimal belanja " + rupiah(v.minBelanja) + " untuk voucher ini."; return 0; }
        double diskon = min(subtotal * v.persen / 100.0, v.maxDiskon);
        pesan = "Voucher " + k + " berhasil: potongan " + rupiah(diskon);
        return diskon;
    }
    pesan = "Kode voucher tidak ditemukan.";
    return 0;
}

void menuPromo() {
    while (true) {
        garis(); cout << "  VOUCHER & PROMO\n"; garis();
        cout << "1. Daftar voucher\n2. Tambah voucher (admin)\n3. Aktif/nonaktifkan voucher (admin)\n0. Kembali\n";
        int p = bacaInt("Pilih: ");
        if (p == 0) return;

        if (p == 1) {
            garis('-', 66);
            cout << left << setw(12) << "Kode" << setw(8) << "Persen" << setw(16) << "Min Belanja" << setw(14) << "Maks Diskon" << "Status\n";
            garis('-', 66);
            for (size_t i = 0; i < gVoucher.size(); ++i)
                cout << left << setw(12) << gVoucher[i].kode << setw(8) << gVoucher[i].persen
                     << setw(16) << rupiah(gVoucher[i].minBelanja) << setw(14) << rupiah(gVoucher[i].maxDiskon)
                     << (gVoucher[i].aktif ? "AKTIF" : "NONAKTIF") << "\n";
        } else if (p == 2) {
            if (!isAdmin()) cout << "Akses ditolak: hanya admin.\n";
            else {
                Voucher v; v.kode = toUpper(bacaString("Kode voucher: "));
                v.persen = bacaDouble("Persen diskon (1-100): ");
                v.minBelanja = bacaDouble("Minimal belanja: ");
                v.maxDiskon = bacaDouble("Maksimal potongan: ");
                v.aktif = true;
                bool dobel = false;
                for (size_t i = 0; i < gVoucher.size(); ++i) if (gVoucher[i].kode == v.kode) dobel = true;
                if (v.kode.empty()) cout << "Kode kosong!\n";
                else if (dobel) cout << "Kode sudah ada!\n";
                else if (v.persen <= 0 || v.persen > 100) cout << "Persen harus 1-100!\n";
                else { gVoucher.push_back(v); cout << "Voucher ditambahkan.\n"; }
            }
        } else if (p == 3) {
            if (!isAdmin()) cout << "Akses ditolak: hanya admin.\n";
            else {
                string kode = toUpper(bacaString("Kode voucher: ")); bool ada = false;
                for (size_t i = 0; i < gVoucher.size(); ++i)
                    if (gVoucher[i].kode == kode) {
                        gVoucher[i].aktif = !gVoucher[i].aktif; ada = true;
                        cout << kode << " sekarang " << (gVoucher[i].aktif ? "AKTIF" : "NONAKTIF") << ".\n";
                    }
                if (!ada) cout << "Kode tidak ditemukan.\n";
            }
        } else { cout << "Pilihan tidak valid!\n"; }
        tekanEnter();
    }
}