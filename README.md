# UAS C++ - AI Agent (CLI)

Proyek UAS: agent CLI dengan hierarki `Tool` (polimorfisme).

- `Tool.h` : base class abstrak (kontrak: nama, deskripsi, execute)
- `Kalkulator` : tambah/kurang/kali/bagi
- `TodoList` : tambah/hapus/selesai/daftar
- `LLMClient` : ngobrol ke Gemini API (libcurl + nlohmann/json)
- `Agent` : agent loop dgn LLM (tool calling); fallback keyword matching kalau offline / tanpa API key
- `ChatUI` : tampilan chat di terminal (user kanan, agent kiri)
- `main.cpp` : loop chat

Butuh [nlohmann/json](https://github.com/nlohmann/json) dan libcurl.

Windows (MSYS2 UCRT64): `pacman -S mingw-w64-ucrt-x86_64-curl mingw-w64-ucrt-x86_64-nlohmann-json`

API key Gemini (gratis, dari https://aistudio.google.com/apikey) dibaca dari env var, JANGAN ditulis di kode:
- PowerShell: `$env:GEMINI_API_KEY="isi_key_lu"` (opsional: `$env:GEMINI_MODEL="nama-model"`)
- Tanpa key, program jalan di mode offline (keyword matching).

```
g++ -std=c++17 main.cpp Agent.cpp ChatUI.cpp Kalkulator.cpp TodoList.cpp LLMClient.cpp -o uas.exe -lcurl
```

## Versi GUI (raylib)
```
g++ -std=c++17 main_gui.cpp Agent.cpp Kalkulator.cpp TodoList.cpp LLMClient.cpp -o uas_gui.exe -lcurl -lraylib -lopengl32 -lgdi32 -lwinmm
```
