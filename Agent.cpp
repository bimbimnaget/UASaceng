#include "Agent.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace {
string kecil(string s) {
    transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return tolower(c); });
    return s;
}
bool ada(const string& s, const string& k) { return s.find(k) != string::npos; }
}

Agent::Agent() {
    const char* off = getenv("JARMBUD_OFFLINE");
    if (off && *off == '1') llmAktif_ = false;
}

void Agent::tambahTool(unique_ptr<Tool> t) { tools_.push_back(move(t)); }

Tool* Agent::cari(const string& nama) const {
    for (const auto& t : tools_) if (t->nama() == nama) return t.get();
    return nullptr;
}

string Agent::bantuan() const {
    string s = "Tool yang gw punya:\n";
    for (const auto& t : tools_) s += "- " + t->nama() + ": " + t->deskripsi() + "\n";
    s += "Contoh: \"hitung 2 tambah 3\", \"todo tambah kerjain UAS\", \"todo daftar\", \"todo selesai 1\", \"keluar\"";
    return s;
}

string Agent::pakaiKalkulator(const string& input) {
    Tool* t = cari("kalkulator");
    if (!t) return "Tool kalkulator belum ada.";
    // Ambil dua angka dan satu operasi dari kalimat
    string op;
    if (ada(input, "tambah") || ada(input, "+")) op = "tambah";
    else if (ada(input, "kurang") || ada(input, "-")) op = "kurang";
    else if (ada(input, "kali") || ada(input, "*")) op = "kali";
    else if (ada(input, "bagi") || ada(input, "/")) op = "bagi";
    if (op.empty()) return "Mau operasi apa? (tambah/kurang/kali/bagi)";

    vector<double> angka;
    istringstream ss(input);
    string w;
    while (ss >> w) {
        try {
            size_t pos;
            double d = stod(w, &pos);
            if (pos == w.size()) angka.push_back(d);
        } catch (...) {}
    }
    if (angka.size() < 2) return "Butuh 2 angka, contoh: hitung 2 tambah 3";
    nlohmann::json args = {{"op", op}, {"a", angka[0]}, {"b", angka[1]}};
    return "[kalkulator] " + t->execute(args);
}

string Agent::pakaiTodo(const string& input) {
    Tool* t = cari("todolist");
    if (!t) return "Tool todolist belum ada.";
    istringstream ss(input);
    string kata, aksi;
    ss >> kata >> aksi;                 // "todo" lalu aksi
    string sisa;
    getline(ss, sisa);
    if (!sisa.empty() && sisa[0] == ' ') sisa.erase(0, 1);

    nlohmann::json args;
    if (aksi == "tambah") args = {{"aksi", "tambah"}, {"teks", sisa}};
    else if (aksi == "daftar") args = {{"aksi", "daftar"}};
    else if (aksi == "hapus" || aksi == "selesai") {
        try { args = {{"aksi", aksi}, {"id", stoi(sisa)}}; }
        catch (...) { return "Butuh nomor id, contoh: todo " + aksi + " 1"; }
    } else return "Todo bisa: tambah, hapus, selesai, daftar";
    string hasil = t->execute(args);
    while (!hasil.empty() && hasil.back() == '\n') hasil.pop_back();   // buang enter di ujung
    // Daftar banyak baris: judul di baris sendiri, biar item rata semua
    if (hasil.find('\n') != string::npos) return "[todolist]\n" + hasil;
    return "[todolist] " + hasil;
}

string Agent::jawabKeyword(const string& input) {
    string in = kecil(input);
    if (in.empty()) return "Ketik sesuatu dong, atau \"bantuan\".";
    if (ada(in, "bantuan") || ada(in, "help")) return bantuan();
    if (in.rfind("todo", 0) == 0) return pakaiTodo(in == kecil(input) ? input : in);
    if (ada(in, "hitung") || ada(in, "berapa")) return pakaiKalkulator(in);
    return "Gw belum ngerti. Ketik \"bantuan\" buat liat yang bisa gw lakuin.";
}

// ---------- Mode LLM (Ollama, lokal) ----------

nlohmann::json Agent::daftarTool() const {
    nlohmann::json arr = nlohmann::json::array();
    for (const auto& t : tools_)
        arr.push_back({{"type", "function"},
                       {"function", {{"name", t->nama()},
                                     {"description", t->deskripsi()},
                                     {"parameters", t->skema()}}}});
    return arr;
}

string Agent::jawabLLM(const string& input) {
    const string sistem =
        "Kamu Jarmbud, asisten santai berbahasa Indonesia gaul buat mahasiswa Teknik Elektro. "
        "Jawab singkat. Kalau user minta hitungan atau ngatur todo, WAJIB pakai tool yang tersedia, "
        "jangan ngitung sendiri. Setelah dapet hasil tool, jelasin ke user dengan bahasa santai.";

    const size_t panjangAwal = riwayat_.size();   // buat rollback kalau gagal di tengah jalan
    riwayat_.push_back({{"role", "user"}, {"content", input}});
    try {
        const nlohmann::json tools = daftarTool();
        for (int putaran = 0; putaran < 5; ++putaran) {      // batas biar nggak muter selamanya
            nlohmann::json msg = llm_.generate(sistem, riwayat_, tools);
            riwayat_.push_back(msg);

            if (!msg.contains("tool_calls") || msg["tool_calls"].empty())
                return msg.value("content", "(model diem aja)");   // selesai

            for (const auto& tc : msg["tool_calls"]) {              // jalanin tiap tool yang diminta
                const auto& fn = tc["function"];
                string nama = fn.value("name", "");
                nlohmann::json args = fn.value("arguments", nlohmann::json::object());
                if (args.is_string()) args = nlohmann::json::parse(args.get<string>(), nullptr, false);
                if (!args.is_object()) args = nlohmann::json::object();
                Tool* t = cari(nama);
                string out = t ? t->execute(args) : "Error: tool nggak ada: " + nama;
                riwayat_.push_back({{"role", "tool"}, {"tool_name", nama}, {"content", out}});
            }
        }
        throw runtime_error("kebanyakan putaran tool");
    } catch (...) {
        while (riwayat_.size() > panjangAwal) riwayat_.erase(riwayat_.size() - 1);
        throw;
    }
}

string Agent::jawab(const string& input) {
    if (input.empty()) return "Ketik sesuatu dong, atau \"bantuan\".";
    if (!llmAktif_) return jawabKeyword(input);
    try {
        return jawabLLM(input);
    } catch (const exception& e) {
        return string("[fallback keyword: ") + e.what() + "]\n" + jawabKeyword(input);
    }
}
