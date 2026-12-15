#pragma once
#include "Tool.h"
#include <vector>

// Args JSON: {"aksi":"tambah|hapus|selesai|daftar", "teks":"...", "id":<angka>}
//  tambah  -> butuh "teks"
//  hapus   -> butuh "id"
//  selesai -> butuh "id"
//  daftar  -> nggak butuh apa-apa
class TodoList : public Tool {
public:
    std::string nama() const override;
    std::string deskripsi() const override;
    std::string execute(const nlohmann::json& args) override;
    nlohmann::json skema() const override;

private:
    struct Item { int id; std::string teks; bool selesai; };
    std::vector<Item> items_;
    int nextId_ = 1;

    std::string daftar() const;
};
