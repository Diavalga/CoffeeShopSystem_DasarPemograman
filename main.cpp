#include <iostream>
#include "command.cpp"
#include "adminSystem/stockSystem.cpp"
#include "adminSystem/historySystem.cpp"
#include "buyerSystem/order.cpp"
using namespace std;

const string PASSWORD_ADMIN = "admin123";
const int MAKS_PERCOBAAN_PASSWORD = 3;

bool passwordBenar() {
    for (int percobaan = 0; percobaan < MAKS_PERCOBAAN_PASSWORD; percobaan++) {
        string password = inputTeks("Password : ");
        if (password == PASSWORD_ADMIN) {
            return true;
        }
        cout << "Password salah.\n";
    }
    return false;
}

void adminMenu() {
    int pilihan;
    do {
        cetakJudul("Menu Admin");
        cout << "1. Lihat Stok\n";
        cout << "2. Tambah Stok\n";
        cout << "3. Hapus Stok\n";
        cout << "4. Ubah Harga\n";
        cout << "5. Lihat Riwayat Pembelian\n";
        cout << "0. Kembali\n";
        pilihan = inputAngka("Anda : ");

        switch (pilihan) {
            case 1:
                lihatStok();
                break;
            case 2:
                tambahStok();
                break;
            case 3:
                hapusStok();
                break;
            case 4:
                ubahHarga();
                break;
            case 5:
                lihatRiwayat();
                break;
            case 0:
                cout << "Kembali ke menu utama.\n\n";
                break;
            default:
                cout << "Pilihan tidak valid. Silakan coba lagi.\n\n";
        }
    } while (pilihan != 0);
}

int main() {
    int pilihan;
    do {
        cetakJudul("Menu Utama");
        cout << "1. Admin\n";
        cout << "2. Pembeli\n";
        cout << "0. Keluar\n";
        pilihan = inputAngka("Anda : ");

        switch (pilihan) {
            case 1:
                if (passwordBenar()) {
                    adminMenu();
                } else {
                    cout << "Akses ditolak.\n\n";
                }
                break;
            case 2:
                orderMenu();
                break;
            case 0:
                cout << "Anda telah keluar dari program.\n";
                break;
            default:
                cout << "Pilihan tidak valid. Silakan coba lagi.\n\n";
        }
    } while (pilihan != 0);

    return 0;
}
