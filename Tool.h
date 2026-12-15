#pragma once
#include <string>
#include <nlohmann/json.hpp>

// Base class abstrak: "kontrak" yang harus dipenuhi semua tool.
class Tool {
public:
    virtual ~Tool() = default;                       // wajib virtual, biar delete lewat Tool* aman
    virtual std::string nama() const = 0;            // "= 0" artinya pure virtual: anak WAJIB isi
    virtual std::string deskripsi() const = 0;
    virtual std::string execute(const nlohmann::json& args) = 0;

    // Skema parameter (JSON Schema) -> dikirim ke LLM biar dia tau cara manggil tool ini.
    // Bukan pure virtual: tool lama tetep jalan walau belum isi.
    virtual nlohmann::json skema() const {
        return {{"type", "object"}, {"properties", nlohmann::json::object()}};
    }
};
