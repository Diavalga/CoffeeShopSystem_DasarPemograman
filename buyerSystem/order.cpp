#pragma once
#include <iostream>
#include <ctime>
#include "../adminSystem/stockSystem.cpp"
#include "../adminSystem/historySystem.cpp"
using namespace std;

const int MAKS_PESANAN = 20;

Item pesanan[MAKS_PESANAN];
int banyakPesanan = 0;

int cariPesanan(string nama) {
    for (int i = 0; i < banyakPesanan; i++) {
        if (kecil(pesanan[i].nama) == kecil(nama)) {
            return i;
        }
    }
    return -1;
}

void tampilMenu() {
    cetakJudul("Menu");
    for (int i = 0; i < banyakItem; i++) {
        cout << i + 1 << ". " << stok[i].nama
             << ", Harga: Rp" << stok[i].harga << "\n";
    }
    cout << "\n";
}

void tampilPesanan() {
    int total = 0;
    for (int i = 0; i < banyakPesanan; i++) {
        int subtotal = pesanan[i].jumlah * pesanan[i].harga;
        cout << pesanan[i].nama << " x" << pesanan[i].jumlah
             << " @Rp" << pesanan[i].harga << " = Rp" << subtotal << "\n";
        total += subtotal;
    }
    cout << "Total : Rp" << total << "\n";
}

void tambahOrder() {
    tampilMenu();

    int i = cariItem(inputTeks("Nama barang : "));
    if (!itemDitemukan(i)) {
        return;
    }
    if (stok[i].harga <= 0) {
        cout << "Harga belum diatur. Hubungi admin.\n\n";
        return;
    }

    int jumlah = inputAngka("Jumlah : ");
    if (!angkaPositif(jumlah, "Jumlah")) {
        return;
    }
    if (jumlah > stok[i].jumlah) {
        cout << "Stok tidak cukup.\n\n";
        return;
    }

    int p = cariPesanan(stok[i].nama);
    if (p == -1) {
        if (banyakPesanan >= MAKS_PESANAN) {
            cout << "Order penuh.\n\n";
            return;
        }
        p = banyakPesanan++;
        pesanan[p] = {stok[i].nama, 0, stok[i].harga};
    }

    pesanan[p].jumlah += jumlah;
    stok[i].jumlah -= jumlah;
    cout << "Ditambahkan.\n\n";
}

void batalOrder() {
    if (banyakPesanan == 0) {
        cout << "Order masih kosong.\n\n";
        return;
    }
    tampilPesanan();

    int p = cariPesanan(inputTeks("Nama barang yang dibatalkan : "));
    if (p == -1) {
        cout << "Barang tidak ada di order.\n\n";
        return;
    }

    stok[cariItem(pesanan[p].nama)].jumlah += pesanan[p].jumlah;
    pesanan[p] = pesanan[banyakPesanan - 1];
    banyakPesanan--;
    cout << "Dibatalkan, stok dikembalikan.\n\n";
}

void simpanRiwayat() {
    int total = 0;
    string daftar = "";
    for (int i = 0; i < banyakPesanan; i++) {
        total += pesanan[i].jumlah * pesanan[i].harga;
        if (i > 0) {
            daftar += "; ";
        }
        daftar += pesanan[i].nama + " x" + to_string(pesanan[i].jumlah)
                + " @Rp" + to_string(pesanan[i].harga);
    }

    time_t sekarang = time(0);
    char waktu[20];
    strftime(waktu, sizeof(waktu), "%Y-%m-%d %H:%M:%S", localtime(&sekarang));

    ofstream file(FILE_RIWAYAT, ios::app);
    file << waktu << "," << total << "," << daftar << "\n";
    file.close();
}

void cetakReceipt() {
    cout << "\n===== RECEIPT =====\n";
    tampilPesanan();
    cout << "===================\n\n";
}

void orderMenu() {
    bacaStok();
    banyakPesanan = 0;

    int pilihan;
    do {
        cetakJudul("Menu Order");
        cout << "1. Lihat Menu\n";
        cout << "2. Tambah Order\n";
        cout << "3. Batal Order\n";
        cout << "0. Selesai\n";
        pilihan = inputAngka("Anda : ");

        if (pilihan == 1) {
            tampilMenu();
        } else if (pilihan == 2) {
            tambahOrder();
        } else if (pilihan == 3) {
            batalOrder();
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid.\n\n";
        }
    } while (pilihan != 0);

    if (banyakPesanan > 0) {
        simpanStok();
        simpanRiwayat();
        cetakReceipt();
    }
}
