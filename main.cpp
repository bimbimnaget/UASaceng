#include <iostream>
#include <memory>
#include "Agent.h"
#include "ChatUI.h"
#include "Kalkulator.h"
#include "TodoList.h"

int main() {
    ChatUI ui;
    Agent agent;
    agent.tambahTool(std::make_unique<Kalkulator>());
    agent.tambahTool(std::make_unique<TodoList>());

    ui.kiri(agent.modeLLM() ? "[Mode LLM: " + agent.namaModel() + "]"
                            : "[Mode offline: GEMINI_API_KEY belum di-set, pakai keyword matching]");
    ui.kiri("Halo bro! Ketik \"bantuan\" buat liat yang bisa gw lakuin, \"keluar\" buat udahan.");

    std::string input;
    while (ui.bacaInput(input)) {
        ui.kanan(input);
        if (input == "keluar") { ui.kiri("Sip, sampai ketemu!"); break; }
        ui.kiri(agent.jawab(input));
    }
}
