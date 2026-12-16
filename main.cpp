#include <iostream>
#include <memory>
#include "Agent.h"
#include "ChatUI.h"
#include "Kalkulator.h"
#include "TodoList.h"

using namespace std;

int main() {
    ChatUI ui;
    Agent agent;
    agent.tambahTool(make_unique<Kalkulator>());
    agent.tambahTool(make_unique<TodoList>());

    ui.kiri(agent.modeLLM() ? "[Mode LLM lokal (Ollama): " + agent.namaModel() + "]"
                            : "[Mode offline: keyword matching]");
    ui.kiri("Halo bro! Ketik \"bantuan\" buat liat yang bisa gw lakuin, \"keluar\" buat udahan.");

    string input;
    while (ui.bacaInput(input)) {
        ui.kanan(input);
        if (input == "keluar") { ui.kiri("Sip, sampai ketemu!"); break; }
        ui.kiri(agent.jawab(input));
    }
}
