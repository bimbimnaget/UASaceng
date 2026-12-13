#include "ChatUI.h"
#include <iostream>
#include <sstream>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

namespace {
const char* HIJAU = "\x1b[32m";
const char* ABU   = "\x1b[36m";
const char* RESET = "\x1b[0m";

// Bungkus teks per kata supaya tiap baris <= maks karakter.
std::vector<std::string> bungkus(const std::string& teks, size_t maks) {
    std::vector<std::string> baris;
    std::istringstream per_baris(teks);
    std::string line;
    while (std::getline(per_baris, line)) {
        std::istringstream kata(line);
        std::string w, cur;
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

void ChatUI::kiri(const std::string& teks) const {
    std::cout << ABU << "Jarmbud" << RESET << "\n";
    for (const auto& b : bungkus(teks, lebar_ * 2 / 3))
        std::cout << "  " << b << "\n";
    std::cout << "\n";
}

void ChatUI::kanan(const std::string& teks) const {
    std::cout << std::string(lebar_ - 4, ' ') << HIJAU << "Aceng" << RESET << "\n";
    for (const auto& b : bungkus(teks, lebar_ * 2 / 3)) {
        int pad = lebar_ - static_cast<int>(b.size());
        std::cout << std::string(pad > 0 ? pad : 0, ' ') << b << "\n";
    }
    std::cout << "\n";
}

bool ChatUI::bacaInput(std::string& out) const {
    std::cout << "> " << std::flush;
    if (!std::getline(std::cin, out)) return false;
    // Hapus baris input mentah (1 baris ke atas) biar diganti versi rata kanan
    std::cout << "\x1b[1A\x1b[2K\r";
    return true;
}
