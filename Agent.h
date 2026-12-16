#pragma once
#include <memory>
#include <string>
#include <vector>
#include "LLMClient.h"
#include "Tool.h"

using namespace std;

// Agent: nerima ucapan user, lalu
//  - tanya LLM lokal (Ollama). LLM boleh manggil Tool, hasilnya dikirim balik (agent loop).
//  - kalau Ollama mati / model belum ada / error: fallback ke keyword matching.
class Agent {
public:
    Agent();
    void tambahTool(unique_ptr<Tool> t);
    string jawab(const string& input);
    string bantuan() const;
    bool modeLLM() const { return llmAktif_; }
    string namaModel() const { return llm_.model(); }
private:
    vector<unique_ptr<Tool>> tools_;
    LLMClient llm_;
    bool llmAktif_ = true;   // set false lewat env JARMBUD_OFFLINE=1
    nlohmann::json riwayat_ = nlohmann::json::array();   // memori percakapan (format Ollama)

    Tool* cari(const string& nama) const;
    nlohmann::json daftarTool() const;
    string jawabLLM(const string& input);      // lempar exception kalau gagal
    string jawabKeyword(const string& input);  // router lama (offline)
    string pakaiKalkulator(const string& input);
    string pakaiTodo(const string& input);
};
