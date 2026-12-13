#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Tool.h"

// Agent: nerima ucapan user, milih Tool yang cocok (keyword matching), balikin jawaban.
class Agent {
public:
    void tambahTool(std::unique_ptr<Tool> t);
    std::string jawab(const std::string& input);
    std::string bantuan() const;
private:
    std::vector<std::unique_ptr<Tool>> tools_;
    Tool* cari(const std::string& nama) const;
    std::string pakaiKalkulator(const std::string& input);
    std::string pakaiTodo(const std::string& input);
};
