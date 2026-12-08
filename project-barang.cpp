#include "toko.h"

// =====================================================
// FUNGSI TAMPIL DAFTAR BARANG
// =====================================================
void tampilDaftarBarang() {
    if (gBarang.empty()) {
        cout << "\nBelum ada barang.\n";
    } 
    else {
        cout << "\n================ DAFTAR BARANG ================\n";

        for (size_t i = 0; i < gBarang.size(); i++) {
            double margin = gBarang[i].hargaJual - gBarang[i].hargaBeli;

            cout << "ID Barang   : " << gBarang[i].id << endl;
            cout << "Nama Barang : " << gBarang[i].nama << endl;
            cout << "Kategori    : " << gBarang[i].kategori << endl;
            cout << "Harga Beli  : " << gBarang[i].hargaBeli << endl;
            cout << "Harga Jual  : " << gBarang[i].hargaJual << endl;
            cout << "Margin      : " << margin << endl;
            cout << "Stok        : " << gBarang[i].stok << endl;
            cout << "ID Supplier : " << gBarang[i].idSupplier << endl;

            cout << "-----------------------------------------------\n";
        }
    }
}


// =====================================================
// MENU BARANG
// =====================================================
void menuBarang() {
    int pil;

    do {
        cout << "\n===== MENU BARANG =====\n";
        cout << "1. Lihat daftar barang beserta margin\n";
        cout << "2. Tambah barang\n";
        cout << "3. Ubah harga jual\n";
        cout << "4. Cari barang berdasarkan nama\n";
        cout << "5. Hapus barang (admin)\n";
        cout << "0. Kembali\n";

        pil = bacaInt("Pilihan : ");

        switch (pil) {

            // =================================================
            // 1. TAMPIL BARANG
            // =================================================
            case 1:
                tampilDaftarBarang();
                break;


            // =================================================
            // 2. TAMBAH BARANG
            // =================================================
            case 2: {
                Barang b;

                cout << "\n===== TAMBAH BARANG =====\n";

                b.id = idBaru(gBarang);

                cout << "ID Barang   : " << b.id << endl;

                b.nama = bacaString("Nama Barang : ");
                b.kategori = bacaString("Kategori    : ");
                b.hargaBeli = bacaDouble("Harga Beli  : ");
                b.hargaJual = bacaDouble("Harga Jual  : ");
                b.stok = bacaInt("Stok        : ");
                b.idSupplier = bacaInt("ID Supplier : ");

                gBarang.push_back(b);

                cout << "\nBarang berhasil ditambahkan!\n";
                break;
            }


            // =================================================
            // 3. UBAH HARGA JUAL
            // =================================================
            case 3: {
                int idCari = bacaInt(
                    "\nMasukkan ID Barang yang ingin diubah harga jualnya: "
                );

                int idx = cariId(gBarang, idCari);

                if (idx == -1) {
                    cout << "Barang dengan ID tersebut tidak ditemukan.\n";
                }
                else {
                    cout << "Harga Jual Lama : "
                         << gBarang[idx].hargaJual << endl;

                    gBarang[idx].hargaJual =
                        bacaDouble("Harga Jual Baru : ");

                    cout << "Harga jual berhasil diperbarui!\n";
                }

                break;
            }


            // =================================================
            // 4. CARI BARANG
            // =================================================
            case 4: {
                string namaCari =
                    bacaString("\nMasukkan Nama Barang yang dicari: ");

                bool ketemu = false;

                for (size_t i = 0; i < gBarang.size(); i++) {

                    if (mengandung(gBarang[i].nama, namaCari)) {

                        double margin =
                            gBarang[i].hargaJual -
                            gBarang[i].hargaBeli;

                        cout << "\n--- Barang Ditemukan ---\n";
                        cout << "ID Barang   : "
                             << gBarang[i].id << endl;

                        cout << "Nama Barang : "
                             << gBarang[i].nama << endl;

                        cout << "Kategori    : "
                             << gBarang[i].kategori << endl;

                        cout << "Harga Beli  : "
                             << gBarang[i].hargaBeli << endl;

                        cout << "Harga Jual  : "
                             << gBarang[i].hargaJual << endl;

                        cout << "Margin      : "
                             << margin << endl;

                        cout << "Stok        : "
                             << gBarang[i].stok << endl;

                        cout << "ID Supplier : "
                             << gBarang[i].idSupplier << endl;

                        cout << "-----------------------------------------------\n";

                        ketemu = true;
                    }
                }

                if (!ketemu) {
                    cout << "Barang tidak ditemukan.\n";
                }

                break;
            }


            // =================================================
            // 5. HAPUS BARANG
            // =================================================
            case 5: {

                if (!isAdmin()) {
                    cout << "\nAkses ditolak! Hanya admin yang dapat menghapus barang.\n";
                    break;
                }

                int idHapus = bacaInt(
                    "\n[ADMIN] Masukkan ID Barang yang ingin dihapus: "
                );

                int idx = cariId(gBarang, idHapus);

                if (idx == -1) {
                    cout << "Barang tidak ditemukan.\n";
                }
                else {
                    cout << "Barang yang dihapus : "
                         << gBarang[idx].nama << endl;

                    gBarang.erase(gBarang.begin() + idx);

                    cout << "Barang berhasil dihapus!\n";
                }

                break;
            }


            // =================================================
            // 0. KEMBALI
            // =================================================
            case 0:
                break;


            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pil != 0);
}
