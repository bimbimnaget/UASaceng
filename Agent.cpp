#include "Agent.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>

namespace {
std::string kecil(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}
bool ada(const std::string& s, const std::string& k) { return s.find(k) != std::string::npos; }
}

void Agent::tambahTool(std::unique_ptr<Tool> t) { tools_.push_back(std::move(t)); }

Tool* Agent::cari(const std::string& nama) const {
    for (const auto& t : tools_) if (t->nama() == nama) return t.get();
    return nullptr;
}

std::string Agent::bantuan() const {
    std::string s = "Tool yang gw punya:\n";
    for (const auto& t : tools_) s += "- " + t->nama() + ": " + t->deskripsi() + "\n";
    s += "Contoh: \"hitung 2 tambah 3\", \"todo tambah kerjain UAS\", \"todo daftar\", \"todo selesai 1\", \"keluar\"";
    return s;
}

std::string Agent::pakaiKalkulator(const std::string& input) {
    Tool* t = cari("kalkulator");
    if (!t) return "Tool kalkulator belum ada.";
    // Ambil dua angka dan satu operasi dari kalimat
    std::string op;
    if (ada(input, "tambah") || ada(input, "+")) op = "tambah";
    else if (ada(input, "kurang") || ada(input, "-")) op = "kurang";
    else if (ada(input, "kali") || ada(input, "*")) op = "kali";
    else if (ada(input, "bagi") || ada(input, "/")) op = "bagi";
    if (op.empty()) return "Mau operasi apa? (tambah/kurang/kali/bagi)";

    std::vector<double> angka;
    std::istringstream ss(input);
    std::string w;
    while (ss >> w) {
        try {
            size_t pos;
            double d = std::stod(w, &pos);
            if (pos == w.size()) angka.push_back(d);
        } catch (...) {}
    }
    if (angka.size() < 2) return "Butuh 2 angka, contoh: hitung 2 tambah 3";
    nlohmann::json args = {{"op", op}, {"a", angka[0]}, {"b", angka[1]}};
    return "[kalkulator] " + t->execute(args);
}

std::string Agent::pakaiTodo(const std::string& input) {
    Tool* t = cari("todolist");
    if (!t) return "Tool todolist belum ada.";
    std::istringstream ss(input);
    std::string kata, aksi;
    ss >> kata >> aksi;                 // "todo" lalu aksi
    std::string sisa;
    std::getline(ss, sisa);
    if (!sisa.empty() && sisa[0] == ' ') sisa.erase(0, 1);

    nlohmann::json args;
    if (aksi == "tambah") args = {{"aksi", "tambah"}, {"teks", sisa}};
    else if (aksi == "daftar") args = {{"aksi", "daftar"}};
    else if (aksi == "hapus" || aksi == "selesai") {
        try { args = {{"aksi", aksi}, {"id", std::stoi(sisa)}}; }
        catch (...) { return "Butuh nomor id, contoh: todo " + aksi + " 1"; }
    } else return "Todo bisa: tambah, hapus, selesai, daftar";
    std::string hasil = t->execute(args);
    while (!hasil.empty() && hasil.back() == '\n') hasil.pop_back();   // buang enter di ujung
    // Daftar banyak baris: judul di baris sendiri, biar item rata semua
    if (hasil.find('\n') != std::string::npos) return "[todolist]\n" + hasil;
    return "[todolist] " + hasil;
}

std::string Agent::jawabKeyword(const std::string& input) {
    std::string in = kecil(input);
    if (in.empty()) return "Ketik sesuatu dong, atau \"bantuan\".";
    if (ada(in, "bantuan") || ada(in, "help")) return bantuan();
    if (in.rfind("todo", 0) == 0) return pakaiTodo(in == kecil(input) ? input : in);
    if (ada(in, "hitung") || ada(in, "berapa")) return pakaiKalkulator(in);
    return "Gw belum ngerti. Ketik \"bantuan\" buat liat yang bisa gw lakuin.";
}

// ---------- Mode LLM (Gemini) ----------

nlohmann::json Agent::daftarTool() const {
    nlohmann::json arr = nlohmann::json::array();
    for (const auto& t : tools_)
        arr.push_back({{"name", t->nama()}, {"description", t->deskripsi()}, {"parameters", t->skema()}});
    return arr;
}

std::string Agent::jawabLLM(const std::string& input) {
    const std::string sistem =
        "Kamu Jarmbud, asisten santai berbahasa Indonesia gaul buat mahasiswa Teknik Elektro. "
        "Jawab singkat. Kalau user minta hitungan atau ngatur todo, WAJIB pakai tool yang tersedia, "
        "jangan ngitung sendiri. Setelah dapet hasil tool, jelasin ke user dengan bahasa santai.";

    const size_t panjangAwal = riwayat_.size();   // buat rollback kalau gagal di tengah jalan
    riwayat_.push_back({{"role", "user"}, {"parts", {{{"text", input}}}}});
    try {
        const nlohmann::json tools = daftarTool();
        for (int putaran = 0; putaran < 5; ++putaran) {      // batas biar nggak muter selamanya
            nlohmann::json content = llm_.generate(sistem, riwayat_, tools);
            riwayat_.push_back(content);                     // simpan utuh (termasuk thoughtSignature)

            nlohmann::json hasilTool = nlohmann::json::array();
            std::string teks;
            for (const auto& part : content.value("parts", nlohmann::json::array())) {
                if (part.contains("functionCall")) {
                    const auto& fc = part["functionCall"];
                    std::string nama = fc.value("name", "");
                    Tool* t = cari(nama);
                    std::string out = t ? t->execute(fc.value("args", nlohmann::json::object()))
                                        : "Error: tool nggak ada: " + nama;
                    hasilTool.push_back({{"functionResponse",
                        {{"name", nama}, {"response", {{"result", out}}}}}});
                } else if (part.contains("text") && !part.value("thought", false)) {
                    teks += part["text"].get<std::string>();
                }
            }
            if (hasilTool.empty()) return teks.empty() ? "(model diem aja)" : teks;   // selesai
            riwayat_.push_back({{"role", "user"}, {"parts", hasilTool}});               // kirim hasil tool balik
        }
        throw std::runtime_error("kebanyakan putaran tool");
    } catch (...) {
        while (riwayat_.size() > panjangAwal) riwayat_.erase(riwayat_.size() - 1);
        throw;
    }
}

std::string Agent::jawab(const std::string& input) {
    if (input.empty()) return "Ketik sesuatu dong, atau \"bantuan\".";
    if (!llm_.siap()) return jawabKeyword(input);
    try {
        return jawabLLM(input);
    } catch (const std::exception& e) {
        return std::string("[offline mode: ") + e.what() + "]\n" + jawabKeyword(input);
    }
}
