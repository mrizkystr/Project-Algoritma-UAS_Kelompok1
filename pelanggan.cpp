#include "toko.h"

const int BATAS_SILVER = 100;
const int BATAS_GOLD   = 500;

string hitungTier(int poin) {
    if (poin >= BATAS_GOLD)   return "Gold";
    if (poin >= BATAS_SILVER) return "Silver";
    return "Bronze";
}

double persenDiskonTier(const string& tier) {
    if (tier == "Gold")   return 0.10;
    if (tier == "Silver") return 0.05;
    return 0.0;
}

void tambahPoin(int idx, int poin) {
    if (idx < 0 || idx >= (int)gPelanggan.size()) return;
    gPelanggan[idx].poin += poin;
}

static bool hpValid(const string& hp) {
    if (hp.size() < 10 || hp.size() > 13) return false;
    if (hp.substr(0, 2) != "08") return false;
    for (size_t i = 0; i < hp.size(); ++i)
        if (!isdigit((unsigned char)hp[i])) return false;
    return true;
}

static bool hpSudahTerdaftar(const string& hp) {
    for (size_t i = 0; i < gPelanggan.size(); ++i)
        if (gPelanggan[i].hp == hp) return true;
    return false;
}

static void registrasiMember() {
    garis('=');
    cout << "REGISTRASI MEMBER BARU\n";
    garis('=');

    string nama;
    while (true) {
        nama = bacaString("Nama pelanggan : ");
        if (!nama.empty()) break;
        cout << "  Nama tidak boleh kosong!\n";
    }

    string hp;
    while (true) {
        hp = bacaString("No. HP         : ");
        if (!hpValid(hp)) cout << "  Nomor HP tidak valid! (angka saja, awalan 08, 10-13 digit)\n";
        else if (hpSudahTerdaftar(hp)) cout << "  Nomor HP sudah terdaftar!\n";
        else break;
    }

    Pelanggan p;
    p.id = idBaru(gPelanggan);
    p.nama = nama;
    p.hp = hp;
    p.poin = 0;
    gPelanggan.push_back(p);

    cout << "\nMember berhasil didaftarkan! ID: " << p.id
         << " | Tier: " << hitungTier(p.poin) << "\n";
}

static void cetakBarisPelanggan(const Pelanggan& p) {
    cout << left << setw(5) << p.id
         << setw(25) << p.nama
         << setw(15) << p.hp
         << setw(8) << p.poin
         << setw(8) << hitungTier(p.poin) << "\n";
}

static void cetakHeaderPelanggan() {
    cout << left << setw(5) << "ID" << setw(25) << "Nama"
         << setw(15) << "No. HP" << setw(8) << "Poin" << setw(8) << "Tier" << "\n";
    garis('-');
}

static void daftarPelanggan() {
    garis('=');
    cout << "DAFTAR PELANGGAN\n";
    garis('=');
    if (gPelanggan.empty()) { cout << "Belum ada pelanggan terdaftar.\n"; return; }

    cetakHeaderPelanggan();
    for (size_t i = 0; i < gPelanggan.size(); ++i) cetakBarisPelanggan(gPelanggan[i]);
    garis('-');
    cout << "Total: " << gPelanggan.size() << " pelanggan\n";
}

static void cariPelanggan() {
    garis('=');
    cout << "CARI PELANGGAN\n";
    garis('=');
    string kata = bacaString("Masukkan nama (boleh sebagian): ");
    if (kata.empty()) { cout << "Kata kunci tidak boleh kosong!\n"; return; }

    bool ada = false;
    for (size_t i = 0; i < gPelanggan.size(); ++i) {
        if (mengandung(gPelanggan[i].nama, kata)) {
            if (!ada) { cout << "\n"; cetakHeaderPelanggan(); }
            cetakBarisPelanggan(gPelanggan[i]);
            ada = true;
        }
    }
    if (!ada) cout << "Pelanggan dengan nama \"" << kata << "\" tidak ditemukan.\n";
}

static void riwayatPelanggan() {
    garis('=');
    cout << "RIWAYAT BELANJA PELANGGAN\n";
    garis('=');
    int id = bacaInt("Masukkan ID pelanggan: ");
    int idx = cariId(gPelanggan, id);
    if (idx == -1) { cout << "Pelanggan tidak ditemukan!\n"; return; }

    const Pelanggan& p = gPelanggan[idx];
    cout << "\nNama  : " << p.nama << "\n";
    cout << "Poin  : " << p.poin << " (" << hitungTier(p.poin) << ")\n\n";

    double totalBelanja = 0;
    int jumlah = 0;
    for (size_t i = 0; i < gTransaksi.size(); ++i) {
        const Transaksi& t = gTransaksi[i];
        if (t.idPelanggan != id) continue;

        if (jumlah == 0) {
            cout << left << setw(8) << "Trx" << setw(14) << "Tanggal"
                 << setw(8) << "Item" << "Total\n";
            garis('-');
        }
        cout << left << setw(8) << t.id << setw(14) << t.tanggal
             << setw(8) << t.items.size() << rupiah(t.total) << "\n";
        totalBelanja += t.total;
        jumlah++;
    }

    if (jumlah == 0) {
        cout << "Belum ada transaksi untuk pelanggan ini.\n";
        return;
    }
    garis('-');
    cout << "Jumlah transaksi : " << jumlah << "\n";
    cout << "Total belanja    : " << rupiah(totalBelanja) << "\n";
}

void menuPelanggan() {
    while (true) {
        cout << "\n";
        garis('=');
        cout << "MENU PELANGGAN\n";
        garis('=');
        cout << "1. Registrasi member\n";
        cout << "2. Daftar pelanggan\n";
        cout << "3. Cari pelanggan (nama)\n";
        cout << "4. Riwayat & total belanja\n";
        cout << "0. Kembali\n";
        garis('-');

        int pilih = bacaInt("Pilih menu: ");
        switch (pilih) {
            case 1: registrasiMember(); tekanEnter(); break;
            case 2: daftarPelanggan();  tekanEnter(); break;
            case 3: cariPelanggan();    tekanEnter(); break;
            case 4: riwayatPelanggan(); tekanEnter(); break;
            case 0: return;
            default: cout << "Menu tidak valid!\n";
        }
    }
}
