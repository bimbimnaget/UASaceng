# UAS C++ - AI Agent (CLI)

Proyek UAS: agent CLI dengan hierarki `Tool` (polimorfisme).

- `Tool.h` : base class abstrak (kontrak: nama, deskripsi, execute)
- `Kalkulator` : tambah/kurang/kali/bagi
- `TodoList` : tambah/hapus/selesai/daftar
- `main.cpp` : demo pemakaian tool lewat `unique_ptr<Tool>`

Butuh [nlohmann/json](https://github.com/nlohmann/json).

```
g++ -std=c++17 main.cpp Kalkulator.cpp TodoList.cpp -o uas.exe
```
