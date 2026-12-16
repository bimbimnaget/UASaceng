#pragma once
#include <string>
#include <nlohmann/json.hpp>

using namespace std;

// Base class abstrak: "kontrak" yang harus dipenuhi semua tool.
class Tool {
public:
    virtual ~Tool() = default;                       // wajib virtual, biar delete lewat Tool* aman
    virtual string nama() const = 0;            // "= 0" artinya pure virtual: anak WAJIB isi
    virtual string deskripsi() const = 0;
    virtual string execute(const nlohmann::json& args) = 0;

    // Skema parameter (JSON Schema) -> dikirim ke LLM biar dia tau cara manggil tool ini.
    // Bukan pure virtual: tool lama tetep jalan walau belum isi.
    virtual nlohmann::json skema() const {
        return {{"type", "object"}, {"properties", nlohmann::json::object()}};
    }
};
