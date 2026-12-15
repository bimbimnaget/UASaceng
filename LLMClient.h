#pragma once
#include <string>
#include <nlohmann/json.hpp>

// LLMClient: ngomong ke Gemini API lewat HTTP (libcurl) + JSON (nlohmann).
// API key dibaca dari environment variable GEMINI_API_KEY (JANGAN di-hardcode!).
// Model bisa diganti lewat env GEMINI_MODEL.
class LLMClient {
public:
    LLMClient();                                   // baca env var
    bool siap() const { return !apiKey_.empty(); } // false = mode offline
    const std::string& model() const { return model_; }

    // Kirim percakapan + daftar tool. Balikin JSON "content" dari model
    // ({"role":"model","parts":[...]}). Lempar std::runtime_error kalau gagal.
    nlohmann::json generate(const std::string& systemPrompt,
                            const nlohmann::json& contents,
                            const nlohmann::json& tools) const;
private:
    std::string apiKey_;
    std::string model_;
};
