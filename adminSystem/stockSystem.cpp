#pragma once
#include <iostream>
#include <fstream>
#include "../command.cpp"
using namespace std;

const string FILE_STOK = "data/stock.txt";
const int MAKS_STOK = 100;
const int SELISIH_HURUF = 'a' - 'A';

struct Item {
    string nama;
    int jumlah;
    int harga;
};

Item stok[MAKS_STOK];
int banyakItem = 0;

string kecil(string teks) {
    int panjang = teks.length();
    for (int i = 0; i < panjang; i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks[i] += SELISIH_HURUF;
        }
    }
    return teks;
}

int cariItem(string namaCari) {
    for (int i = 0; i < banyakItem; i++) {
        if (kecil(stok[i].nama) == kecil(namaCari)) {
            return i;
        }
    }
    return -1;
}

bool itemDitemukan(int indexItem) {
    if (indexItem != -1) {
        return true;
    }
    cout << "Barang tidak ditemukan.\n\n";
    return false;
}

bool namaValid(string namaItem) {
    int posisiKoma = namaItem.find(',');
    if (namaItem == "" || posisiKoma != -1) {
        cout << "Nama tidak boleh kosong dan tidak boleh memakai koma.\n\n";
        return false;
    }
    return true;
}

bool barisStokValid(string baris) {
    int koma1 = baris.find(',');
    int koma2 = baris.find(',', koma1 + 1);
    return koma1 != -1 && koma2 != -1;
}

Item bacaBarisStok(string baris) {
    int koma1 = baris.find(',');
    int koma2 = baris.find(',', koma1 + 1);

    Item item;
    item.nama = baris.substr(0, koma1);
    item.jumlah = stoi(baris.substr(koma1 + 1, koma2 - koma1 - 1));
    item.harga = stoi(baris.substr(koma2 + 1));
    return item;
}

void bacaStok() {
    banyakItem = 0;
    ifstream file(FILE_STOK);
    string baris;

    while (getline(file, baris) && banyakItem < MAKS_STOK) {
        if (!barisStokValid(baris)) {
            continue;
        }
        stok[banyakItem] = bacaBarisStok(baris);
        banyakItem++;
    }
    file.close();
}

void simpanStok() {
    ofstream file(FILE_STOK);
    for (int i = 0; i < banyakItem; i++) {
        file << stok[i].nama << "," << stok[i].jumlah << "," << stok[i].harga << "\n";
    }
    file.close();
}

void tampilStok() {
    if (banyakItem == 0) {
        cout << "Stok masih kosong.\n\n";
        return;
    }
    for (int i = 0; i < banyakItem; i++) {
        cout << i + 1 << ". " << stok[i].nama
             << ", Jumlah: " << stok[i].jumlah
             << ", Harga: Rp" << stok[i].harga << "\n";
    }
    cout << "\n";
}

bool tambahItemBaru(string namaItem, int jumlahItem) {
    if (banyakItem >= MAKS_STOK) {
        cout << "Stok penuh, tidak bisa menambah barang baru.\n\n";
        return false;
    }

    int hargaItem = inputAngka("Masukkan harga (Rp) : ");
    if (!angkaPositif(hargaItem, "Harga")) {
        return false;
    }

    stok[banyakItem].nama = namaItem;
    stok[banyakItem].jumlah = jumlahItem;
    stok[banyakItem].harga = hargaItem;
    banyakItem++;
    cout << "Barang baru ditambahkan!\n\n";
    return true;
}

void hapusItemDiIndex(int indexItem) {
    for (int i = indexItem; i < banyakItem - 1; i++) {
        stok[i] = stok[i + 1];
    }
    banyakItem--;
}

void tampilkanDaftarStok(string judul) {
    cetakJudul(judul);
    bacaStok();
    tampilStok();
    tungguKeluar();
}

void lihatStok() {
    tampilkanDaftarStok("Stok Barang");
}

void tambahStok() {
    bacaStok();
    tampilStok();

    string namaItem = inputTeks("Masukkan nama barang : ");
    if (!namaValid(namaItem)) {
        return;
    }

    int jumlahTambah = inputAngka("Masukkan jumlah : ");
    if (!angkaPositif(jumlahTambah, "Jumlah")) {
        return;
    }

    int indexItem = cariItem(namaItem);
    if (indexItem != -1) {
        stok[indexItem].jumlah += jumlahTambah;
        cout << "Barang sudah ada, stok ditambah.\n\n";
        simpanStok();
    } else if (tambahItemBaru(namaItem, jumlahTambah)) {
        simpanStok();
    }
}

void ubahHarga() {
    bacaStok();
    tampilStok();

    string namaItem = inputTeks("Masukkan nama barang yang ingin diubah harganya : ");
    int indexItem = cariItem(namaItem);
    if (!itemDitemukan(indexItem)) {
        return;
    }

    cout << "Harga sekarang Rp" << stok[indexItem].harga << "\n";
    int hargaBaru = inputAngka("Masukkan harga baru (Rp) : ");
    if (!angkaPositif(hargaBaru, "Harga")) {
        return;
    }

    stok[indexItem].harga = hargaBaru;
    simpanStok();
    cout << "Harga berhasil diubah!\n\n";
}

void hapusStok() {
    bacaStok();
    tampilStok();

    string namaItem = inputTeks("Masukkan nama barang yang ingin dihapus : ");
    int indexItem = cariItem(namaItem);
    if (!itemDitemukan(indexItem)) {
        return;
    }

    hapusItemDiIndex(indexItem);
    simpanStok();
    cout << "Barang berhasil dihapus!\n\n";
}
