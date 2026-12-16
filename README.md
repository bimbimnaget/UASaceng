# UAS C++ - AI Agent (CLI)

Proyek UAS: agent CLI dengan hierarki `Tool` (polimorfisme).

- `Tool.h` : base class abstrak (kontrak: nama, deskripsi, execute)
- `Kalkulator` : tambah/kurang/kali/bagi
- `TodoList` : tambah/hapus/selesai/daftar
- `LLMClient` : ngobrol ke Ollama (LLM lokal) lewat HTTP (libcurl + nlohmann/json)
- `Agent` : agent loop dgn LLM (tool calling); fallback keyword matching kalau Ollama mati
- `ChatUI` : tampilan chat di terminal (user kanan, agent kiri)
- `main.cpp` : loop chat

Butuh [nlohmann/json](https://github.com/nlohmann/json) dan libcurl.

Windows (MSYS2 UCRT64): `pacman -S mingw-w64-ucrt-x86_64-curl mingw-w64-ucrt-x86_64-nlohmann-json`

LLM lokal pakai [Ollama](https://ollama.com/download) (gratis, tanpa API key, tanpa internet setelah model ke-download):
- `ollama pull qwen2.5:7b` (sekitar 4.7 GB, muat di VRAM 6 GB, support tool calling)
- Ollama harus lagi jalan (app-nya di tray). Opsional: `$env:OLLAMA_MODEL="nama-model"`, `$env:OLLAMA_HOST="http://localhost:11434"`
- Paksa mode offline: `$env:JARMBUD_OFFLINE="1"`. Kalau Ollama mati, otomatis fallback keyword matching.

```
g++ -std=c++17 main.cpp Agent.cpp ChatUI.cpp Kalkulator.cpp TodoList.cpp LLMClient.cpp -o uas.exe -lcurl
```

## Versi GUI (raylib)
```
g++ -std=c++17 main_gui.cpp Agent.cpp Kalkulator.cpp TodoList.cpp LLMClient.cpp -o uas_gui.exe -lcurl -lraylib -lopengl32 -lgdi32 -lwinmm
```
