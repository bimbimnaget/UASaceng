#include "Kalkulator.h"
#include <sstream>

std::string Kalkulator::nama() const { return "kalkulator"; }

std::string Kalkulator::deskripsi() const {
    return "Hitung dua angka. args: op (tambah/kurang/kali/bagi), a, b.";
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
    out << hasil;
    return out.str();
}
