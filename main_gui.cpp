// Versi GUI (raylib): chat user di kanan, Jarmbud di kiri.
// Compile: g++ -std=c++17 main_gui.cpp Agent.cpp Kalkulator.cpp TodoList.cpp LLMClient.cpp -o uas_gui.exe -lcurl -lraylib -lopengl32 -lgdi32 -lwinmm
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include "raylib.h"
#include "Agent.h"
#include "Kalkulator.h"
#include "TodoList.h"

namespace {
const int W = 640, H = 720;
const int FONT = 22, LINE = 32, MARGIN = 24, INPUT_H = 60, MAKS_LEBAR = 440;
const float SPASI = 1.0f;     // jarak antar huruf
Font gFont;                   // font yang dipakai semua teks

int ukur(const std::string& t, int ukuran) {
    return static_cast<int>(MeasureTextEx(gFont, t.c_str(), static_cast<float>(ukuran), SPASI).x);
}
void tulis(const std::string& t, int x, int y, int ukuran, Color c) {
    DrawTextEx(gFont, t.c_str(), Vector2{static_cast<float>(x), static_cast<float>(y)},
               static_cast<float>(ukuran), SPASI, c);
}

struct Pesan { bool dariUser; std::string teks; };

// Bungkus teks per kata sesuai lebar piksel.
std::vector<std::string> bungkus(const std::string& teks, int lebarMaks) {
    std::vector<std::string> hasil;
    std::istringstream per_baris(teks);
    std::string baris;
    while (std::getline(per_baris, baris)) {
        std::istringstream kata(baris);
        std::string w, cur;
        while (kata >> w) {
            std::string coba = cur.empty() ? w : cur + " " + w;
            if (!cur.empty() && ukur(coba, FONT) > lebarMaks) {
                hasil.push_back(cur);
                cur = w;
            } else cur = coba;
        }
        hasil.push_back(cur);
    }
    if (hasil.empty()) hasil.push_back("");
    return hasil;
}
}

int main() {
    InitWindow(W, H, "Jarmbud Chat");
    SetTargetFPS(60);

    // Coba font Windows yang enak dibaca; kalau nggak ada, pakai font bawaan raylib.
    const char* kandidat[] = {"C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf",
                              "C:/Windows/Fonts/calibri.ttf"};
    gFont = GetFontDefault();
    for (const char* f : kandidat) {
        Font ft = LoadFontEx(f, 44, nullptr, 0);   // dimuat 2x lebih besar biar tajam
        if (ft.texture.id != 0) { gFont = ft; SetTextureFilter(gFont.texture, TEXTURE_FILTER_BILINEAR); break; }
    }

    Agent agent;
    agent.tambahTool(std::make_unique<Kalkulator>());
    agent.tambahTool(std::make_unique<TodoList>());

    std::vector<Pesan> chat;
    chat.push_back({false, "Halo bro! Ketik \"bantuan\" buat liat yang bisa gw lakuin."});
    std::string input;
    float scroll = 0;          // jarak dari paling bawah (>= 0)
    bool autoBawah = true;

    const Color BG{18, 24, 38, 255}, HIJAU{90, 220, 130, 255}, CYAN{90, 200, 230, 255},
                PUTIH{235, 235, 235, 255}, PANEL{30, 38, 58, 255};

    while (!WindowShouldClose()) {
        // --- input teks ---
        int c;
        while ((c = GetCharPressed()) > 0)
            if (c >= 32 && c <= 126 && input.size() < 200) input += static_cast<char>(c);
        if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && !input.empty())
            input.pop_back();
        if (IsKeyPressed(KEY_ENTER) && !input.empty()) {
            chat.push_back({true, input});
            if (input == "keluar") chat.push_back({false, "Sip, sampai ketemu! (tutup jendela buat keluar)"});
            else chat.push_back({false, agent.jawab(input)});
            input.clear();
            autoBawah = true;
        }
        float wheel = GetMouseWheelMove();
        if (wheel != 0) { scroll += wheel * 40; autoBawah = false; }

        // --- hitung layout pesan ---
        struct Blok { bool user; std::vector<std::string> baris; };
        std::vector<Blok> blok;
        int total = 0;
        for (const auto& p : chat) {
            Blok b{p.dariUser, bungkus(p.teks, MAKS_LEBAR)};
            total += LINE + static_cast<int>(b.baris.size()) * LINE + 14;   // nama + isi + jarak
            blok.push_back(std::move(b));
        }
        int area = H - INPUT_H - 2 * MARGIN;
        int maxScroll = total > area ? total - area : 0;
        if (autoBawah) scroll = 0;
        if (scroll < 0) scroll = 0;
        if (scroll > maxScroll) scroll = static_cast<float>(maxScroll);

        // --- gambar ---
        BeginDrawing();
        ClearBackground(BG);

        BeginScissorMode(0, 0, W, H - INPUT_H);
        int y = MARGIN + (total > area ? area - total : 0) + static_cast<int>(scroll);
        for (const auto& b : blok) {
            Color warna = b.user ? HIJAU : CYAN;
            const char* nama = b.user ? "Aceng" : "Jarmbud";
            int xNama = b.user ? W - MARGIN - ukur(nama, 17) : MARGIN;
            tulis(nama, xNama, y, 17, warna);
            y += LINE;
            for (const auto& l : b.baris) {
                int x = b.user ? W - MARGIN - ukur(l, FONT) : MARGIN;
                tulis(l, x, y, FONT, PUTIH);
                y += LINE;
            }
            y += 14;
        }
        EndScissorMode();

        DrawRectangle(0, H - INPUT_H, W, INPUT_H, PANEL);
        std::string tampil = input;
        if (static_cast<int>(GetTime() * 2) % 2 == 0) tampil += "|";
        tulis(input.empty() ? "ketik pesan..." : tampil, MARGIN, H - INPUT_H + 16, FONT,
              input.empty() ? Color{130, 140, 160, 255} : PUTIH);
        EndDrawing();
    }
    CloseWindow();
}
