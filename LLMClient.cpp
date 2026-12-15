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
std::string env(const char* nama) {
    const char* v = std::getenv(nama);
    return v ? v : "";
}
}

LLMClient::LLMClient() {
    apiKey_ = env("GEMINI_API_KEY");
    model_ = env("GEMINI_MODEL");
    if (model_.empty()) model_ = "gemini-flash-latest";   // alias: selalu ke Flash terbaru
}

nlohmann::json LLMClient::generate(const std::string& systemPrompt,
                                   const nlohmann::json& contents,
                                   const nlohmann::json& tools) const {
    nlohmann::json body = {
        {"systemInstruction", {{"parts", {{{"text", systemPrompt}}}}}},
        {"contents", contents}
    };
    if (!tools.empty()) body["tools"] = {{{"functionDeclarations", tools}}};

    const std::string url = "https://generativelanguage.googleapis.com/v1beta/models/" +
                            model_ + ":generateContent";
    const std::string payload = body.dump();
    std::string respon;

    CURL* curl = curl_easy_init();
    if (!curl) throw std::runtime_error("curl gagal init");
    curl_slist* header = nullptr;
    header = curl_slist_append(header, "Content-Type: application/json");
    header = curl_slist_append(header, ("x-goog-api-key: " + apiKey_).c_str());

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, tampung);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &respon);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
#ifdef _WIN32
    // Pakai sertifikat bawaan Windows, biar HTTPS jalan tanpa setting CA manual.
    curl_easy_setopt(curl, CURLOPT_SSL_OPTIONS, CURLSSLOPT_NATIVE_CA);
#endif

    CURLcode rc = curl_easy_perform(curl);
    long kode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &kode);
    curl_slist_free_all(header);
    curl_easy_cleanup(curl);

    if (rc != CURLE_OK) throw std::runtime_error(std::string("koneksi gagal: ") + curl_easy_strerror(rc));

    auto j = nlohmann::json::parse(respon, nullptr, false);
    if (j.is_discarded()) throw std::runtime_error("balasan bukan JSON (HTTP " + std::to_string(kode) + ")");
    if (kode != 200) {
        std::string pesan = j.value("error", nlohmann::json::object()).value("message", respon);
        throw std::runtime_error("API error " + std::to_string(kode) + ": " + pesan);
    }
    if (!j.contains("candidates") || j["candidates"].empty() || !j["candidates"][0].contains("content"))
        throw std::runtime_error("model nggak ngasih jawaban (mungkin diblokir filter)");
    return j["candidates"][0]["content"];
}
