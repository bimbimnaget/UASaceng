// windows.h harus di-include PALING ATAS, sebelum "using namespace std;" (kalau nggak, "byte" jadi ambigu)
#ifdef _WIN32
#include <windows.h>
#endif
#include "ChatUI.h"
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

namespace {
const char* HIJAU = "\x1b[32m";
const char* ABU   = "\x1b[36m";
const char* RESET = "\x1b[0m";

// Bungkus teks per kata supaya tiap baris <= maks karakter.
vector<string> bungkus(const string& teks, size_t maks) {
    vector<string> baris;
    istringstream per_baris(teks);
    string line;
    while (getline(per_baris, line)) {
        istringstream kata(line);
        string w, cur;
        while (kata >> w) {
            if (!cur.empty() && cur.size() + 1 + w.size() > maks) {
                baris.push_back(cur);
                cur.clear();
            }
            cur += (cur.empty() ? "" : " ") + w;
        }
        baris.push_back(cur);
    }
    if (baris.empty()) baris.push_back("");
    return baris;
}
}

ChatUI::ChatUI(int lebar) : lebar_(lebar) {
#ifdef _WIN32
    // Aktifkan warna ANSI di console Windows
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004);
    SetConsoleOutputCP(65001);
#endif

}

void ChatUI::kiri(const string& teks) const {
    cout << ABU << "Jarmbud" << RESET << "\n";
    for (const auto& b : bungkus(teks, lebar_ * 2 / 3))
        cout << "  " << b << "\n";
    cout << "\n";
}

void ChatUI::kanan(const string& teks) const {
    cout << string(lebar_ - 4, ' ') << HIJAU << "Aceng" << RESET << "\n";
    for (const auto& b : bungkus(teks, lebar_ * 2 / 3)) {
        int pad = lebar_ - static_cast<int>(b.size());
        cout << string(pad > 0 ? pad : 0, ' ') << b << "\n";
    }
    cout << "\n";
}

bool ChatUI::bacaInput(string& out) const {
    cout << "> " << flush;
    if (!getline(cin, out)) return false;
    // Hapus baris input mentah (1 baris ke atas) biar diganti versi rata kanan
    cout << "\x1b[1A\x1b[2K\r";
    return true;
}
