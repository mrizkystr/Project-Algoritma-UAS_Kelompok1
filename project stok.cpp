#include "toko.h"

// Mendapatkan status stok
static string dapatkanStatusStok(int stok) {
    if (stok <= 0) {
        return "HABIS";
    } else if (stok <= BATAS_STOK_MIN) {
        return "MENIPIS";
    } else {
        return "AMAN";
    }
}

// Menampilkan status stok seluruh barang
static void tampilkanStatusStok() {
    cout << "\n=== STATUS STOK SELURUH BARANG ===\n";

    if (gBarang.empty()) {
        cout << "  [Data barang masih kosong]\n";
        return;
    }

    garis('-', 70);

    cout << left
         << setw(6)  << "ID"
         << setw(25) << "Nama Barang"
         << setw(15) << "Kategori"
         << setw(10) << "Stok"
         << setw(12) << "Status" << "\n";

    garis('-', 70);

    for (size_t i = 0; i < gBarang.size(); i++) {
        const Barang& b = gBarang[i];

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
             << setw(10) << b.stok
             << setw(12) << dapatkanStatusStok(b.stok)
             << "\n";
    }

    garis('-', 70);
}

// Menampilkan stok yang menipis dan habis
static void tampilkanStokMenipis() {
    cout << "\n=== DAFTAR STOK MENIPIS & HABIS ===\n";
    cout << "Batas stok minimum: " << BATAS_STOK_MIN << "\n";

    if (gBarang.empty()) {
        cout << "  [Data barang masih kosong]\n";
        return;
    }

    // Diperbaiki: tipe vector harus ditentukan
    vector<Barang> menipis;

    for (size_t i = 0; i < gBarang.size(); i++) {
        if (gBarang[i].stok <= BATAS_STOK_MIN) {
            menipis.push_back(gBarang[i]);
        }
    }

    if (menipis.empty()) {
        cout << "  [Semua stok barang dalam kondisi AMAN]\n";
        return;
    }

    garis('-', 70);

    cout << left
         << setw(6)  << "ID"
         << setw(25) << "Nama Barang"
         << setw(15) << "Kategori"
         << setw(10) << "Stok"
         << setw(12) << "Status" << "\n";

    garis('-', 70);

    for (size_t i = 0; i < menipis.size(); i++) {
        const Barang& b = menipis[i];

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
             << setw(10) << b.stok
             << setw(12) << dapatkanStatusStok(b.stok)
             << "\n";
    }

    garis('-', 70);
}

// Penyesuaian stok / stok opname
static void penyesuaianStok() {
    cout << "\n--- PENYESUAIAN STOK / STOK OPNAME ---\n";

    if (!isAdmin()) {
        cout << "  [Akses Ditolak] Fitur ini hanya dapat diakses oleh Admin!\n";
        return;
    }

    if (gBarang.empty()) {
        cout << "  [Data barang masih kosong]\n";
        return;
    }

    int id = bacaInt("Masukkan ID Barang: ");
    int idx = cariId(gBarang, id);

    if (idx == -1) {
        cout << "  [Gagal] Barang dengan ID "
             << id << " tidak ditemukan!\n";
        return;
    }

    cout << "\nDetail Barang:\n";
    cout << "  Nama Barang : " << gBarang[idx].nama << "\n";
    cout << "  Stok Sistem : " << gBarang[idx].stok << "\n";

    int stokFisik = bacaInt(
        "Masukkan Jumlah Stok Fisik (Nyata): "
    );

    if (stokFisik < 0) {
        cout << "  [Gagal] Stok fisik tidak boleh negatif!\n";
        return;
    }

    int selisih = stokFisik - gBarang[idx].stok;

    gBarang[idx].stok = stokFisik;

    cout << "\n  [Sukses] Stok opname berhasil!\n";

    if (selisih > 0) {
        cout << "  Penambahan stok: +" << selisih
             << " unit.\n";
    } else if (selisih < 0) {
        cout << "  Pengurangan stok: " << selisih
             << " unit.\n";
    } else {
        cout << "  Stok fisik sesuai dengan data sistem.\n";
    }
}

// Menghitung nilai persediaan
static void hitungNilaiPersediaan() {
    cout << "\n=== LAPORAN NILAI PERSEDIAAN BARANG ===\n";

    if (gBarang.empty()) {
        cout << "  [Data barang masih kosong]\n";
        return;
    }

    double totalNilaiModal = 0.0;
    double totalNilaiJual = 0.0;
    int totalUnit = 0;

    garis('-', 80);

    cout << left
         << setw(6)  << "ID"
         << setw(22) << "Nama Barang"
         << setw(8)  << "Stok"
         << setw(15) << "Harga Beli"
         << setw(15) << "Total Modal"
         << setw(14) << "Nilai Jual"
         << "\n";

    garis('-', 80);

    for (size_t i = 0; i < gBarang.size(); i++) {
        const Barang& b = gBarang[i];

        double subtotalModal = b.hargaBeli * b.stok;
        double subtotalJual = b.hargaJual * b.stok;

        totalNilaiModal += subtotalModal;
        totalNilaiJual += subtotalJual;
        totalUnit += b.stok;

        string nama = b.nama;

        if (nama.length() > 20) {
            nama = nama.substr(0, 17) + "...";
        }

        cout << left
             << setw(6)  << b.id
             << setw(22) << nama
             << setw(8)  << b.stok
             << setw(15) << rupiah(b.hargaBeli)
             << setw(15) << rupiah(subtotalModal)
             << setw(14) << rupiah(subtotalJual)
             << "\n";
    }

    garis('-', 80);

    double potensiLaba = totalNilaiJual - totalNilaiModal;

    cout << "  Total Variasi Barang   : "
         << gBarang.size() << " Jenis\n";

    cout << "  Total Unit Barang      : "
         << totalUnit << " Unit\n";

    cout << "  Total Modal Persediaan : "
         << rupiah(totalNilaiModal) << "\n";

    cout << "  Estimasi Nilai Jual    : "
         << rupiah(totalNilaiJual) << "\n";

    cout << "  Estimasi Potensi Laba  : "
         << rupiah(potensiLaba) << "\n";

    garis('=', 80);
}

// Menambah stok
void tambahStok(int idx, int qty) {
    if (idx >= 0 && idx < (int)gBarang.size()) {
        if (qty > 0) {
            gBarang[idx].stok += qty;
        }
    }
}

// Mengurangi stok
bool kurangiStok(int idx, int qty) {
    if (idx >= 0 && idx < (int)gBarang.size()) {
        if (qty > 0 && gBarang[idx].stok >= qty) {
            gBarang[idx].stok -= qty;
            return true;
        }
    }

    return false;
}

// Menu manajemen stok
void menuStok() {
    while (true) {
        cout << "\n";

        garis('=', 40);
        cout << "       MENU MANAJEMEN STOK\n";
        garis('=', 40);

        cout << "1. Status Stok Seluruh Barang\n";
        cout << "2. Daftar Stok Menipis & Habis\n";
        cout << "3. Penyesuaian Stok / Stok Opname (Admin)\n";
        cout << "4. Hitung Nilai Persediaan Barang\n";
        cout << "0. Kembali ke Menu Utama\n";

        garis('-', 40);

        int pilihan = bacaInt("Pilih menu [0-4]: ");

        switch (pilihan) {
            case 1:
                tampilkanStatusStok();
                tekanEnter();
                break;

            case 2:
                tampilkanStokMenipis();
                tekanEnter();
                break;

            case 3:
                penyesuaianStok();
                tekanEnter();
                break;

            case 4:
                hitungNilaiPersediaan();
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
