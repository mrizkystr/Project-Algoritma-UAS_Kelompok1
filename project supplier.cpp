#include "toko.h"

// Mencetak tabel supplier
static void cetakTabelSupplier(const vector<Supplier>& daftar) {
    if (daftar.empty()) {
        cout << "  [Data supplier kosong/tidak ditemukan]\n";
        return;
    }

    garis('-', 65);

    cout << left
         << setw(6)  << "ID"
         << setw(22) << "Nama Supplier"
         << setw(18) << "Kota"
         << setw(18) << "Kontak"
         << "\n";

    garis('-', 65);

    for (size_t i = 0; i < daftar.size(); i++) {
        const Supplier& s = daftar[i];

        string nama = s.nama;
        string kota = s.kota;
        string kontak = s.kontak;

        if (nama.length() > 20) {
            nama = nama.substr(0, 17) + "...";
        }

        if (kota.length() > 16) {
            kota = kota.substr(0, 13) + "...";
        }

        if (kontak.length() > 16) {
            kontak = kontak.substr(0, 13) + "...";
        }

        cout << left
             << setw(6)  << s.id
             << setw(22) << nama
             << setw(18) << kota
             << setw(18) << kontak
             << "\n";
    }

    garis('-', 65);
}

// Menampilkan seluruh supplier
static void tampilkanDaftarSupplier() {
    cout << "\n=== DAFTAR SUPPLIER ===\n";
    cetakTabelSupplier(gSupplier);
}

// Menambahkan supplier baru
static void tambahSupplier() {
    cout << "\n--- TAMBAH SUPPLIER BARU ---\n";

    string nama = bacaString("Masukkan Nama Supplier : ");

    if (nama.empty()) {
        cout << "  [Gagal] Nama supplier tidak boleh kosong!\n";
        return;
    }

    string kota = bacaString("Masukkan Kota          : ");
    string kontak = bacaString("Masukkan Nomor Kontak  : ");

    Supplier s;

    s.id = idBaru(gSupplier);
    s.nama = nama;
    s.kota = kota;
    s.kontak = kontak;

    gSupplier.push_back(s);

    cout << "  [Sukses] Supplier '" << s.nama
         << "' berhasil ditambahkan dengan ID "
         << s.id << "!\n";
}

// Melihat barang berdasarkan supplier
static void lihatBarangSupplier() {
    cout << "\n--- LIHAT BARANG PER SUPPLIER ---\n";

    if (gSupplier.empty()) {
        cout << "  [Data supplier masih kosong]\n";
        return;
    }

    int idSup = bacaInt("Masukkan ID Supplier: ");

    int idxSup = cariId(gSupplier, idSup);

    if (idxSup == -1) {
        cout << "  [Gagal] Supplier dengan ID "
             << idSup << " tidak ditemukan!\n";
        return;
    }

    cout << "\nDaftar barang dari Supplier: "
         << gSupplier[idxSup].nama
         << " (ID: " << gSupplier[idxSup].id << ")\n";

    vector<Barang> hasil;

    for (size_t i = 0; i < gBarang.size(); i++) {
        if (gBarang[i].idSupplier == idSup) {
            hasil.push_back(gBarang[i]);
        }
    }

    if (hasil.empty()) {
        cout << "  [Belum ada barang yang terhubung dengan supplier ini]\n";
        return;
    }

    garis('-', 70);

    cout << left
         << setw(6)  << "ID"
         << setw(25) << "Nama Barang"
         << setw(15) << "Kategori"
         << setw(14) << "Harga Beli"
         << setw(8)  << "Stok"
         << "\n";

    garis('-', 70);

    for (size_t i = 0; i < hasil.size(); i++) {
        const Barang& b = hasil[i];

        string nama = b.nama;
        string kategori = b.kategori;

        if (nama.length() > 23) {
            nama = nama.substr(0, 20) + "...";
        }

        if (kategori.length() > 13) {
            kategori = kategori.substr(0, 10) + "...";
        }

        cout << left
             << setw(6)  << b.id
             << setw(25) << nama
             << setw(15) << kategori
             << setw(14) << rupiah(b.hargaBeli)
             << setw(8)  << b.stok
             << "\n";
    }

    garis('-', 70);
}

// Mencari supplier berdasarkan kota
static void cariSupplierKota() {
    cout << "\n--- CARI SUPPLIER BERDASARKAN KOTA ---\n";

    if (gSupplier.empty()) {
        cout << "  [Data supplier masih kosong]\n";
        return;
    }

    string kotaCari = bacaString("Masukkan Nama Kota: ");

    vector<Supplier> hasil;

    for (size_t i = 0; i < gSupplier.size(); i++) {
        if (mengandung(gSupplier[i].kota, kotaCari)) {
            hasil.push_back(gSupplier[i]);
        }
    }

    cout << "\nHasil Pencarian Supplier di Kota '"
         << kotaCari << "':\n";

    cetakTabelSupplier(hasil);
}

// Menu Manajemen Supplier
void menuSupplier() {
    while (true) {
        cout << "\n";

        garis('=', 40);
        cout << "       MENU MANAJEMEN SUPPLIER\n";
        garis('=', 40);

        cout << "1. Lihat Daftar Supplier\n";
        cout << "2. Tambah Supplier Baru\n";
        cout << "3. Lihat Barang dari Supplier Tertentu\n";
        cout << "4. Cari Supplier Berdasarkan Kota\n";
        cout << "0. Kembali ke Menu Utama\n";

        garis('-', 40);

        int pilihan = bacaInt("Pilih menu [0-4]: ");

        switch (pilihan) {
            case 1:
                tampilkanDaftarSupplier();
                tekanEnter();
                break;

            case 2:
                tambahSupplier();
                tekanEnter();
                break;

            case 3:
                lihatBarangSupplier();
                tekanEnter();
                break;

            case 4:
                cariSupplierKota();
                tekanEnter();
                break;

            case 0:
                return;

            default:
                cout << "  [Pilihan tidak valid!]\n";
                break;
        }
    }
}
