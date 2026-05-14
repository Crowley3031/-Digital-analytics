#include "program.h"
#include "input.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <numeric>
 
// ════════════════════════════════════════════════════════════
//  Вспомогательные функции
// ════════════════════════════════════════════════════════════
 
static std::string mgName(MuscleGroup mg) {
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
 
static bool hasFocus(const UserProfile& p, MuscleGroup mg) {
    return std::find(p.focusMuscles.begin(), p.focusMuscles.end(), mg)
           != p.focusMuscles.end();
}
 
static bool fits(const Exercise& ex, GymQuality gym) {
    if (ex.needsFunctional && gym != GymQuality::PREMIUM)  return false;
    if (ex.needsMachine    && gym == GymQuality::BASIC)    return false;
    return true;
}
 
// ════════════════════════════════════════════════════════════
//  База упражнений (~55 упражнений, детерминированный порядок)
// ════════════════════════════════════════════════════════════
 
static std::vector<Exercise> buildDB() {
    // B=needsBarbell  M=needsMachine  D=needsDumbbells  F=needsFunctional
    //                         name                       primary            secondary                          sets rMin rMax  B      M      D      F
    return {
    // ── ГРУДЬ ───────────────────────────────────────────────────────────────────
    {"Жим штанги лёжа (горизонт.)",  MuscleGroup::CHEST, {MuscleGroup::TRICEPS,MuscleGroup::SHOULDERS}, 4,6,10, true,false,false,false,
     "Начните с 50–60% от максимума на 1 повтор. Техника важнее веса.",
     "Добавляйте 2.5 кг, когда верхний предел повторений выполнен во всех подходах."},
    {"Жим штанги на наклонной",      MuscleGroup::CHEST, {MuscleGroup::SHOULDERS,MuscleGroup::TRICEPS}, 3,8,12, true,false,false,false,
     "Угол скамьи 30–45°. Вес на 10–15% меньше, чем в горизонтальном жиме.",
     "Прогрессия идентична горизонтальному жиму."},
    {"Жим гантелей лёжа",            MuscleGroup::CHEST, {MuscleGroup::TRICEPS,MuscleGroup::SHOULDERS}, 3,8,12, false,false,true,false,
     "Подберите вес, с которым последние 2 повтора даются с усилием.",
     "Прибавляйте по 1–2 кг к каждой гантели при достижении верхней границы."},
    {"Разводка гантелей лёжа",       MuscleGroup::CHEST, {MuscleGroup::SHOULDERS},                      3,10,15,false,false,true,false,
     "Лёгкий вес — изоляция. Лёгкий изгиб в локтях на протяжении всего движения.",
     "Прибавляйте 1 кг к гантели каждые 2–3 недели."},
    {"Отжимания от пола",            MuscleGroup::CHEST, {MuscleGroup::TRICEPS,MuscleGroup::SHOULDERS}, 3,10,20,false,false,false,false,
     "Корпус прямой, опускайтесь до касания грудью пола.",
     "Достигнув 20 повт. — переходите к отжиманиям с ногами на возвышении."},
    {"Кроссовер в блочном тренажёре",MuscleGroup::CHEST, {},                                            3,12,15,false,true,false,false,
     "Изоляция. Сводите руки с небольшим перекрёстом внизу.",
     "Увеличивайте вес на одну позицию стека раз в 2 недели."},
    {"Отжимания на брусьях (грудь)", MuscleGroup::CHEST, {MuscleGroup::TRICEPS},                        3,8,15, false,false,false,false,
     "Наклоните корпус вперёд ~30° — нагрузка уйдёт на грудь.",
     "Добавьте отягощение, когда выполните 15 повт. чисто."},
 
    // ── СПИНА ───────────────────────────────────────────────────────────────────
    {"Подтягивания широким хватом",  MuscleGroup::BACK,  {MuscleGroup::BICEPS},                         4,5,12, false,false,false,false,
     "Если < 5 повт. — используйте петлю или гравитрон.",
     "Добавьте отягощение на пояс, когда выполните 12 повт. во всех подходах."},
    {"Тяга штанги в наклоне",        MuscleGroup::BACK,  {MuscleGroup::BICEPS},                         4,6,10, true,false,false,false,
     "Спина параллельна полу, нейтральный позвоночник. ~40–50% от жима лёжа.",
     "Прибавляйте 2.5 кг каждые 1–2 недели при сохранении техники."},
    {"Тяга гантели одной рукой",     MuscleGroup::BACK,  {MuscleGroup::BICEPS},                         3,8,12, false,false,true,false,
     "Опирайтесь коленом о скамью. Спина горизонтальна.",
     "Прибавляйте 1–2 кг к гантели при достижении верхней границы."},
    {"Тяга верхнего блока",          MuscleGroup::BACK,  {MuscleGroup::BICEPS},                         4,8,12, false,true,false,false,
     "Широкий хват, тяните к верхней части груди. Начните с 60% веса тела.",
     "Увеличивайте вес на 1 позицию стека каждые 1–2 недели."},
    {"Тяга горизонтального блока",   MuscleGroup::BACK,  {MuscleGroup::BICEPS},                         3,10,12,false,true,false,false,
     "Спина прямая, тяните к животу. Не отклоняйтесь назад.",
     "Увеличивайте вес на 1 позицию стека раз в 2 недели."},
    {"Гиперэкстензия",               MuscleGroup::BACK,  {MuscleGroup::GLUTES},                         3,12,20,false,false,false,false,
     "Без веса или с лёгким блином. Фокус на разгибателях спины.",
     "Добавьте блин 5 кг, когда выполните 20 повт. без усилия."},
    {"Становая тяга",                MuscleGroup::BACK,  {MuscleGroup::LEGS,MuscleGroup::GLUTES},        4,4,8,  true,false,false,false,
     "Нейтральный позвоночник, гриф вдоль голени. Начните с 70–80% рабочего веса в приседе.",
     "Прогрессия 5 кг каждые 1–2 недели. Самое важное — не округлять спину."},
 
    // ── ПЛЕЧИ ───────────────────────────────────────────────────────────────────
    {"Жим штанги стоя (воен. жим)",  MuscleGroup::SHOULDERS,{MuscleGroup::TRICEPS},                     4,6,10, true,false,false,false,
     "Ноги на ширине плеч, жмите строго вертикально. ~40% от жима лёжа.",
     "Прогрессия 2.5 кг каждые 1–2 недели."},
    {"Жим гантелей сидя",            MuscleGroup::SHOULDERS,{MuscleGroup::TRICEPS},                     3,8,12, false,false,true,false,
     "Локти на уровне плеч. Не прогибайте поясницу.",
     "Прибавляйте 1–2 кг к гантели каждые 2 недели."},
    {"Разводка гантелей стоя",       MuscleGroup::SHOULDERS,{},                                         3,12,15,false,false,true,false,
     "Лёгкий вес — изоляция среднего пучка. Подъём строго до параллели.",
     "Увеличивайте на 0.5–1 кг каждые 2–3 недели."},
    {"Обратная разводка гантелей",   MuscleGroup::SHOULDERS,{MuscleGroup::BACK},                        3,12,15,false,false,true,false,
     "Наклон вперёд ~45°, лёгкий вес, контролируемое движение. Задний пучок.",
     "Увеличивайте на 1 кг каждые 2–3 недели."},
    {"Тяга штанги к подбородку",     MuscleGroup::SHOULDERS,{MuscleGroup::BICEPS},                      3,10,12,true,false,false,false,
     "Широкий хват, тяните локти вверх до уровня подбородка.",
     "Прогрессия 2.5 кг раз в 2 недели."},
    {"Жим Арнольда",                 MuscleGroup::SHOULDERS,{MuscleGroup::TRICEPS},                     3,10,12,false,false,true,false,
     "Начало — ладони к себе, поворот в процессе жима. Задействует все пучки.",
     "Прибавляйте 1–2 кг к гантели раз в 2 недели."},
 
    // ── БИЦЕПС ──────────────────────────────────────────────────────────────────
    {"Подъём штанги на бицепс стоя", MuscleGroup::BICEPS, {},                                           3,8,12, true,false,false,false,
     "Локти прижаты к корпусу. Не раскачивайтесь.",
     "Прогрессия 2.5 кг каждые 2 недели."},
    {"Подъём гантелей попеременно",  MuscleGroup::BICEPS, {},                                           3,10,12,false,false,true,false,
     "Супинируйте кисть в верхней точке — пиковое сокращение.",
     "Прибавляйте 1 кг к гантели раз в 2 недели."},
    {"Концентрированные сгибания",   MuscleGroup::BICEPS, {},                                           3,12,15,false,false,true,false,
     "Локоть упирается во внутреннюю сторону бедра. Полная изоляция.",
     "Прогрессируйте медленно: 0.5–1 кг раз в 3 недели."},
    {"Подтягивания обратным хватом", MuscleGroup::BICEPS, {MuscleGroup::BACK},                          3,6,12, false,false,false,false,
     "Ладони на себя, хват чуть уже плеч.",
     "Добавьте отягощение при 12 повт. во всех подходах."},
    {"Сгибания на блоке стоя",       MuscleGroup::BICEPS, {},                                           3,12,15,false,true,false,false,
     "Постоянное натяжение на всей траектории — преимущество блока.",
     "Увеличивайте на 1 позицию стека раз в 2 недели."},
 
    // ── ТРИЦЕПС ─────────────────────────────────────────────────────────────────
    {"Жим штанги узким хватом",      MuscleGroup::TRICEPS,{MuscleGroup::CHEST},                         3,8,12, true,false,false,false,
     "Хват чуть уже плеч. Локти у корпуса.",
     "Прогрессия 2.5 кг каждые 2 недели."},
    {"Отжимания на брусьях (трицепс)",MuscleGroup::TRICEPS,{MuscleGroup::CHEST},                        3,8,15, false,false,false,false,
     "Корпус вертикальный, локти смотрят назад.",
     "Добавьте отягощение при 15 повт. во всех подходах."},
    {"Разгибание гантели за головой",MuscleGroup::TRICEPS,{},                                           3,10,15,false,false,true,false,
     "Локоть смотрит строго вверх. Медленное опускание.",
     "Прибавляйте 1 кг каждые 2–3 недели."},
    {"Разгибание на блоке",          MuscleGroup::TRICEPS,{},                                           3,12,15,false,true,false,false,
     "Фиксируйте локти у корпуса. Полное разгибание в нижней точке.",
     "Увеличивайте на 1 позицию стека раз в 2 недели."},
    {"Французский жим со штангой",   MuscleGroup::TRICEPS,{},                                           3,8,12, true,false,false,false,
     "Лёжа, опускайте гриф ко лбу. Локти строго вертикально.",
     "Прогрессия 2.5 кг раз в 2–3 недели."},
 
    // ── ПРЕДПЛЕЧЬЯ ──────────────────────────────────────────────────────────────
    {"Сгибания запястий со штангой", MuscleGroup::FOREARMS,{},                                          3,15,20,true,false,false,false,
     "Сидя, предплечья на бёдрах, хват снизу. Лёгкий вес, полная амплитуда.",
     "Добавляйте 2.5 кг раз в 3 недели."},
    {"Обратные сгибания запястий",   MuscleGroup::FOREARMS,{},                                          3,15,20,true,false,false,false,
     "Хват сверху. Прорабатывает разгибатели — восстанавливает баланс.",
     "Прогрессия 2.5 кг раз в 3 недели."},
    {"Сгибания запястий с гантелями",MuscleGroup::FOREARMS,{},                                          3,15,20,false,false,true,false,
     "Сидя, предплечья на бёдрах. Можно чередовать хват.",
     "Прибавляйте 1 кг к гантели раз в 3 недели."},
    {"Удержание блинов (пинч-гриф)", MuscleGroup::FOREARMS,{},                                          3,20,40,false,false,false,false,
     "Секунды вместо повторений. Берите два блина по 10 кг щипковым хватом.",
     "Увеличивайте время удержания на 5 сек каждую неделю."},
    {"Вращения запястий с гантелей", MuscleGroup::FOREARMS,{},                                          3,15,20,false,false,true,false,
     "Предплечье зафиксировано. Вращение только кистью.",
     "Прибавляйте 0.5–1 кг к гантели раз в 3 недели."},
 
    // ── НОГИ ────────────────────────────────────────────────────────────────────
    {"Приседания со штангой",        MuscleGroup::LEGS,  {MuscleGroup::GLUTES},                         4,6,10, true,false,false,false,
     "Спина прямая, колени над носками. Начните с 60% жима лёжа.",
     "Прогрессия 5 кг каждые 1–2 недели — ноги сильнее верха."},
    {"Жим ногами в тренажёре",       MuscleGroup::LEGS,  {MuscleGroup::GLUTES},                         4,10,15,false,true,false,false,
     "Ноги чуть шире плеч. Не опускайте угол в колене ниже 90°.",
     "Увеличивайте вес на 5–10 кг при достижении верхней границы."},
    {"Выпады с гантелями",           MuscleGroup::LEGS,  {MuscleGroup::GLUTES},                         3,10,15,false,false,true,false,
     "Шаг вперёд — колено задней ноги почти касается пола.",
     "Прибавляйте 1–2 кг к гантели раз в 2 недели."},
    {"Румынская тяга со штангой",    MuscleGroup::LEGS,  {MuscleGroup::GLUTES,MuscleGroup::BACK},       3,8,12, true,false,false,false,
     "Бёдра назад, спина прямая. Почувствуйте растяжение бицепса бедра.",
     "Прогрессия 5 кг каждые 2 недели."},
    {"Разгибания ног в тренажёре",   MuscleGroup::LEGS,  {},                                            3,12,15,false,true,false,false,
     "Изоляция квадрицепса. Умеренный вес, задержка в верхней точке.",
     "Увеличивайте на 1 позицию стека раз в 2 недели."},
    {"Сгибания ног в тренажёре",     MuscleGroup::LEGS,  {},                                            3,12,15,false,true,false,false,
     "Изоляция бицепса бедра. Медленное возвращение.",
     "Прогрессируйте на 1 позицию стека раз в 2 недели."},
    {"Приседания с собственным весом",MuscleGroup::LEGS, {MuscleGroup::GLUTES},                         3,15,25,false,false,false,false,
     "Широкая постановка ног (сумо), носки развёрнуты. Глубокое приседание.",
     "Увеличивайте повторения или добавьте пульсации в нижней точке."},
 
    // ── ЯГОДИЦЫ ─────────────────────────────────────────────────────────────────
    {"Ягодичный мостик со штангой",  MuscleGroup::GLUTES,{MuscleGroup::LEGS},                           4,10,15,true,false,false,false,
     "Штанга на подушке на тазе. Пиковое сокращение в верхней точке.",
     "Прибавляйте 5 кг каждые 2 недели."},
    {"Отведение ноги в блоке",       MuscleGroup::GLUTES,{},                                            3,15,20,false,true,false,false,
     "Корпус слегка наклонён. Медленное контролируемое движение.",
     "Увеличивайте на 1 позицию стека раз в 2–3 недели."},
    {"Обратные выпады",              MuscleGroup::GLUTES,{MuscleGroup::LEGS},                           3,10,15,false,false,false,false,
     "Шаг назад, акцент на ягодичную мышцу опорной ноги.",
     "Добавьте гантели при уверенном выполнении с весом тела."},
 
    // ── ПРЕСС ───────────────────────────────────────────────────────────────────
    {"Скручивания лёжа",             MuscleGroup::ABS,   {},                                            3,15,25,false,false,false,false,
     "Не тяните шею руками. Фокус на сокращении пресса.",
     "Увеличивайте повторения или добавьте блин 5 кг на грудь."},
    {"Планка",                       MuscleGroup::ABS,   {MuscleGroup::BACK},                           3,30,60,false,false,false,false,
     "Тело — прямая линия, не проваливайте таз. Единица — секунды.",
     "Увеличивайте время на 5–10 сек каждую неделю. Цель — 2 мин."},
    {"Подъём ног лёжа",              MuscleGroup::ABS,   {},                                            3,10,20,false,false,false,false,
     "Поясница прижата к полу. Медленное опускание.",
     "Увеличивайте повторения или добавьте утяжелители на ноги."},
    {"Велосипед (скручивания)",      MuscleGroup::ABS,   {},                                            3,20,30,false,false,false,false,
     "Медленный темп, максимальная амплитуда поворота.",
     "Увеличивайте количество повторений."},
    {"Rollout с колёсиком",          MuscleGroup::ABS,   {MuscleGroup::BACK},                           3,6,12, false,false,false,false,
     "Медленный выкат, спина не прогибается.",
     "Увеличивайте амплитуду выката постепенно."},
 
    // ── ИКРЫ ────────────────────────────────────────────────────────────────────
    {"Подъём на носки в тренажёре",  MuscleGroup::CALVES,{},                                            4,15,20,false,true,false,false,
     "Полная амплитуда — максимальное опускание и подъём. Медленный темп.",
     "Увеличивайте на 1 позицию стека раз в 2 недели."},
    {"Подъём на носки со штангой",   MuscleGroup::CALVES,{},                                            4,15,20,true,false,false,false,
     "Штанга на плечах. Можно выполнять на ступеньке.",
     "Прибавляйте 5 кг каждые 2 недели."},
    {"Подъём на носки сидя",         MuscleGroup::CALVES,{},                                            3,15,25,false,true,false,false,
     "Акцент на камбаловидную мышцу. Отягощение на колени.",
     "Увеличивайте на 1 позицию стека раз в 2–3 недели."},
 
    // ── ФУНКЦИОНАЛЬНЫЕ (только PREMIUM) ─────────────────────────────────────────
    {"Махи гирей (kettlebell swing)", MuscleGroup::GLUTES,{MuscleGroup::BACK,MuscleGroup::LEGS},        4,15,20,false,false,false,true,
     "16–24 кг для мужчин, 8–16 кг для женщин. Мощный толчок бёдрами.",
     "Увеличивайте вес гири на 4 кг при уверенном выполнении."},
    {"Канатные волны",               MuscleGroup::SHOULDERS,{MuscleGroup::BACK,MuscleGroup::ABS},       3,20,30,false,false,false,true,
     "Поочерёдные или синхронные волны. Секунды вместо повторений.",
     "Увеличивайте время работы на 5 сек каждую неделю."},
    {"Бросок медбола об стену",      MuscleGroup::CHEST, {MuscleGroup::SHOULDERS,MuscleGroup::ABS},     3,10,15,false,false,false,true,
     "Взрывной бросок от груди. 4–6 кг для новичков.",
     "Увеличивайте вес мяча или добавляйте повторения."},
    };
}
 
// ════════════════════════════════════════════════════════════
//  Сплиты (детерминированные, зависят только от входных данных)
// ════════════════════════════════════════════════════════════
 
// Возвращает группы мышц для каждого тренировочного дня
static std::vector<std::vector<MuscleGroup>> makeSplit(int days, Goal goal, Gender gender) {
    (void)gender; // зарезервировано для будущих различий м/ж
 
    if (days == 2) {
        return {
            {MuscleGroup::CHEST,MuscleGroup::SHOULDERS,MuscleGroup::TRICEPS,MuscleGroup::ABS},
            {MuscleGroup::BACK, MuscleGroup::LEGS,MuscleGroup::BICEPS,MuscleGroup::CALVES},
        };
    }
    if (days == 3) {
        if (goal == Goal::MUSCLE_GAIN) {
            return {
                {MuscleGroup::CHEST,MuscleGroup::TRICEPS,MuscleGroup::SHOULDERS},
                {MuscleGroup::BACK, MuscleGroup::BICEPS, MuscleGroup::FOREARMS},
                {MuscleGroup::LEGS, MuscleGroup::GLUTES, MuscleGroup::ABS,MuscleGroup::CALVES},
            };
        } else {
            return {
                {MuscleGroup::LEGS, MuscleGroup::GLUTES, MuscleGroup::ABS},
                {MuscleGroup::BACK, MuscleGroup::SHOULDERS,MuscleGroup::BICEPS},
                {MuscleGroup::CHEST,MuscleGroup::TRICEPS,MuscleGroup::CALVES},
            };
        }
    }
    if (days == 4) {
        return {
            {MuscleGroup::CHEST,    MuscleGroup::TRICEPS},
            {MuscleGroup::BACK,     MuscleGroup::BICEPS,MuscleGroup::FOREARMS},
            {MuscleGroup::LEGS,     MuscleGroup::GLUTES},
            {MuscleGroup::SHOULDERS,MuscleGroup::ABS,MuscleGroup::CALVES},
        };
    }
    // 5 дней
    return {
        {MuscleGroup::CHEST,    MuscleGroup::TRICEPS},
        {MuscleGroup::BACK,     MuscleGroup::BICEPS},
        {MuscleGroup::LEGS,     MuscleGroup::GLUTES},
        {MuscleGroup::SHOULDERS,MuscleGroup::FOREARMS},
        {MuscleGroup::ABS,      MuscleGroup::CALVES},
    };
}
 
// ════════════════════════════════════════════════════════════
//  Генерация программы
// ════════════════════════════════════════════════════════════
 
WorkoutProgram generateProgram(const UserProfile& p) {
    WorkoutProgram prog;
    auto db = buildDB();
 
    // ── Количество тренировок в неделю ──────────────────────
    int days;
    if (p.preferredDaysPerWeek > 0) {
        days = p.preferredDaysPerWeek;
    } else {
        days = (p.experience == Experience::BEGINNER)    ? 3 :
               (p.experience == Experience::INTERMEDIATE) ? 4 : 5;
        // Жиросжигание — один дополнительный день для кардио-акцента, но не > 5
        if (p.goal == Goal::WEIGHT_LOSS && p.experience != Experience::BEGINNER)
            days = std::min(days + 1, 5);
    }
    prog.daysPerWeek = days;
 
    auto split = makeSplit(days, p.goal, p.gender);
 
    // ── Для каждого дня подбираем упражнения ────────────────
    for (int di = 0; di < (int)split.size(); ++di) {
        WorkoutDay wd;
        const auto& muscles = split[di];
 
        // Заголовок
        std::string title = "День " + std::to_string(di+1) + " — ";
        for (int i = 0; i < (int)muscles.size(); ++i) {
            if (i) title += " / ";
            title += mgName(muscles[i]);
        }
        wd.title = title;
 
        // Для каждой группы мышц в этом дне
        int totalSets = 0;
        for (MuscleGroup mg : muscles) {
            bool focus   = hasFocus(p, mg);
            int  wantEx  = focus ? 3 : 2; // приоритетная группа — 3 упр., остальные — 2
 
            // Фильтрация по залу
            std::vector<Exercise> cands;
            for (const auto& ex : db)
                if (ex.primaryMuscle == mg && fits(ex, p.gymQuality))
                    cands.push_back(ex);
 
            // Сортировка: составные вперёд (наличие штанги — приоритет при наборе)
            std::stable_sort(cands.begin(), cands.end(),
                [&](const Exercise& a, const Exercise& b) {
                    int sa = (a.needsBarbell?2:0) + (!a.needsMachine&&!a.needsDumbbells&&!a.needsBarbell?1:0);
                    int sb = (b.needsBarbell?2:0) + (!b.needsMachine&&!b.needsDumbbells&&!b.needsBarbell?1:0);
                    if (p.goal == Goal::WEIGHT_LOSS) { sa = -sa; sb = -sb; } // для похудения — лёгкие вперёд
                    return sa > sb;
                });
 
            int added = 0;
            for (auto ex : cands) {
                if (added >= wantEx) break;
 
                // Адаптация подходов/повторений под цель и опыт
                if (p.goal == Goal::MUSCLE_GAIN) {
                    ex.sets    = (p.experience == Experience::ADVANCED) ? 5 : 4;
                    ex.repsMin = (p.experience == Experience::BEGINNER)  ? 8 : 5;
                    ex.repsMax = (p.experience == Experience::BEGINNER)  ? 12 : 10;
                } else {
                    ex.sets    = 3;
                    ex.repsMin = 12;
                    ex.repsMax = 20;
                }
                totalSets += ex.sets;
                wd.exercises.push_back(ex);
                ++added;
            }
        }
 
        // Примерная длительность: ~3 мин на подход (разминка + отдых + сет)
        wd.estimatedMinutes = 15 + totalSets * 3;
        prog.days.push_back(wd);
    }
 
    // ── Общие советы (детерминированы целью) ────────────────
    if (p.goal == Goal::MUSCLE_GAIN) {
        prog.generalAdvice =
            "• Отдых между подходами: 2–3 мин для тяжёлых упражнений, 60–90 сек для изоляции.\n"
            "• Фиксируйте рабочие веса и повторения в дневнике.\n"
            "• Принцип прогрессии: верхний предел повторений во всех подходах — добавляйте вес.\n"
            "• Полноценный сон 7–9 ч — главный анаболический фактор.\n"
            "• Не меняйте программу чаще раза в 8–12 недель.";
        prog.nutritionAdvice =
            "• Калорийный профицит: +200–400 ккал/день.\n"
            "• Белок: 1.6–2.2 г на кг веса тела.\n"
            "• Углеводы: 4–6 г/кг — основной источник энергии для тренировок.\n"
            "• Вода: минимум 30 мл на кг веса в день.";
    } else {
        prog.generalAdvice =
            "• Отдых между подходами: 45–60 сек — это усиливает жиросжигание.\n"
            "• 20–30 мин кардио умеренной интенсивности после силовой или в отдельные дни.\n"
            "• Сохраняйте технику даже при усталости — лучше снизить вес.\n"
            "• Ведите дневник тренировок.";
        prog.nutritionAdvice =
            "• Дефицит калорий: 300–500 ккал/день (не более).\n"
            "• Белок: 2.0–2.4 г/кг — сохраняет мышцы на дефиците.\n"
            "• Минимизируйте быстрые углеводы и добавленный сахар.\n"
            "• Вода: 35–40 мл на кг веса в день.";
    }
 
    prog.programSignature = serializeProgram(prog);
    return prog;
}
 
// ════════════════════════════════════════════════════════════
//  Вывод программы
// ════════════════════════════════════════════════════════════
 
void printProgram(const WorkoutProgram& prog) {
    std::cout << "\n╔══════════════════════════════════════════════════════════╗\n";
    std::cout <<   "║             ВАША ПРОГРАММА ТРЕНИРОВОК                   ║\n";
    std::cout <<   "╚══════════════════════════════════════════════════════════╝\n";
    std::cout << "\nТренировок в неделю: " << prog.daysPerWeek << "\n\n";
 
    for (const auto& day : prog.days) {
        // Шапка дня
        std::cout << "┌──────────────────────────────────────────────────────────┐\n";
        std::cout << "│ " << day.title << "\n";
        std::cout << "│ Примерная длительность: ~" << day.estimatedMinutes << " мин\n";
        std::cout << "├──────────────────────────────────────────────────────────┤\n";
 
        for (int i = 0; i < (int)day.exercises.size(); ++i) {
            const auto& ex = day.exercises[i];
            std::cout << "│\n";
            std::cout << "│  " << (i+1) << ". " << ex.name << "\n";
            std::cout << "│     Подходы × Повторения: " << ex.sets
                      << " × " << ex.repsMin << "–" << ex.repsMax;
            // Планка — секунды
            if (ex.name.find("Планка") != std::string::npos ||
                ex.name.find("Удержание") != std::string::npos)
                std::cout << " сек";
            std::cout << "\n";
            std::cout << "│     Подбор веса:  " << ex.weightAdvice << "\n";
            std::cout << "│     Прогрессия:   " << ex.progressionTip << "\n";
        }
        std::cout << "│\n";
        std::cout << "└──────────────────────────────────────────────────────────┘\n\n";
    }
 
    std::cout << "══ Общие рекомендации ═════════════════════════════════════\n"
              << prog.generalAdvice << "\n\n";
    std::cout << "══ Питание ════════════════════════════════════════════════\n"
              << prog.nutritionAdvice << "\n\n";
    std::cout << "══ КОД ПРОГРАММЫ (сохраните для отслеживания прогресса) ══\n";
    std::cout << ">>> НАЧАЛО КОДА <<<\n";
    std::cout << prog.programSignature << "\n";
    std::cout << ">>> КОНЕЦ КОДА <<<\n\n";
}
 
// ════════════════════════════════════════════════════════════
//  Сериализация / десериализация
// ════════════════════════════════════════════════════════════
 
std::string serializeProgram(const WorkoutProgram& prog) {
    std::ostringstream oss;
    oss << "V2|DPW=" << prog.daysPerWeek << "|DAYS=" << prog.days.size() << "|";
    for (const auto& day : prog.days) {
        oss << "DAY[" << day.title << "|" << day.estimatedMinutes << "]EX=";
        for (const auto& ex : day.exercises)
            oss << ex.name << ";" << ex.sets << ";" << ex.repsMin << ";" << ex.repsMax << "/";
        oss << "|";
    }
    return oss.str();
}
 
bool deserializeProgram(const std::string& data, WorkoutProgram& prog) {
    if (data.find("V2|") == std::string::npos ||
        data.find("DPW=") == std::string::npos ||
        data.find("DAY[") == std::string::npos)
        return false;
 
    prog = WorkoutProgram();
    try {
        // DPW
        auto dpwPos = data.find("DPW=");
        prog.daysPerWeek = std::stoi(data.substr(dpwPos + 4));
 
        // Дни
        size_t pos = 0;
        while ((pos = data.find("DAY[", pos)) != std::string::npos) {
            size_t titleEnd = data.find(']', pos);
            if (titleEnd == std::string::npos) return false;
            std::string inner = data.substr(pos + 4, titleEnd - pos - 4);
 
            WorkoutDay wd;
            auto sep = inner.find('|');
            if (sep == std::string::npos) {
                wd.title = inner;
                wd.estimatedMinutes = 60;
            } else {
                wd.title = inner.substr(0, sep);
                wd.estimatedMinutes = std::stoi(inner.substr(sep + 1));
            }
 
            size_t exStart = data.find("EX=", titleEnd);
            size_t exEnd   = data.find('|', exStart);
            std::string exBlock = data.substr(exStart + 3,
                exEnd == std::string::npos ? std::string::npos : exEnd - exStart - 3);
 
            std::istringstream ss(exBlock);
            std::string tok;
            while (std::getline(ss, tok, '/')) {
                if (tok.empty()) continue;
                std::istringstream es(tok);
                std::string name, sS, rMinS, rMaxS;
                std::getline(es, name, ';');
                std::getline(es, sS,   ';');
                std::getline(es, rMinS,';');
                std::getline(es, rMaxS,';');
                if (name.empty()) continue;
                Exercise ex{};
                ex.name    = name;
                ex.sets    = std::stoi(sS);
                ex.repsMin = std::stoi(rMinS);
                ex.repsMax = std::stoi(rMaxS);
                wd.exercises.push_back(ex);
            }
            prog.days.push_back(wd);
            pos = titleEnd;
        }
    } catch (...) { return false; }
 
    return !prog.days.empty();
}
 
// ════════════════════════════════════════════════════════════
//  Анализ прогресса и корректировка
// ════════════════════════════════════════════════════════════
 
bool analyzeAndAdjustProgram(const ProgressData& pd,
                              WorkoutProgram& program,
                              const UserProfile& profile)
{
    std::cout << "\n─── Анализ прогресса ───────────────────────────────────\n";
 
    float weightDelta  = pd.currentWeight - pd.startWeight;
    float weeksF       = static_cast<float>(pd.weeksPassed);
    float weeklyChange = (weeksF > 0) ? (weightDelta / weeksF) : 0.0f;
 
    float avgStrength = 0.0f;
    if (!pd.strengthProgress.empty()) {
        for (const auto& kv : pd.strengthProgress) avgStrength += kv.second;
        avgStrength /= pd.strengthProgress.size();
    }
 
    // Ожидаемые показатели
    float expWeeklyGain = (pd.experience == Experience::BEGINNER)    ? 0.30f
                        : (pd.experience == Experience::INTERMEDIATE) ? 0.20f : 0.10f;
    float expWeeklyLoss = (pd.experience == Experience::BEGINNER)    ? 0.50f
                        : (pd.experience == Experience::INTERMEDIATE) ? 0.40f : 0.30f;
    float expStrength   = weeksF * ((pd.experience == Experience::BEGINNER)    ? 2.5f
                                  : (pd.experience == Experience::INTERMEDIATE) ? 1.5f : 1.0f);
 
    bool problem = false;
 
    if (pd.goal == Goal::MUSCLE_GAIN) {
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "  Набор веса:     " << weightDelta << " кг за " << pd.weeksPassed << " нед. ";
        if (weeklyChange < expWeeklyGain * 0.5f)  { std::cout << "[МЕДЛЕННО]\n"; problem = true; }
        else if (weeklyChange > expWeeklyGain*2.0f){ std::cout << "[СЛИШКОМ БЫСТРО — возможен жир]\n"; problem = true; }
        else                                        { std::cout << "[ХОРОШО]\n"; }
 
        std::cout << "  Рост силы (avg):+" << avgStrength << " кг  ";
        if (avgStrength < expStrength * 0.3f) { std::cout << "[СЛАБЫЙ ПРОГРЕСС]\n"; problem = true; }
        else                                   { std::cout << "[ОК]\n"; }
    } else {
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "  Снижение веса:  " << std::abs(weightDelta) << " кг за " << pd.weeksPassed << " нед. ";
        if (weeklyChange > -expWeeklyLoss*0.3f) { std::cout << "[МЕДЛЕННО]\n"; problem = true; }
        else if (weeklyChange < -1.2f)           { std::cout << "[СЛИШКОМ БЫСТРО — риск потери мышц]\n"; problem = true; }
        else                                     { std::cout << "[ХОРОШО]\n"; }
    }
 
    if (!problem) {
        std::cout << "\n✓ Программа работает отлично! Продолжайте в том же духе.\n";
        return false;
    }
 
    bool followed = inputYesNo("\nВы соблюдали все тренировки и упражнения строго по программе?");
    if (!followed) {
        std::cout << "\n[i] Причина — нарушение плана. Программа остаётся прежней.\n"
                     "    Постарайтесь строго придерживаться плана в ближайшие недели.\n";
        return false;
    }
 
    std::cout << "\n[i] Корректирую программу...\n";
    bool changed = false;
 
    if (pd.goal == Goal::MUSCLE_GAIN) {
        if (weeklyChange < expWeeklyGain * 0.5f || avgStrength < expStrength * 0.3f) {
            for (auto& day : program.days)
                for (auto& ex : day.exercises)
                    if (ex.sets < 5) { ++ex.sets; changed = true; }
            std::cout << "  → +1 подход к каждому упражнению.\n";
            std::cout << "  → Убедитесь в профиците калорий +300–400 ккал/день.\n";
        }
        if (avgStrength < expStrength * 0.3f) {
            for (auto& day : program.days)
                for (auto& ex : day.exercises) {
                    ex.repsMin = std::max(3, ex.repsMin - 2);
                    ex.repsMax = std::max(6, ex.repsMax - 2);
                    changed = true;
                }
            std::cout << "  → Диапазон повторений снижен для акцента на силу.\n";
        }
        if (weeklyChange > expWeeklyGain * 2.0f) {
            program.generalAdvice += "\n• ДОБАВЬТЕ: 15–20 мин кардио после каждой тренировки.";
            std::cout << "  → Рекомендовано кардио для контроля жира.\n";
            changed = true;
        }
    } else {
        if (weeklyChange > -expWeeklyLoss * 0.3f) {
            if (program.daysPerWeek < 5) {
                WorkoutDay cardio;
                cardio.title = "День " + std::to_string(program.days.size()+1) + " — Кардио / Пресс";
                cardio.estimatedMinutes = 45;
                cardio.exercises.push_back({"Планка",MuscleGroup::ABS,{},3,30,60,false,false,false,false,
                    "Прямая линия тела.","Увеличивайте время на 5 сек/нед."});
                cardio.exercises.push_back({"Подъём ног лёжа",MuscleGroup::ABS,{},3,10,20,false,false,false,false,
                    "Поясница прижата.","Увеличивайте повторения."});
                program.days.push_back(cardio);
                ++program.daysPerWeek;
                std::cout << "  → Добавлен кардио-день.\n";
            } else {
                program.generalAdvice += "\n• ДОБАВЬТЕ: 30 мин кардио 2 раза в неделю в дни отдыха.";
                std::cout << "  → Рекомендовано кардио в дни отдыха.\n";
            }
            changed = true;
        }
        if (weeklyChange < -1.2f) {
            for (auto& day : program.days)
                for (auto& ex : day.exercises)
                    if (ex.sets < 4) { ++ex.sets; changed = true; }
            program.nutritionAdvice += "\n• ВНИМАНИЕ: снижение слишком быстрое. Добавьте +150–200 ккал/день.";
            std::cout << "  → Увеличен объём для сохранения мышц; скорректировано питание.\n";
        }
    }
 
    if (changed) program.programSignature = serializeProgram(program);
    return changed;
}
