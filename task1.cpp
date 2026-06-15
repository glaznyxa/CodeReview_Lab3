#include <iostream>
#include <string>
#include <string_view>
#include <random>
#include <limits>
#include <clocale>

// TOFIX:
// 1. PascalCase у переменных, функций
// 2. Префикс _ у параметров функций
// 3. фигурные скобки в выражениях 

// // Используем string_view для хранения базовых наборов (без копирования памяти)
// constexpr std::string_view LOWERCASE = "abcdefghijklmnopqrstuvwxyz";
// constexpr std::string_view UPPERCASE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
// constexpr std::string_view DIGITS = "0123456789";
// constexpr std::string_view SYMBOLS = "!@#$%^&*()-_=+[]{}|;:',.<>/?";

// std::string generate_password(int level) {
//     // Пулы создаются один раз при первом вызове и переиспользуются
//     static const std::string pool_easy = std::string(LOWERCASE) + std::string(DIGITS);
//     static const std::string pool_medium = pool_easy + std::string(UPPERCASE);
//     static const std::string pool_hard = pool_medium + std::string(SYMBOLS);

//     const std::string* selected_pool = nullptr;
//     size_t length = 0;

//     switch (level) {
//         case 1:
//             selected_pool = &pool_easy;
//             length = 8;
//             break;
//         case 2:
//             selected_pool = &pool_medium;
//             length = 12;
//             break;
//         case 3:
//             selected_pool = &pool_hard;
//             length = 16;
//             break;
//         default:
//             return "";
//     }

//     // Статические PRNG инициализируются единожды. Это быстро и экономит ресурсы.
//     static std::random_device rd;
//     static std::mt19937 gen(rd());
    
//     // Настраиваем распределение под размер выбранного пула символов
//     std::uniform_int_distribution<size_t> dist(0, selected_pool->size() - 1);

//     std::string password;
//     password.reserve(length); // Выделяем память один раз, избегая реаллокаций в цикле

//     for (size_t i = 0; i < length; ++i) {
//         password += (*selected_pool)[dist(gen)];
//     }

//     return password;
// }

// int main() {
//     // Настройка кодировки для корректного отображения кириллицы
//     std::setlocale(LC_ALL, "ru_RU.UTF-8"); 
    
//     int choice = 0;

//     while (true) {
//         std::cout << "===========================================\n";
//         std::cout << "         ГЕНЕРАТОР НАДЕЖНЫХ ПАРОЛЕЙ        \n";
//         std::cout << "===========================================\n";
//         std::cout << "Выберите уровень сложности:\n";
//         std::cout << "1. Легкий  (8 символов: строчные буквы + цифры)\n";
//         std::cout << "2. Средний (12 символов: строчные/прописные буквы + цифры)\n";
//         std::cout << "3. Тяжелый (16 символов: буквы в обоих регистрах + цифры + спецсимволы)\n";
//         std::cout << "0. Выход из программы\n";
//         std::cout << "-------------------------------------------\n";
//         std::cout << "Ваш выбор: ";

//         // ЗАЩИТА: Проверка на корректность ввода (если пользователь ввел буквы вместо цифры)
//         if (!(std::cin >> choice)) {
//             std::cout << "\n[Ошибка] Введите корректное число!\n\n";
//             std::cin.clear(); // Сбрасываем флаг ошибки cin
//             std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Очищаем буфер
//             continue;
//         }

//         if (choice == 0) {
//             std::cout << "\nПрограмма завершена. Надежных вам аккаунтов!\n";
//             break;
//         }

//         if (choice < 1 || choice > 3) {
//             std::cout << "\n[Ошибка] Пожалуйста, выберите пункт от 1 до 3.\n\n";
//             continue;
//         }

//         std::string password = generate_password(choice);
//         std::cout << "\n[Успех] Ваш новый пароль: " << password << "\n\n";
//     }

//     return 0;
// }

constexpr std::string_view Lowercase = "abcdefghijklmnopqrstuvwxyz";
constexpr std::string_view Uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
constexpr std::string_view Digits = "0123456789";
constexpr std::string_view Symbols = "!@#$%^&*()-_=+[]{}|;:',.<>/?";

std::string GeneratePassword(int _Level) {
    static const std::string PoolEasy = std::string(Lowercase) + std::string(Digits); 
    static const std::string PoolMedium = PoolEasy + std::string(Uppercase);
    static const std::string PoolHard = PoolMedium + std::string(Symbols);

    const std::string* SelectedPool = nullptr;
    size_t Length = 0;

    switch (_Level) {
        case 1: {
            SelectedPool = &PoolEasy;
            Length = 8;
            break;
        }
        case 2: {
            SelectedPool = &PoolMedium;
            Length = 12;
            break;
        }
        case 3: {
            SelectedPool = &PoolHard;
            Length = 16;
            break;
        }
        default: {
            return "";
        }
    }


    static std::random_device Rd;
    static std::mt19937 Gen(Rd());
    
    std::uniform_int_distribution<size_t> Dist(0, SelectedPool->size() - 1);

    std::string Password;
    Password.reserve(Length); 

    size_t I = 0;
    for (I = 0; I < Length; ++I) {
        Password += (*SelectedPool)[Dist(Gen)];
    }

    return Password;
}

int main() {
    std::setlocale(LC_ALL, "ru_RU.UTF-8"); 
    
    int Choice = 0;

    while (true) {
        std::cout << "===========================================\n";
        std::cout << "         ГЕНЕРАТОР НАДЕЖНЫХ ПАРОЛЕЙ        \n";
        std::cout << "===========================================\n";
        std::cout << "Выберите уровень сложности:\n";
        std::cout << "1. Легкий  (8 символов: строчные буквы + цифры)\n";
        std::cout << "2. Средний (12 символов: строчные/прописные буквы + цифры)\n";
        std::cout << "3. Тяжелый (16 символов: буквы в обоих регистрах + цифры + спецсимволы)\n";
        std::cout << "0. Выход из программы\n";
        std::cout << "-------------------------------------------\n";
        std::cout << "Ваш выбор: ";

        if (!(std::cin >> Choice)) {
            std::cout << "\n[Ошибка] Введите корректное число!\n\n";
            std::cin.clear(); 
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
            continue;
        }

        if (Choice == 0) {
            std::cout << "\nПрограмма завершена. Надежных вам аккаунтов!\n";
            break;
        }

        if (Choice < 1 || Choice > 3) {
            std::cout << "\n[Ошибка] Пожалуйста, выберите пункт от 1 до 3.\n\n";
            continue;
        }

        std::string Password = GeneratePassword(Choice);
        std::cout << "\n[Успех] Ваш новый пароль: " << Password << "\n\n";
    }

    return 0;
}