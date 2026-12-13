#include <iostream>
#include <memory>
#include <vector>
#include "Kalkulator.h"
#include "TodoList.h"

int main() {
    // Semua tool dipegang lewat pointer ke base class -> polymorphism
    std::vector<std::unique_ptr<Tool>> tools;
    tools.push_back(std::make_unique<Kalkulator>());
    tools.push_back(std::make_unique<TodoList>());

    for (auto& t : tools)
        std::cout << t->nama() << ": " << t->deskripsi() << "\n";
    std::cout << "\n";

    auto tes = [&](size_t idx, const char* s) {
        std::cout << tools[idx]->nama() << " " << s << " => "
                  << tools[idx]->execute(nlohmann::json::parse(s)) << "\n";
    };

    // Kalkulator
    tes(0, R"({"op":"tambah","a":2,"b":3})");
    tes(0, R"({"op":"bagi","a":1,"b":0})");
    tes(0, R"({"op":"tambah","a":"x","b":2})");

    // TodoList
    tes(1, R"({"aksi":"tambah","teks":"Kerjain UAS C++"})");
    tes(1, R"({"aksi":"tambah","teks":"Tugas Bu Nana"})");
    tes(1, R"({"aksi":"selesai","id":1})");
    tes(1, R"({"aksi":"daftar"})");
    tes(1, R"({"aksi":"hapus","id":99})");
    tes(1, R"({"aksi":"loncat"})");
}
