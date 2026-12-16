#pragma once
#include "Tool.h"

using namespace std;

// Args JSON: {"op":"tambah|kurang|kali|bagi", "a":<angka>, "b":<angka>}
class Kalkulator : public Tool {
public:
    string nama() const override;
    string deskripsi() const override;
    string execute(const nlohmann::json& args) override;
    nlohmann::json skema() const override;
};
