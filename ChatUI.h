#pragma once
#include <string>

using namespace std;

// Tampilan chat simpel di terminal: user di kanan, agent di kiri.
class ChatUI {
public:
    explicit ChatUI(int lebar = 70);
    void kiri(const string& teks) const;    // pesan agent (rata kiri)
    void kanan(const string& teks) const;   // pesan user (rata kanan)
    bool bacaInput(string& out) const;      // baca 1 baris dari user
private:
    int lebar_;
};
