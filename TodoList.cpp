#include "TodoList.h"
#include <algorithm>
#include <sstream>

std::string TodoList::nama() const { return "todolist"; }

std::string TodoList::deskripsi() const {
    return "Kelola daftar tugas. args: aksi (tambah/hapus/selesai/daftar), teks (buat tambah), id (buat hapus/selesai).";
}

std::string TodoList::daftar() const {
    if (items_.empty()) return "(todo list kosong)";
    std::ostringstream out;
    for (const auto& it : items_)
        out << it.id << ". [" << (it.selesai ? "x" : " ") << "] " << it.teks << "\n";
    return out.str();
}

std::string TodoList::execute(const nlohmann::json& args) {
    if (!args.contains("aksi") || !args["aksi"].is_string())
        return "Error: butuh field aksi (string)";
    std::string aksi = args["aksi"].get<std::string>();

    if (aksi == "daftar") return daftar();

    if (aksi == "tambah") {
        if (!args.contains("teks") || !args["teks"].is_string())
            return "Error: aksi tambah butuh field teks (string)";
        items_.push_back({nextId_, args["teks"].get<std::string>(), false});
        return "Ditambah #" + std::to_string(nextId_++);
    }

    if (aksi == "hapus" || aksi == "selesai") {
        if (!args.contains("id") || !args["id"].is_number_integer())
            return "Error: aksi " + aksi + " butuh field id (angka bulat)";
        int id = args["id"].get<int>();
        auto it = std::find_if(items_.begin(), items_.end(),
                               [id](const Item& i) { return i.id == id; });
        if (it == items_.end()) return "Error: id " + std::to_string(id) + " nggak ketemu";
        if (aksi == "hapus") { items_.erase(it); return "Dihapus #" + std::to_string(id); }
        it->selesai = true;
        return "Selesai #" + std::to_string(id);
    }

    return "Error: aksi nggak dikenal: " + aksi;
}

nlohmann::json TodoList::skema() const {
    return {
        {"type", "object"},
        {"properties", {
            {"aksi", {{"type", "string"}, {"enum", {"tambah", "hapus", "selesai", "daftar"}},
                      {"description", "Apa yang mau dilakukan di todo list"}}},
            {"teks", {{"type", "string"}, {"description", "Isi tugas (cuma buat aksi tambah)"}}},
            {"id", {{"type", "integer"}, {"description", "Nomor tugas (buat hapus/selesai)"}}}
        }},
        {"required", {"aksi"}}
    };
}
