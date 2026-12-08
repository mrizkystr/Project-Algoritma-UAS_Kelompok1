#include "toko.h"

bool login() {
    garis('=');
    cout << "LOGIN SISTEM MANAJEMEN TOKO SERBA ADA\n";
    garis('=');

    for (int percobaan = 1; percobaan <= 3; ++percobaan) {
        string user = bacaString("Username : ");
        string pass = bacaString("Password : ");

        for (size_t i = 0; i < gKaryawan.size(); ++i) {
            if (gKaryawan[i].username == user && gKaryawan[i].password == pass) {
                gUser = (int)i;   
                cout << "\nLogin berhasil! Selamat datang, "
                     << gKaryawan[i].nama << " (" << gKaryawan[i].role << ")\n";
                return true;
            }
        }
        cout << "Username atau password salah! (percobaan "
             << percobaan << " dari 3)\n\n";
    }

    cout << "Gagal login 3 kali. Program ditutup.\n";
    return false;
}


static void tampilDaftarKaryawan() {
    garis('=', 74);
    cout << "DAFTAR KARYAWAN\n";
    garis('=', 74);
    cout << left << setw(5) << "ID" << setw(22) << "Nama"
         << setw(14) << "Username" << setw(10) << "Role"
         << "Presensi\n";
    garis('-', 74);

    for (size_t i = 0; i < gKaryawan.size(); ++i) {
        const Karyawan& k = gKaryawan[i];
        ostringstream pres;
        if (k.totalHariKerja > 0) {
            double pct = (double)k.hariHadir / k.totalHariKerja * 100.0;
            pres << k.hariHadir << "/" << k.totalHariKerja
                 << " (" << fixed << setprecision(1) << pct << "%)";
        } else {
            pres << "0/0 (0.0%)";
        }
        cout << left << setw(5) << k.id
             << setw(22) << k.nama
             << setw(14) << k.username
             << setw(10) << k.role
             << pres.str() << "\n";
    }
    garis('-', 74);
    cout << "Total: " << gKaryawan.size() << " karyawan\n";
}


static bool usernameSudahAda(const string& uname) {
    for (size_t i = 0; i < gKaryawan.size(); ++i)
        if (toLower(gKaryawan[i].username) == toLower(uname)) return true;
    return false;
}


static void tambahKaryawan() {
    if (!isAdmin()) {
        cout << "Akses ditolak! Hanya admin yang boleh menambah karyawan.\n";
        return;
    }

    garis('=');
    cout << "TAMBAH KARYAWAN\n";
    garis('=');

    string nama;
    while (true) {
        nama = bacaString("Nama lengkap        : ");
        if (!nama.empty()) break;
        cout << "  Nama tidak boleh kosong!\n";
    }

    string username;
    while (true) {
        username = bacaString("Username            : ");
        if (username.empty()) cout << "  Username tidak boleh kosong!\n";
        else if (username.find(' ') != string::npos) cout << "  Username tidak boleh mengandung spasi!\n";
        else if (usernameSudahAda(username)) cout << "  Username sudah dipakai, cari yang lain!\n";
        else break;
    }

    string password;
    while (true) {
        password = bacaString("Password (min 6)    : ");
        if (password.size() >= 6) break;
        cout << "  Password minimal 6 karakter!\n";
    }

    string role;
    while (true) {
        role = toLower(bacaString("Role (admin/kasir)  : "));
        if (role == "admin" || role == "kasir") break;
        cout << "  Role harus 'admin' atau 'kasir'!\n";
    }

    Karyawan k;
    k.id = idBaru(gKaryawan);
    k.nama = nama;
    k.username = username;
    k.password = password;
    k.role = role;
    k.hariHadir = 0;
    k.totalHariKerja = 0;
    gKaryawan.push_back(k);

    cout << "\nKaryawan berhasil ditambahkan dengan ID " << k.id << ".\n";
}

static void gantiPassword() {
    garis('=');
    cout << "GANTI PASSWORD\n";
    garis('=');

    string lama = bacaString("Password lama       : ");
    if (lama != gKaryawan[gUser].password) {
        cout << "Password lama salah!\n";
        return;
    }

    string baru;
    while (true) {
        baru = bacaString("Password baru (min 6): ");
        if (baru.size() < 6) cout << "  Password minimal 6 karakter!\n";
        else if (baru == lama) cout << "  Password baru tidak boleh sama dengan yang lama!\n";
        else break;
    }

    string konfirmasi = bacaString("Ulangi password baru : ");
    if (konfirmasi != baru) {
        cout << "Konfirmasi tidak cocok, password tidak diubah.\n";
        return;
    }

    gKaryawan[gUser].password = baru;
    cout << "Password berhasil diganti.\n";
}

static void catatPresensi() {
    if (!isAdmin()) {
        cout << "Akses ditolak! Hanya admin yang boleh mencatat presensi.\n";
        return;
    }

    tampilDaftarKaryawan();
    int id = bacaInt("\nMasukkan ID karyawan: ");
    int idx = cariId(gKaryawan, id);
    if (idx < 0) {
        cout << "Karyawan tidak ditemukan!\n";
        return;
    }

    Karyawan& k = gKaryawan[idx];
    cout << "\nKaryawan : " << k.nama << " (" << k.hariHadir << "/" << k.totalHariKerja << ")\n";
    cout << "1. Catat Hadir (+1 hadir, +1 hari kerja)\n";
    cout << "2. Catat Tidak Hadir (+1 hari kerja)\n";
    cout << "3. Atur manual jumlah hadir & total hari kerja\n";
    cout << "0. Batal\n";

    int p = bacaInt("Pilih: ");
    if (p == 1) {
        k.hariHadir += 1;
        k.totalHariKerja += 1;
        cout << "Presensi hadir dicatat. Total sekarang: " << k.hariHadir << "/" << k.totalHariKerja << ".\n";
    } else if (p == 2) {
        k.totalHariKerja += 1;
        cout << "Ketidakhadiran dicatat. Total sekarang: " << k.hariHadir << "/" << k.totalHariKerja << ".\n";
    } else if (p == 3) {
        int hadir = bacaInt("Jumlah hari hadir     : ");
        int kerja = bacaInt("Total hari kerja      : ");
        if (hadir < 0 || kerja < 0 || hadir > kerja) {
            cout << "Data presensi tidak valid (hadir harus 0..total hari kerja)!\n";
            return;
        }
        k.hariHadir = hadir;
        k.totalHariKerja = kerja;
        cout << "Presensi diperbarui: " << k.hariHadir << "/" << k.totalHariKerja << ".\n";
    } else if (p != 0) {
        cout << "Pilihan tidak valid!\n";
    }
}


void menuKaryawan() {
    while (true) {
        cout << "\n";
        garis('=');
        cout << "MENU KARYAWAN\n";
        garis('=');
        cout << "1. Lihat daftar karyawan\n";
        cout << "2. Tambah karyawan (admin)\n";
        cout << "3. Ganti password\n";
        cout << "4. Catat presensi karyawan (admin)\n";
        cout << "0. Kembali\n";
        garis('-');

        int pilih = bacaInt("Pilih menu: ");
        switch (pilih) {
            case 1: tampilDaftarKaryawan(); tekanEnter(); break;
            case 2: tambahKaryawan();       tekanEnter(); break;
            case 3: gantiPassword();        tekanEnter(); break;
            case 4: catatPresensi();        tekanEnter(); break;
            case 0: return;
            default: cout << "Menu tidak valid!\n";
        }
    }
}
