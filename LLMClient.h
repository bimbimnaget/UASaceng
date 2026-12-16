#pragma once
#include <string>
#include <nlohmann/json.hpp>

// LLMClient: ngomong ke Ollama (LLM lokal di laptop sendiri) lewat HTTP (libcurl) + JSON (nlohmann).
// Nggak butuh API key & nggak butuh internet. Ollama harus lagi jalan di localhost:11434.
// Setting lewat environment variable (opsional):
//   OLLAMA_MODEL (default "qwen2.5:7b"), OLLAMA_HOST (default "http://localhost:11434")
class LLMClient {
public:
    LLMClient();
    const std::string& model() const { return model_; }

    // Kirim percakapan + daftar tool. Balikin JSON "message" dari model
    // ({"role":"assistant","content":"...","tool_calls":[...]}).
    // Lempar std::runtime_error kalau gagal (Ollama mati, model belum di-pull, dll).
    nlohmann::json generate(const std::string& systemPrompt,
                            const nlohmann::json& messages,
                            const nlohmann::json& tools) const;
private:
    std::string host_;
    std::string model_;
};
