# UAS C++ - AI Agent (CLI)

Proyek UAS: agent CLI dengan hierarki `Tool` (polimorfisme).

- `Tool.h` : base class abstrak (kontrak: nama, deskripsi, execute)
- `Kalkulator` : tambah/kurang/kali/bagi
- `TodoList` : tambah/hapus/selesai/daftar
- `Agent` : milih Tool lewat keyword matching
- `ChatUI` : tampilan chat di terminal (user kanan, agent kiri)
- `main.cpp` : loop chat

Butuh [nlohmann/json](https://github.com/nlohmann/json).

```
g++ -std=c++17 main.cpp Agent.cpp ChatUI.cpp Kalkulator.cpp TodoList.cpp -o uas.exe
```

## Versi GUI (raylib)
```
g++ -std=c++17 main_gui.cpp Agent.cpp Kalkulator.cpp TodoList.cpp -o uas_gui.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```
