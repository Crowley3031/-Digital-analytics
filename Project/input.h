#pragma once
#include "types.h"
#include <string>
#include <vector>
 
// Базовый ввод
int   inputInt   (const std::string& prompt, int minVal, int maxVal);
float inputFloat (const std::string& prompt, float minVal, float maxVal);
int   inputChoice(const std::string& prompt, const std::vector<std::string>& options);
bool  inputYesNo (const std::string& prompt);
 
// Мультивыбор приоритетных мышц (из меню пользователя)
std::vector<MuscleGroup> inputFocusMuscles();
 
// Полный опрос нового пользователя
UserProfile collectUserProfile();
 
// Проверка достижимости цели; пустая строка = ок
std::string validateGoal(const UserProfile& p);
 
// Опрос данных прогресса (для возвращающегося пользователя)
ProgressData collectProgressData(const WorkoutProgram& program);
 
// Диалог корректировки программы после "не устраивает"
// Возвращает true если программа была изменена
bool runSatisfactionDialog(WorkoutProgram& program, const UserProfile& profile);
