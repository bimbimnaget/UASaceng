#include "LLMClient.h"
#include <curl/curl.h>
#include <cstdlib>
#include <stdexcept>

namespace {
// Callback libcurl: dipanggil tiap ada potongan data balasan, kita tempel ke string.
size_t tampung(char* ptr, size_t size, size_t nmemb, void* userdata) {
    static_cast<std::string*>(userdata)->append(ptr, size * nmemb);
    return size * nmemb;
}
std::string env(const char* nama, const char* bawaan) {
    const char* v = std::getenv(nama);
    return (v && *v) ? v : bawaan;
}
}

LLMClient::LLMClient()
    : host_(env("OLLAMA_HOST", "http://localhost:11434")),
      model_(env("OLLAMA_MODEL", "qwen2.5:7b")) {}

nlohmann::json LLMClient::generate(const std::string& systemPrompt,
                                   const nlohmann::json& messages,
                                   const nlohmann::json& tools) const {
    nlohmann::json pesan = nlohmann::json::array();
    pesan.push_back({{"role", "system"}, {"content", systemPrompt}});
    for (const auto& m : messages) pesan.push_back(m);

    nlohmann::json body = {{"model", model_}, {"messages", pesan}, {"stream", false},
                           {"options", {{"temperature", 0}}}};   // 0 = jawaban stabil, tool call lebih konsisten
    if (!tools.empty()) body["tools"] = tools;

    const std::string url = host_ + "/api/chat";
    const std::string payload = body.dump();
    std::string respon;

    CURL* curl = curl_easy_init();
    if (!curl) throw std::runtime_error("curl gagal init");
    curl_slist* header = curl_slist_append(nullptr, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tampung);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &respon);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 120L);   // model lokal bisa lambat pas load pertama

    CURLcode rc = curl_easy_perform(curl);
    long kode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &kode);
    curl_slist_free_all(header);
    curl_easy_cleanup(curl);

    if (rc != CURLE_OK)
        throw std::runtime_error(std::string("Ollama nggak nyambung (udah jalan?): ") + curl_easy_strerror(rc));

    auto j = nlohmann::json::parse(respon, nullptr, false);
    if (j.is_discarded()) throw std::runtime_error("balasan bukan JSON (HTTP " + std::to_string(kode) + ")");
    if (kode != 200) {
        std::string pesanErr = j.value("error", respon);
        throw std::runtime_error("Ollama error " + std::to_string(kode) + ": " + pesanErr);
    }
    if (!j.contains("message")) throw std::runtime_error("balasan Ollama nggak ada field message");
    return j["message"];
}
