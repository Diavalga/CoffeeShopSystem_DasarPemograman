#pragma once
#include <iostream>
#include <fstream>
#include "../command.cpp"
using namespace std;

const string FILE_RIWAYAT = "data/history.txt";

bool barisRiwayatValid(string baris) {
    int koma1 = baris.find(',');
    int koma2 = baris.find(',', koma1 + 1);
    return koma1 != -1 && koma2 != -1;
}

void tampilRiwayat() {
    ifstream file(FILE_RIWAYAT);
    string baris;
    int nomor = 0;

    while (getline(file, baris)) {
        if (!barisRiwayatValid(baris)) {
            continue;
        }
        int koma1 = baris.find(',');
        int koma2 = baris.find(',', koma1 + 1);

        nomor++;
        cout << nomor << ". " << baris.substr(0, koma1) << "\n";
        cout << "   " << baris.substr(koma2 + 1) << "\n";
        cout << "   Total: Rp" << baris.substr(koma1 + 1, koma2 - koma1 - 1) << "\n\n";
    }
    file.close();

    if (nomor == 0) {
        cout << "Belum ada riwayat pembelian.\n\n";
    }
}

void lihatRiwayat() {
    cetakJudul("Riwayat Pembelian");
    tampilRiwayat();
    tungguKeluar();
}
