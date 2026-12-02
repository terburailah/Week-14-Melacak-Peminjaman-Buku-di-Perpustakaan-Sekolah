#include <iostream>
#include <string>
using namespace std;

// struktur data buku
struct Buku {
    string noID;
    string judul; 
    string pengarang;
    string penerbit;
    int tersedia; // 1 = tersedia, 0 = dipinjam
};

// struktur data siswa
struct Siswa {
    string nomorSiswa;
    string bukuDipinjam[2]; // maksimal 2 buku
    int jumlahPinjam;
};

// menampilkan menu utama
void tampilkanMenu() {
    cout << "Pilihan menu:\n";
    cout << "1. Lihat tabel ('T')\n";
    cout << "2. Lihat pinjaman saya ('S')\n";
    cout << "3. Pinjam buku ('P')\n";
    cout << "4. Kembalikan buku ('K')\n";
    cout << "5. Keluar ('L')\n";
}

// menampilkan tabel buku
void lihatTabel(Buku buku[], int jumlahBuku) {
    cout << "ID | JUDUL | PENGARANG | PENERBIT | TERSEDIA" << endl 
         << "-----------------------------------------------" << endl;
    for (int i = 0; i < jumlahBuku; i++) {
        cout << buku[i].noID << " | "
             << buku[i].judul << " | "
             << buku[i].pengarang << " | "
             << buku[i].penerbit << " | "
             << buku[i].tersedia << "\n";
    }
}

// menampilkan pinjaman siswa
void lihatPinjamanSaya(Siswa siswa) {
    cout << "Nomor siswa " << siswa.nomorSiswa << " sedang meminjam buku ";
    if (siswa.jumlahPinjam == 0) {
        cout << "-\n";
    } else {
        for (int i = 0; i < siswa.jumlahPinjam; i++) {
            cout << siswa.bukuDipinjam[i];
            if (i < siswa.jumlahPinjam - 1) {
                cout << ", ";
            }
        }
        cout << "\n";
    }
}
// program peminjaman buku
void pinjamBuku(Buku buku[], int jumlahBuku, Siswa &siswa) {
    if (siswa.jumlahPinjam >= 2) {
        cout << "Anda sudah meminjam 2 buku, tidak bisa meminjam lagi\n";
        return;
    }

    string idCari;
    cout << "Tulis ID buku yang akan dipinjam:\nYour input: ";
    cin >> idCari;

    int indeks = -1;
    for (int i = 0; i < jumlahBuku; i++) {
        if (buku[i].noID == idCari) {
            indeks = i;
            break;
        }
    }

    if (indeks == -1) {
        cout << "Mohon maaf buku " << idCari << " tidak ada di dalam daftar\n";
    } else if (buku[indeks].tersedia == 0) {
        cout << "Mohon maaf buku sedang dipinjam.\n";
    } else {
        buku[indeks].tersedia = 0;
        siswa.bukuDipinjam[siswa.jumlahPinjam] = idCari;
        siswa.jumlahPinjam++;
        cout << "Siswa " << siswa.nomorSiswa << " telah berhasil meminjam buku " << idCari << "\n";
    }
}
// program pengembalian buku
void kembalikanBuku(Buku buku[], int jumlahBuku, Siswa &siswa) {
    string idKembali;
    cout << "Tulis ID buku yang akan dikembalikan:\nYour input: ";
    cin >> idKembali;

    int indeks = -1;
    for (int i = 0; i < jumlahBuku; i++) {
        if (buku[i].noID == idKembali) {
            indeks = i;
            break;
        }
    }
    if (indeks == -1) {
        cout << "Mohon maaf buku " << idKembali << " tidak ada di dalam daftar\n";
        return;
    }
    buku[indeks].tersedia = 1;

    // hapus ID buku dari daftar pinjaman siswa jika ada
    for (int i = 0; i < siswa.jumlahPinjam; i++) {
        if (siswa.bukuDipinjam[i] == idKembali) {
            for (int j = i; j < siswa.jumlahPinjam - 1; j++) {
                siswa.bukuDipinjam[j] = siswa.bukuDipinjam[j + 1];
            }
            siswa.jumlahPinjam--;
            break;
        }
    }
    cout << "Siswa " << siswa.nomorSiswa << " telah berhasil mengembalikan buku " << idKembali << "\n";
}

int main() {
    const int JUMLAH_BUKU = 4;
    Buku buku[JUMLAH_BUKU] = {
        {"01", "judul1", "pengarang1", "penerbit1", 1},
        {"02", "judul2", "pengarang2", "penerbit2", 0},
        {"03", "judul3", "pengarang3", "penerbit3", 0},
        {"04", "judul4", "pengarang4", "penerbit4", 0}
    };
    Siswa siswa = {"007", {"02", "04"}, 2};

    string pilihan;
    cout << "Selamat datang di perpustakaan sekolah!\n";

    while (true) {
        tampilkanMenu();
        cout << "Your input: ";
        cin >> pilihan;

        if (pilihan == "T" || pilihan == "t") {
            lihatTabel(buku, JUMLAH_BUKU);
        } else if (pilihan == "S" || pilihan == "s") {
            lihatPinjamanSaya(siswa);
        } else if (pilihan == "P" || pilihan == "p") {
            pinjamBuku(buku, JUMLAH_BUKU, siswa);
        } else if (pilihan == "K" || pilihan == "k") {
            kembalikanBuku(buku, JUMLAH_BUKU, siswa);
        } else if (pilihan == "L" || pilihan == "l") {
            cout << "Program ditutup\n";
            cout << "Terima kasih\n";
            break;
        } else {
            cout << "Input tidak ada di pilihan menu\n";
        }
    }
    return 0;
}

/*
Teknik Pemrograman C++ yang Digunakan:
1. Struct = digunakan untuk menyimpan data buku dan data siswa.
2. Array = digunakan untuk menyimpan daftar buku dan daftar pinjaman siswa.
3. Looping = digunakan untuk menampilkan daftar buku dan daftar pinjaman siswa.
4. Conditional Statement = digunakan untuk mengecek status buku dan status siswa.
5. Percabangan = digunakan untuk menampilkan menu dan melakukan aksi sesuai pilihan menu.
*/