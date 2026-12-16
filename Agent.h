#pragma once
#include <memory>
#include <string>
#include <vector>
#include "LLMClient.h"
#include "Tool.h"

// Agent: nerima ucapan user, lalu
//  - tanya LLM lokal (Ollama). LLM boleh manggil Tool, hasilnya dikirim balik (agent loop).
//  - kalau Ollama mati / model belum ada / error: fallback ke keyword matching.
class Agent {
public:
    Agent();
    void tambahTool(std::unique_ptr<Tool> t);
    std::string jawab(const std::string& input);
    std::string bantuan() const;
    bool modeLLM() const { return llmAktif_; }
    std::string namaModel() const { return llm_.model(); }
private:
    std::vector<std::unique_ptr<Tool>> tools_;
    LLMClient llm_;
    bool llmAktif_ = true;   // set false lewat env JARMBUD_OFFLINE=1
    nlohmann::json riwayat_ = nlohmann::json::array();   // memori percakapan (format Ollama)

    Tool* cari(const std::string& nama) const;
    nlohmann::json daftarTool() const;
    std::string jawabLLM(const std::string& input);      // lempar exception kalau gagal
    std::string jawabKeyword(const std::string& input);  // router lama (offline)
    std::string pakaiKalkulator(const std::string& input);
    std::string pakaiTodo(const std::string& input);
};
