#include <iostream>
#include <sstream>
#include <string>
#include <limits>
#include "types.h"
#include "input.h"
#include "program.h"
 
static std::string readProgramCode() {
    std::cout << "Вставьте код программы (всё между строками\n"
                 "\">>> НАЧАЛО КОДА <<<\" и \">>> КОНЕЦ КОДА <<<\"),\n"
                 "затем введите END на новой строке:\n";
    std::string result, line;
    while (std::getline(std::cin, line)) {
        if (line == "END") break;
        if (!result.empty()) result += '\n';
        result += line;
    }
    return result;
}
 
int main() {
    std::cout << "\n╔══════════════════════════════════════════════════════════╗\n";
    std::cout <<   "║         ТРЕНАЖЁРНЫЙ ЗАЛ — УМНЫЙ ТРЕНЕР v2.0            ║\n";
    std::cout <<   "╚══════════════════════════════════════════════════════════╝\n\n";
 
    bool returning = inputYesNo("Вы уже обращались к этой программе ранее и хотите отследить прогресс?");
 
    if (returning) {
        // ══ Режим отслеживания прогресса ════════════════════
        std::cout << "\n─── Вставьте вашу сохранённую программу ────────────────\n";
        std::string code = readProgramCode();
 
        WorkoutProgram existing;
        if (!deserializeProgram(code, existing)) {
            std::cout << "\n[ОШИБКА] Программа не распознана.\n"
                         "Убедитесь, что вставлен весь код без изменений.\n"
                         "Запустите программу заново для создания новой.\n";
            return 1;
        }
 
        std::cout << "\n✓ Программа распознана. Тренировочных дней: "
                  << existing.days.size() << "\n";
 
        ProgressData pd = collectProgressData(existing);
 
        UserProfile profile{};
        profile.goal       = pd.goal;
        profile.experience = pd.experience;
 
        bool changed = analyzeAndAdjustProgram(pd, existing, profile);
        if (changed) {
            std::cout << "\n══ ОБНОВЛЁННАЯ ПРОГРАММА ══════════════════════════════\n";
            printProgram(existing);
        }
 
    } else {
        // ══ Режим новой программы ════════════════════════════
        UserProfile profile = collectUserProfile();
 
        // Валидация
        std::string err = validateGoal(profile);
        if (!err.empty()) {
            std::cout << "\n╔══ ВНИМАНИЕ ════════════════════════════════════════════╗\n";
            std::istringstream es(err);
            std::string el;
            while (std::getline(es, el))
                std::cout << "║  " << el << "\n";
            std::cout << "╚════════════════════════════════════════════════════════╝\n\n";
 
            bool fix = inputYesNo("Хотите скорректировать параметры?");
            if (fix) {
                profile = collectUserProfile();
                err = validateGoal(profile);
                if (!err.empty())
                    std::cout << "\n[!] Ошибка повторяется. Программа будет составлена с текущими данными.\n";
            }
        }
 
        std::cout << "\n[...] Составляю программу...\n";
        WorkoutProgram program = generateProgram(profile);
        printProgram(program);
 
        // ── Диалог удовлетворённости ─────────────────────────
        bool satisfied = inputYesNo("Вас устраивает составленная программа?");
        while (!satisfied) {
            bool changed = runSatisfactionDialog(program, profile);
            if (changed) {
                std::cout << "\n══ ОБНОВЛЁННАЯ ПРОГРАММА ══════════════════════════════\n";
                printProgram(program);
            }
            satisfied = inputYesNo("Теперь вас устраивает программа?");
        }
 
        std::cout << "Сохраните код программы для отслеживания прогресса в будущем.\n";
    }
 
    std::cout << "\nУдачных тренировок!\n\n";
    return 0;
}
