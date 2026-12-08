#include "toko.h"

// Struktur data untuk menyimpan informasi penjualan barang toko sembako per kuartal
struct PenjualanBarang {
    string namaBarang;
    string kategori;
    int kuartal1;
    int kuartal2;
    int kuartal3;
    int kuartal4;
    int totalSetahun;
};

// Function untuk menghitung total penjualan 1 tahun (4 Kuartal)
int hitungTotalSetahun(int q1, int q2, int q3, int q4) {
    return q1 + q2 + q3 + q4;
}

// Procedure untuk mengurutkan data dari yang terlaris (Descending) menggunakan Bubble Sort
void urutkanTerlaris(PenjualanBarang data[], int jumlahData) {
    for (int i = 0; i < jumlahData - 1; i++) {
        for (int j = 0; j < jumlahData - i - 1; j++) {
            if (data[j].totalSetahun < data[j + 1].totalSetahun) {
                // Tukar posisi data
                PenjualanBarang temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

// Procedure untuk menampilkan laporan tabel barang sembako terlaris
void tampilkanLaporan(PenjualanBarang data[], int jumlahData) {
    cout << "================================================================================\n";
    cout << "          LAPORAN BARANG TERLARIS TOKO SEMBAKO (1 TAHUN TERAKHIR)               \n";
    cout << "          Periode: " << tanggalMundurBulan(12) << " s.d. " << tanggalSekarang() << "\n";
    cout << "================================================================================\n";
    cout << left << setw(5) << "No"
         << setw(22) << "Nama Barang"
         << setw(13) << "Kategori"
         << setw(8) << "Q1"
         << setw(8) << "Q2"
         << setw(8) << "Q3"
         << setw(8) << "Q4"
         << setw(10) << "Total" << endl;
    cout << "--------------------------------------------------------------------------------\n";

    for (int i = 0; i < jumlahData; i++) {
        cout << left << setw(5) << i + 1
             << setw(22) << data[i].namaBarang.substr(0, 20)
             << setw(13) << data[i].kategori.substr(0, 11)
             << setw(8) << data[i].kuartal1
             << setw(8) << data[i].kuartal2
             << setw(8) << data[i].kuartal3
             << setw(8) << data[i].kuartal4
             << setw(10) << data[i].totalSetahun << endl;
    }
    cout << "================================================================================\n";
    if (jumlahData > 0 && data[0].totalSetahun > 0) {
        cout << "Barang Paling Laris Tahun Ini: " << data[0].namaBarang
             << " (" << data[0].totalSetahun << " unit terjual)\n";
    } else {
        cout << "Belum ada penjualan barang dalam 1 tahun terakhir.\n";
    }
}

void laporanBarangTerlaris1Tahun() {
    vector<PenjualanBarang> daftarBarang;

    // Inisialisasi daftar produk dari data barang toko sembako
    for (size_t i = 0; i < gBarang.size(); i++) {
        PenjualanBarang pb = {gBarang[i].nama, gBarang[i].kategori, 0, 0, 0, 0, 0};
        daftarBarang.push_back(pb);
    }

    string batasAwal  = tanggalMundurBulan(12);
    string batasQ1    = tanggalMundurBulan(9);
    string batasQ2    = tanggalMundurBulan(6);
    string batasQ3    = tanggalMundurBulan(3);
    string batasAkhir = tanggalSekarang();

    // Rekap jumlah terjual per kuartal (Q1 - Q4) dari transaksi 1 tahun terakhir
    for (size_t i = 0; i < gTransaksi.size(); i++) {
        const Transaksi& t = gTransaksi[i];
        if (t.tanggal.size() != 10 || t.tanggal < batasAwal || t.tanggal > batasAkhir) continue;

        int kuartal = 4;
        if (t.tanggal < batasQ1) kuartal = 1;
        else if (t.tanggal < batasQ2) kuartal = 2;
        else if (t.tanggal < batasQ3) kuartal = 3;

        for (size_t j = 0; j < t.items.size(); j++) {
            const ItemTrx& it = t.items[j];
            int idx = -1;
            for (size_t k = 0; k < daftarBarang.size(); k++) {
                if (daftarBarang[k].namaBarang == it.nama) {
                    idx = (int)k;
                    break;
                }
            }
            if (idx < 0) {
                int ib = cariId(gBarang, it.idBarang);
                string kat = (ib >= 0) ? gBarang[ib].kategori : string("Sembako");
                PenjualanBarang pb = {it.nama, kat, 0, 0, 0, 0, 0};
                daftarBarang.push_back(pb);
                idx = (int)daftarBarang.size() - 1;
            }

            if (kuartal == 1) daftarBarang[idx].kuartal1 += it.qty;
            else if (kuartal == 2) daftarBarang[idx].kuartal2 += it.qty;
            else if (kuartal == 3) daftarBarang[idx].kuartal3 += it.qty;
            else daftarBarang[idx].kuartal4 += it.qty;
        }
    }

    if (daftarBarang.empty()) {
        cout << "Belum ada data barang.\n";
        return;
    }

    int jumlahBarang = (int)daftarBarang.size();

    // Menghitung total penjualan 1 tahun untuk setiap barang menggunakan Function
    for (int i = 0; i < jumlahBarang; i++) {
        daftarBarang[i].totalSetahun = hitungTotalSetahun(
            daftarBarang[i].kuartal1,
            daftarBarang[i].kuartal2,
            daftarBarang[i].kuartal3,
            daftarBarang[i].kuartal4
        );
    }

    // Mengurutkan barang dari yang paling laris
    urutkanTerlaris(&daftarBarang[0], jumlahBarang);

    // Menampilkan hasil laporan
    tampilkanLaporan(&daftarBarang[0], jumlahBarang);
}
