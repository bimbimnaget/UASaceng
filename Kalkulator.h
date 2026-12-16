#pragma once
#include "Tool.h"

// Args JSON: {"op":"tambah|kurang|kali|bagi", "a":<angka>, "b":<angka>}
class Kalkulator : public Tool {
public:
    std::string nama() const override;
    std::string deskripsi() const override;
    std::string execute(const nlohmann::json& args) override;
    nlohmann::json skema() const override;
};
