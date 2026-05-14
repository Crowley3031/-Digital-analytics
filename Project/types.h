#pragma once
#include <string>
#include <vector>
 
enum class Gender { MALE, FEMALE };
enum class Goal { MUSCLE_GAIN, WEIGHT_LOSS };
enum class Experience { BEGINNER, INTERMEDIATE, ADVANCED };
 
enum class GymQuality {
    BASIC,    // штанга, гантели, скамья, стойка для приседа
    STANDARD, // свободные веса + кардио-зона + базовые тренажёры для ног и спины
    PREMIUM   // всё выше + изолирующие тренажёры + функциональные зоны
};
 
enum class MuscleGroup {
    CHEST, BACK, LEGS, BICEPS, TRICEPS,
    FOREARMS, SHOULDERS, ABS, GLUTES, CALVES
};
 
struct Exercise {
    std::string name;
    MuscleGroup primaryMuscle;
    std::vector<MuscleGroup> secondaryMuscles;
    int sets;
    int repsMin;
    int repsMax;
    bool needsBarbell;
    bool needsMachine;
    bool needsDumbbells;
    bool needsFunctional; // только PREMIUM (гири, канаты, медболы)
    std::string weightAdvice;
    std::string progressionTip;
};
 
struct WorkoutDay {
    std::string title;
    std::vector<Exercise> exercises;
    int estimatedMinutes;
};
 
struct WorkoutProgram {
    std::vector<WorkoutDay> days;
    int daysPerWeek;
    std::string generalAdvice;
    std::string nutritionAdvice;
    std::string programSignature;
};
 
struct UserProfile {
    Gender gender;
    float heightCm;
    float weightKg;
    Goal goal;
    int goalWeeks;
    float goalWeightChange;
    std::vector<MuscleGroup> focusMuscles;
    Experience experience;
    GymQuality gymQuality;
    int preferredDaysPerWeek; // 0 = автовыбор программой
};
 
struct ProgressData {
    float startWeight;
    float currentWeight;
    int weeksPassed;
    std::vector<std::pair<std::string, float>> strengthProgress;
    Goal goal;
    Experience experience;
};
 
enum class AdjustType {
    DAYS_PER_WEEK,
    MUSCLE_LOAD,
    DURATION
};
