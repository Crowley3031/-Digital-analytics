#include "input.h"
#include "program.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iomanip>
 
// ════════════════════════════════════════════════════════════
//  Базовые функции ввода (все через getline — нет mixed I/O)
// ════════════════════════════════════════════════════════════
 
static std::string trim(std::string s) {
    while (!s.empty() && (s.front()==' '||s.front()=='\r'||s.front()=='\t')) s.erase(s.begin());
    while (!s.empty() && (s.back() ==' '||s.back() =='\r'||s.back() =='\t')) s.pop_back();
    return s;
}
 
int inputInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) { std::cout << "\n"; return minVal; }
        line = trim(line);
        try {
            size_t pos;
            int v = std::stoi(line, &pos);
            if (pos == line.size() && v >= minVal && v <= maxVal) return v;
        } catch (...) {}
        std::cout << "  [!] Введите целое число от " << minVal << " до " << maxVal << ".\n";
    }
}
 
float inputFloat(const std::string& prompt, float minVal, float maxVal) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) { std::cout << "\n"; return minVal; }
        line = trim(line);
        for (auto& c : line) if (c == ',') c = '.';
        try {
            size_t pos;
            float v = std::stof(line, &pos);
            if (pos == line.size() && v >= minVal && v <= maxVal) return v;
        } catch (...) {}
        std::cout << "  [!] Введите число от " << minVal << " до " << maxVal << ".\n";
    }
}
 
int inputChoice(const std::string& prompt, const std::vector<std::string>& options) {
    std::cout << prompt << "\n";
    for (int i = 0; i < (int)options.size(); ++i)
        std::cout << "  " << (i+1) << ". " << options[i] << "\n";
    return inputInt("Ваш выбор: ", 1, (int)options.size()) - 1;
}
 
bool inputYesNo(const std::string& prompt) {
    while (true) {
        std::cout << prompt << " (да/нет): ";
        std::string ans;
        if (!std::getline(std::cin, ans)) { std::cout << "\n"; return false; }
        ans = trim(ans);
        std::transform(ans.begin(), ans.end(), ans.begin(), ::tolower);
        if (ans=="да"||ans=="1"||ans=="yes"||ans=="y"||ans=="д") return true;
        if (ans=="нет"||ans=="0"||ans=="no"||ans=="n"||ans=="н")  return false;
        std::cout << "  [!] Введите «да» или «нет».\n";
    }
}
 
// ════════════════════════════════════════════════════════════
//  Мультивыбор приоритетных мышц
//  Меню пользователя: Грудь / Спина / Ноги / Бицепс+Трицепс /
//                     Предплечья / Плечи / Пресс
//  (ягодицы и икры не предлагаются отдельно — входят в «Ноги»)
// ════════════════════════════════════════════════════════════
 
// Позиции меню → список групп (бицепс+трицепс — пара)
struct MenuEntry { std::string label; std::vector<MuscleGroup> groups; };
 
static const std::vector<MenuEntry> FOCUS_MENU = {
    {"Грудь",               {MuscleGroup::CHEST}},
    {"Спина",               {MuscleGroup::BACK}},
    {"Ноги",                {MuscleGroup::LEGS}},
    {"Бицепс + Трицепс",    {MuscleGroup::BICEPS, MuscleGroup::TRICEPS}},
    {"Предплечья",          {MuscleGroup::FOREARMS}},
    {"Плечи",               {MuscleGroup::SHOULDERS}},
    {"Пресс",               {MuscleGroup::ABS}},
};
 
std::vector<MuscleGroup> inputFocusMuscles() {
    std::cout << "\nВыберите группы мышц, которым хотите уделить особое внимание.\n";
    std::cout << "Введите номера через пробел (например: 1 3 5).\n";
    std::cout << "Если приоритета нет — просто нажмите Enter.\n";
    for (int i = 0; i < (int)FOCUS_MENU.size(); ++i)
        std::cout << "  " << (i+1) << ". " << FOCUS_MENU[i].label << "\n";
 
    while (true) {
        std::cout << "Ваш выбор: ";
        std::string line;
        if (!std::getline(std::cin, line)) return {};
        line = trim(line);
        if (line.empty()) return {}; // нет приоритетов
 
        std::istringstream iss(line);
        std::vector<MuscleGroup> result;
        bool ok = true;
        int n;
        while (iss >> n) {
            if (n < 1 || n > (int)FOCUS_MENU.size()) { ok = false; break; }
            for (auto mg : FOCUS_MENU[n-1].groups) {
                if (std::find(result.begin(), result.end(), mg) == result.end())
                    result.push_back(mg);
            }
        }
        if (!ok) { std::cout << "  [!] Неверный номер. Попробуйте снова.\n"; continue; }
        return result;
    }
}
 
// ════════════════════════════════════════════════════════════
//  Опрос нового пользователя
// ════════════════════════════════════════════════════════════
 
UserProfile collectUserProfile() {
    UserProfile p;
    p.preferredDaysPerWeek = 0;
 
    std::cout << "\n╔══════════════════════════════════════════════╗\n";
    std::cout <<   "║      СОСТАВЛЕНИЕ ПРОГРАММЫ ТРЕНИРОВОК       ║\n";
    std::cout <<   "╚══════════════════════════════════════════════╝\n\n";
 
    // Пол
    p.gender = (inputChoice("Ваш пол:", {"Мужской", "Женский"}) == 0)
               ? Gender::MALE : Gender::FEMALE;
 
    // Антропометрия
    p.heightCm = inputFloat("Рост (см, 140–210): ", 140.0f, 210.0f);
    p.weightKg = inputFloat("Вес  (кг,  40–200): ",  40.0f, 200.0f);
 
    // Цель
    int goal = inputChoice("\nЧего вы хотите добиться?",
        {"Набор мышечной массы", "Похудение / жиросжигание"});
    p.goal = (goal == 0) ? Goal::MUSCLE_GAIN : Goal::WEIGHT_LOSS;
 
    if (p.goal == Goal::MUSCLE_GAIN)
        p.goalWeightChange =  inputFloat("На сколько кг хотите набрать? (0.5–50): ", 0.5f, 50.0f);
    else
        p.goalWeightChange = -inputFloat("На сколько кг хотите похудеть? (0.5–60): ", 0.5f, 60.0f);
 
    p.goalWeeks = inputInt("За сколько недель? (2–200): ", 2, 200);
 
    // Приоритеты
    p.focusMuscles = inputFocusMuscles();
 
    // Опыт
    p.experience = static_cast<Experience>(
        inputChoice("\nВаш опыт тренировок:",
            {"Новичок  — менее 6 месяцев",
             "Средний  — от 6 месяцев до 2 лет",
             "Продвинутый — более 2 лет"}));
 
    // Зал
    std::cout << "\nУровень оснащения вашего зала:\n";
    std::cout << "  1. Базовый      — штанга, гантели, скамья, стойка для приседа\n";
    std::cout << "  2. Средний      — свободные веса, кардио-зона, базовые тренажёры,\n";
    std::cout << "                    тренажёры для ног и спины\n";
    std::cout << "  3. Полностью оборудованный — всё выше + изолирующие тренажёры под\n";
    std::cout << "                    каждую мышцу, функциональные зоны (гири, медболы,\n";
    std::cout << "                    канаты), широкий выбор альтернатив\n";
    p.gymQuality = static_cast<GymQuality>(inputInt("Ваш выбор: ", 1, 3) - 1);
 
    return p;
}
 
// ════════════════════════════════════════════════════════════
//  Валидация цели
// ════════════════════════════════════════════════════════════
 
std::string validateGoal(const UserProfile& p) {
    float absChange = std::abs(p.goalWeightChange);
    float weeks     = static_cast<float>(p.goalWeeks);
 
    if (p.goal == Goal::MUSCLE_GAIN) {
        float maxPerWeek = (p.experience == Experience::BEGINNER)    ? 0.50f
                         : (p.experience == Experience::INTERMEDIATE) ? 0.35f : 0.25f;
        if (absChange / weeks > maxPerWeek) {
            std::ostringstream oss;
            float realistic = static_cast<int>(maxPerWeek * weeks * 10) / 10.0f;
            oss << "Недостижимая цель: набрать " << absChange << " кг за "
                << p.goalWeeks << " нед.\n"
                << "Физиологически реалистично за этот срок: ~" << realistic << " кг.\n"
                << "Рекомендуем снизить ожидания или увеличить срок.";
            return oss.str();
        }
        if (p.goalWeeks < 4)
            return "Для набора мышечной массы необходим минимум 4 недели.";
    } else {
        if (absChange / weeks > 1.0f) {
            std::ostringstream oss;
            oss << "Недостижимая цель: сбросить " << absChange << " кг за "
                << p.goalWeeks << " нед.\n"
                << "Безопасный максимум — ~1 кг/нед.\n"
                << "Рекомендуем скорректировать цель или увеличить срок.";
            return oss.str();
        }
        if (absChange > p.weightKg * 0.30f) {
            std::ostringstream oss;
            oss << "Цель сбросить " << absChange << " кг при весе " << p.weightKg
                << " кг превышает 30% массы тела.\n"
                << "Это медицински рискованно. Обратитесь к врачу или нутрициологу.";
            return oss.str();
        }
    }
    return "";
}
 
// ════════════════════════════════════════════════════════════
//  Сбор данных прогресса
// ════════════════════════════════════════════════════════════
 
ProgressData collectProgressData(const WorkoutProgram& program) {
    ProgressData pd;
    std::cout << "\n─── Отслеживание прогресса ─────────────────────────────\n";
 
    pd.startWeight   = inputFloat("Ваш вес на момент составления программы (кг): ", 40.0f, 200.0f);
    pd.currentWeight = inputFloat("Ваш вес сегодня (кг): ", 40.0f, 200.0f);
    pd.weeksPassed   = inputInt  ("Сколько недель прошло? ", 1, 200);
 
    pd.goal = (inputChoice("\nНапомните вашу цель:",
        {"Набор мышечной массы", "Похудение / жиросжигание"}) == 0)
        ? Goal::MUSCLE_GAIN : Goal::WEIGHT_LOSS;
 
    pd.experience = static_cast<Experience>(
        inputChoice("\nВаш опыт тренировок:",
            {"Новичок  — менее 6 месяцев",
             "Средний  — от 6 месяцев до 2 лет",
             "Продвинутый — более 2 лет"}));
 
    // Ключевые упражнения — первое из каждого дня (не более 3)
    std::cout << "\nОцените прирост рабочего веса в ключевых упражнениях:\n";
    std::cout << "(0 — не изменился, отрицательное — снизился)\n";
    int count = 0;
    for (const auto& day : program.days) {
        if (count >= 3) break;
        if (day.exercises.empty()) continue;
        const auto& ex = day.exercises[0];
        float delta = inputFloat("  «" + ex.name + "» (+/- кг): ", -50.0f, 200.0f);
        pd.strengthProgress.push_back({ex.name, delta});
        ++count;
    }
    return pd;
}
 
// ════════════════════════════════════════════════════════════
//  Диалог корректировки программы (пользователь недоволен)
// ════════════════════════════════════════════════════════════
 
static std::string muscleMenuLabel(MuscleGroup mg) {
    switch (mg) {
        case MuscleGroup::CHEST:     return "Грудь";
        case MuscleGroup::BACK:      return "Спина";
        case MuscleGroup::LEGS:      return "Ноги";
        case MuscleGroup::BICEPS:    return "Бицепс";
        case MuscleGroup::TRICEPS:   return "Трицепс";
        case MuscleGroup::FOREARMS:  return "Предплечья";
        case MuscleGroup::SHOULDERS: return "Плечи";
        case MuscleGroup::ABS:       return "Пресс";
        case MuscleGroup::GLUTES:    return "Ягодицы";
        case MuscleGroup::CALVES:    return "Икры";
        default:                     return "?";
    }
}
 
bool runSatisfactionDialog(WorkoutProgram& program, const UserProfile& profile) {
    std::cout << "\n─── Корректировка программы ────────────────────────────\n";
 
    int what = inputChoice("Что именно вас не устраивает?",
        {"Количество тренировок в неделю",
         "Нагрузка на определённые группы мышц",
         "Длительность тренировок"});
 
    bool changed = false;
 
    // ── 1. Количество тренировок ─────────────────────────────
    if (what == 0) {
        int dir = inputChoice("Вы хотите:",
            {"Увеличить количество тренировок",
             "Уменьшить количество тренировок"});
 
        int current = program.daysPerWeek;
        if (dir == 0) {
            // увеличить
            if (current >= 5) {
                std::cout << "\n[!] Максимум 5 тренировок в неделю. "
                             "Больше — риск перетренированности.\n";
                return false;
            }
            int newDays = inputInt(
                "Сколько тренировок в неделю хотите? (" +
                std::to_string(current+1) + "–5): ",
                current+1, 5);
 
            // Проверка совместимости с целью
            if (profile.goal == Goal::MUSCLE_GAIN && newDays < 3) {
                std::cout << "\n[!] При цели «набор мышечной массы» менее 3 тренировок\n"
                             "    в неделю прогресс будет минимальным.\n"
                             "    Рекомендуем минимум 3. Попробуйте другое значение.\n";
                return false;
            }
            program.daysPerWeek = newDays;
            std::cout << "\n[✓] Количество тренировок изменено на " << newDays << " в неделю.\n";
            std::cout << "    Для полноценной перегенерации программы запустите приложение заново.\n";
            changed = true;
        } else {
            // уменьшить
            if (current <= 2) {
                std::cout << "\n[!] Минимум 2 тренировки в неделю — меньше не имеет смысла.\n";
                return false;
            }
            int newDays = inputInt(
                "Сколько тренировок в неделю хотите? (2–" +
                std::to_string(current-1) + "): ",
                2, current-1);
 
            // Проверка: набор массы + мало тренировок
            if (profile.goal == Goal::MUSCLE_GAIN && newDays == 1) {
                std::cout << "\n[!] 1 тренировка в неделю несовместима с целью «набор массы».\n"
                             "    Прогресса при таком режиме практически не будет.\n"
                             "    Либо выберите другое число тренировок, "
                             "либо смените цель на «поддержание формы».\n";
                return false;
            }
            program.daysPerWeek = newDays;
            // Если дней стало меньше — обрезаем лишние дни
            while ((int)program.days.size() > newDays)
                program.days.pop_back();
            std::cout << "\n[✓] Количество тренировок сокращено до " << newDays << " в неделю.\n";
            changed = true;
        }
    }
 
    // ── 2. Нагрузка на определённые мышцы ────────────────────
    else if (what == 1) {
        // Собираем уникальные группы, присутствующие в программе
        std::vector<MuscleGroup> present;
        for (const auto& day : program.days)
            for (const auto& ex : day.exercises) {
                auto mg = ex.primaryMuscle;
                if (std::find(present.begin(), present.end(), mg) == present.end())
                    present.push_back(mg);
            }
 
        std::vector<std::string> labels;
        for (auto mg : present) labels.push_back(muscleMenuLabel(mg));
        int mgIdx = inputChoice("На какую группу мышц изменить нагрузку?", labels);
        MuscleGroup target = present[mgIdx];
 
        int dir = inputChoice("Вы хотите:",
            {"Увеличить нагрузку (добавить подходы)",
             "Уменьшить нагрузку (убрать подходы)"});
 
        int affected = 0;
        for (auto& day : program.days) {
            for (auto& ex : day.exercises) {
                if (ex.primaryMuscle != target) continue;
                if (dir == 0) {
                    if (ex.sets < 6) { ++ex.sets; ++affected; }
                } else {
                    if (ex.sets > 1) { --ex.sets; ++affected; }
                }
            }
        }
        if (affected == 0) {
            std::cout << "\n[!] Нельзя " << (dir==0?"увеличить":"уменьшить")
                      << " нагрузку дальше для «" << muscleMenuLabel(target) << "».\n";
        } else {
            std::cout << "\n[✓] Нагрузка на «" << muscleMenuLabel(target) << "» "
                      << (dir==0?"увеличена":"уменьшена")
                      << " (" << affected << " упражн.).\n";
            changed = true;
        }
    }
 
    // ── 3. Длительность тренировок ───────────────────────────
    else {
        int dir = inputChoice("Вы хотите:",
            {"Сократить тренировки",
             "Увеличить тренировки"});
 
        for (auto& day : program.days) {
            if (dir == 0) {
                // Убираем последнее упражнение в каждом дне (если > 2)
                if (day.exercises.size() > 2) {
                    day.exercises.pop_back();
                    changed = true;
                }
                // Уменьшаем примерное время
                day.estimatedMinutes = std::max(30, day.estimatedMinutes - 15);
            } else {
                // Добавляем 1 подход к каждому упражнению (если < 5)
                for (auto& ex : day.exercises)
                    if (ex.sets < 5) { ++ex.sets; changed = true; }
                day.estimatedMinutes += 10;
            }
        }
        if (changed) {
            std::cout << "\n[✓] Длительность тренировок "
                      << (dir==0?"сокращена":"увеличена") << ".\n";
        } else {
            std::cout << "\n[!] Дальнейшее изменение невозможно.\n";
        }
    }
 
    if (changed)
        program.programSignature = serializeProgram(program);
    return changed;
}
