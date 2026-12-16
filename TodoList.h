#pragma once
#include "Tool.h"
#include <vector>

using namespace std;

// Args JSON: {"aksi":"tambah|hapus|selesai|daftar", "teks":"...", "id":<angka>}
//  tambah  -> butuh "teks"
//  hapus   -> butuh "id"
//  selesai -> butuh "id"
//  daftar  -> nggak butuh apa-apa
class TodoList : public Tool {
public:
    string nama() const override;
    string deskripsi() const override;
    string execute(const nlohmann::json& args) override;
    nlohmann::json skema() const override;

private:
    struct Item { int id; string teks; bool selesai; };
    vector<Item> items_;
    int nextId_ = 1;

    string daftar() const;
};
