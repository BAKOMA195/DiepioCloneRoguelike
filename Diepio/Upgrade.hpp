
#pragma once
#include <string>
#include <functional>
// Включаем Player.hpp здесь, так как std::function<void(Player&)> его использует
#include "Player.hpp" 

// Не используем using namespace std; или using namespace sf; в .hpp файлах

struct Upgrade {
    std::string id;
    std::wstring name;
    std::wstring description;
    std::function<void(Player&)> applyFunc;

    // Явный конструктор
    Upgrade(std::string p_id, std::wstring p_name, std::wstring p_desc, std::function<void(Player&)> p_func)
        : id(std::move(p_id)),
        name(std::move(p_name)),
        description(std::move(p_desc)),
        applyFunc(std::move(p_func))
    {
        // Тело конструктора пустое
    }
};
