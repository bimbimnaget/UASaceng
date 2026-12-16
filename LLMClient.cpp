#include "LLMClient.h"
#include <curl/curl.h>
#include <cstdlib>
#include <stdexcept>

using namespace std;

namespace {
// Callback libcurl: dipanggil tiap ada potongan data balasan, kita tempel ke string.
size_t tampung(char* ptr, size_t size, size_t nmemb, void* userdata) {
    static_cast<string*>(userdata)->append(ptr, size * nmemb);
    return size * nmemb;
}
string env(const char* nama, const char* bawaan) {
    const char* v = getenv(nama);
    return (v && *v) ? v : bawaan;
}
}

LLMClient::LLMClient()
    : host_(env("OLLAMA_HOST", "http://localhost:11434")),
      model_(env("OLLAMA_MODEL", "qwen2.5:7b")) {}

nlohmann::json LLMClient::generate(const string& systemPrompt,
                                   const nlohmann::json& messages,
                                   const nlohmann::json& tools) const {
    nlohmann::json pesan = nlohmann::json::array();
    pesan.push_back({{"role", "system"}, {"content", systemPrompt}});
    for (const auto& m : messages) pesan.push_back(m);

    nlohmann::json body = {{"model", model_}, {"messages", pesan}, {"stream", false}};
    if (!tools.empty()) body["tools"] = tools;

    const string url = host_ + "/api/chat";
    const string payload = body.dump();
    string respon;

    CURL* curl = curl_easy_init();
    if (!curl) throw runtime_error("curl gagal init");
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
        throw runtime_error(string("Ollama nggak nyambung (udah jalan?): ") + curl_easy_strerror(rc));

    auto j = nlohmann::json::parse(respon, nullptr, false);
    if (j.is_discarded()) throw runtime_error("balasan bukan JSON (HTTP " + to_string(kode) + ")");
    if (kode != 200) {
        string pesanErr = j.value("error", respon);
        throw runtime_error("Ollama error " + to_string(kode) + ": " + pesanErr);
    }
    if (!j.contains("message")) throw runtime_error("balasan Ollama nggak ada field message");
    return j["message"];
}
