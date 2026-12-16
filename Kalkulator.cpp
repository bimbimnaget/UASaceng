#include "Kalkulator.h"
#include <iomanip>
#include <sstream>

std::string Kalkulator::nama() const { return "kalkulator"; }

std::string Kalkulator::deskripsi() const {
    return "WAJIB dipakai untuk SEMUA hitungan angka (tambah, kurang, kali, bagi). Jangan ngitung sendiri. args: op (tambah/kurang/kali/bagi), a, b.";
}

std::string Kalkulator::execute(const nlohmann::json& args) {
    if (!args.contains("op") || !args.contains("a") || !args.contains("b"))
        return "Error: butuh field op, a, b";
    if (!args["a"].is_number() || !args["b"].is_number())
        return "Error: a dan b harus angka";

    std::string op = args["op"].get<std::string>();
    double a = args["a"].get<double>();
    double b = args["b"].get<double>();
    double hasil;

    if (op == "tambah")      hasil = a + b;
    else if (op == "kurang") hasil = a - b;
    else if (op == "kali")   hasil = a * b;
    else if (op == "bagi") {
        if (b == 0) return "Error: nggak bisa bagi nol, bud";
        hasil = a / b;
    } else return "Error: op nggak dikenal: " + op;

    std::ostringstream out;
    // Default ostringstream cuma 6 digit (18506784 jadi "1.85068e+07"). 12 digit cukup & nggak ada noise 0.1+0.2.
    out << std::setprecision(12) << hasil;
    return out.str();
}

nlohmann::json Kalkulator::skema() const {
    return {
        {"type", "object"},
        {"properties", {
            {"op", {{"type", "string"}, {"enum", {"tambah", "kurang", "kali", "bagi"}},
                    {"description", "Operasi hitung"}}},
            {"a", {{"type", "number"}, {"description", "Angka pertama"}}},
            {"b", {{"type", "number"}, {"description", "Angka kedua"}}}
        }},
        {"required", {"op", "a", "b"}}
    };
}
