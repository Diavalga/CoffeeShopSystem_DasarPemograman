#pragma once
#include <iostream>
#include <string>
using namespace std;

const int MAKS_DIGIT = 9;

string inputTeks(string pertanyaan) {
    string teks;
    cout << pertanyaan;
    getline(cin, teks);
    return teks;
}

bool apakahAngka(string teks) {
    int panjang = teks.length();
    if (panjang == 0 || panjang > MAKS_DIGIT) {
        return false;
    }
    for (int i = 0; i < panjang; i++) {
        if (teks[i] < '0' || teks[i] > '9') {
            return false;
        }
    }
    return true;
}

int inputAngka(string pertanyaan) {
    string teks = inputTeks(pertanyaan);
    while (!apakahAngka(teks)) {
        cout << "Harus berupa angka.\n";
        teks = inputTeks(pertanyaan);
    }
    return stoi(teks);
}

bool angkaPositif(int angka, string namaAngka) {
    if (angka > 0) {
        return true;
    }
    cout << namaAngka << " harus lebih dari 0.\n\n";
    return false;
}

void cetakGaris(int panjang) {
    for (int i = 0; i < panjang; i++) {
        cout << "=";
    }
    cout << "\n";
}

void cetakJudul(string judul) {
    cout << "[ " << judul << " ]\n";
    cetakGaris(judul.length() + 4);
    cout << "\n";
}

void tungguKeluar() {
    string jawaban = inputTeks("[0.Keluar] : ");
    while (jawaban != "0") {
        jawaban = inputTeks("[0.Keluar] : ");
    }
    cout << "\n";
}
