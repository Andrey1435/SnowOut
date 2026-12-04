#ifndef STRINGS_H
#define STRINGS_H

namespace Str
{
    constexpr const char* GAME_TITLE = "SnowOut";

    constexpr const char* NEW_GAME = "Нова гра";
    constexpr const char* CONTINUE = "Продовжити";
    constexpr const char* EXIT = "Вихід";

    constexpr const char* PAUSE = "Пауза";
    constexpr const char* VICTORY = "ВИ ВИЖИЛИ!";
    constexpr const char* TO_MAIN_MENU = "У головне меню";

    constexpr const char* HINT_BREAK_WALL = "E — розбити лід";
    constexpr const char* HINT_NEED_AXE = "Потрібен льодоруб";
    constexpr const char* HINT_CLIMB = "W/S — лізти, A/D — злізти";
    constexpr const char* HINT_NEED_CRAMPONS = "Потрібні кішки, щоб лізти";
    constexpr const char* HINT_ENTER_CAR = "E — сісти в машину";
    constexpr const char* HINT_NEED_FUEL = "Потрібне пальне";
    constexpr const char* HINT_DRIVING = "W/S — змінити смугу";

    constexpr const char* FOUND_AXE = "Знайдено: льодоруб";
    constexpr const char* FOUND_CRAMPONS = "Знайдено: кішки";
    constexpr const char* FOUND_FUEL = "Знайдено: каністра пального";
    constexpr const char* CAR_REFUELED = "Машину заправлено";
    constexpr const char* CAR_OUT_OF_FUEL = "Пальне закінчилося";

    constexpr const char* PROGRESS_SAVED = "Прогрес збережено";
    constexpr const char* HINT_PAUSE = u8"A - вліво, D - вправо, W - вгору\nShift - біг\nE - взаємодіяти\nEsc - пауза";
    constexpr const char* PAUSE_SYMBOL = "II";
    constexpr const char* RESUME_SYMBOL = u8"▶";
    constexpr const char* RESTART_SYMBOL = u8"↻";
    constexpr const char* RESTART = u8"Рестарт";
    constexpr const char* MAIN_MENU = u8"Головне меню";
    constexpr const char* CONFIRM = u8"Підтвердити";
    constexpr const char* CANCEL = u8"Скасувати";
    constexpr const char* LOST_PROGRESS = u8"Увесь прогрес після останньої точки збереження буде втрачено.";
    constexpr const char* MENU_SYMBOL = u8"⌂";
    constexpr const char* CONFIRM_SYMBOL = u8"✓";
    constexpr const char* CANCEL_SYMBOL = u8"×";
    constexpr const char* SAVE_FAILED = u8"Не вдалося зберегти прогрес";
}

#endif
