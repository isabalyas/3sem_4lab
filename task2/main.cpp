#include "datesearch.h"
#include <limits>

void printMenu() {
    std::cout << "\n=== ПОИСК ДАТ В ДИАПАЗОНЕ ===\n";
    std::cout << "1. Сгенерировать случайные даты\n";
    std::cout << "2. Ввести даты вручную\n";
    std::cout << "3. Установить диапазон поиска\n";
    std::cout << "4. Выполнить однопоточный поиск\n";
    std::cout << "5. Выполнить многопоточный поиск\n";
    std::cout << "6. Выполнить асинхронный поиск\n";
    std::cout << "7. Выполнить все методы и сравнить\n";
    std::cout << "8. Очистить данные\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите действие: ";
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    DateRangeSearch searchEngine;
    DateStruct startDate(1, 1, 2000);
    DateStruct endDate(31, 12, 2024);
    bool dataLoaded = false;
    int choice;
    
    do {
        printMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1: {
                int count;
                std::cout << "Количество дат для генерации: ";
                std::cin >> count;
                
                if (count <= 0) break;
                
                searchEngine.generateRandomDates(count);
                dataLoaded = true;
                std::cout << "Сгенерировано " << count << " дат.\n";
                break;
            }
            
            case 2: {
                std::cout << "Количество дат: ";
                int count;
                std::cin >> count;
                
                if (count <= 0) break;
                
                std::vector<DateStruct> dates;
                dates.reserve(count);
                
                std::cout << "Введите даты (ДД.ММ.ГГГГ):\n";
                for (int i = 0; i < count; ++i) {
                    DateStruct dt;
                    std::cout << "Дата " << (i + 1) << ": ";
                    std::cin >> dt;
                    
                    if (!dt.isValid()) {
                        std::cout << "Некорректная дата\n";
                        --i;
                        continue;
                    }
                    
                    dates.push_back(dt);
                }
                
                searchEngine.setDates(dates);
                dataLoaded = true;
                std::cout << "Даты загружены.\n";
                break;
            }
            
            case 3: {
                std::cout << "Начальная дата (ДД.ММ.ГГГГ): ";
                std::cin >> startDate;
                
                std::cout << "Конечная дата (ДД.ММ.ГГГГ): ";
                std::cin >> endDate;
                
                if (!startDate.isValid() || !endDate.isValid()) {
                    std::cout << "Некорректная дата\n";
                    clearInput();
                    break;
                }
                
                std::cout << "Диапазон: " << startDate << " - " << endDate << "\n";
                break;
            }
            
            case 4: {
                if (!dataLoaded) {
                    std::cout << "Сначала загрузите данные\n";
                    break;
                }
                
                auto [results, time] = searchEngine.searchSingleThreaded(startDate, endDate);
                std::cout << "Однопоточный поиск: " << time << " мс, найдено: " << results.size() << "\n";
                break;
            }
            
            case 5: {
                if (!dataLoaded) {
                    std::cout << "Сначала загрузите данные\n";
                    break;
                }
                
                int numThreads = std::thread::hardware_concurrency();
                std::cout << "Использовать " << numThreads << " потоков? (y/n): ";
                char answer;
                std::cin >> answer;
                
                if (answer == 'n' || answer == 'N') {
                    std::cout << "Количество потоков: ";
                    std::cin >> numThreads;
                }
                
                auto [results, time] = searchEngine.searchMultiThreaded(startDate, endDate, numThreads);
                std::cout << "Многопоточный поиск: " << time << " мс, найдено: " << results.size() << "\n";
                break;
            }
            
            case 6: {
                if (!dataLoaded) {
                    std::cout << "Сначала загрузите данные\n";
                    break;
                }
                
                int numThreads = std::thread::hardware_concurrency();
                std::cout << "Использовать " << numThreads << " потоков? (y/n): ";
                char answer;
                std::cin >> answer;
                
                if (answer == 'n' || answer == 'N') {
                    std::cout << "Количество потоков: ";
                    std::cin >> numThreads;
                }
                
                auto [results, time] = searchEngine.searchAsync(startDate, endDate, numThreads);
                std::cout << "Асинхронный поиск: " << time << " мс, найдено: " << results.size() << "\n";
                break;
            }
            
            case 7: {
                if (!dataLoaded) {
                    std::cout << "Сначала загрузите данные\n";
                    break;
                }
                
                int numThreads = std::thread::hardware_concurrency();
                
                auto [results1, time1] = searchEngine.searchSingleThreaded(startDate, endDate);
                auto [results2, time2] = searchEngine.searchMultiThreaded(startDate, endDate, numThreads);
                auto [results3, time3] = searchEngine.searchAsync(startDate, endDate, numThreads);
                
                DateRangeSearch::printResults(results1, time1, time2, time3);
                break;
            }
            
            case 8: {
                searchEngine.setDates({});
                dataLoaded = false;
                std::cout << "Данные очищены\n";
                break;
            }
            
            case 0:
                std::cout << "Выход\n";
                break;
                
            default:
                std::cout << "Некорректный выбор\n";
                clearInput();
                break;
        }
        
    } while (choice != 0);
    
    return 0;
}