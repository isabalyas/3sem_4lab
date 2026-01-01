#include "DateSearch.h"

bool DateStruct::isValid() const {
    if (year < 1 || month < 1 || month > 12 || day < 1) return false;
    
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (month == 2) {
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (isLeap) daysInMonth[1] = 29;
    }
    
    return day <= daysInMonth[month - 1];
}

std::chrono::system_clock::time_point DateStruct::toTimePoint() const {
    std::tm tm = {};
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    std::time_t tt = std::mktime(&tm);
    return std::chrono::system_clock::from_time_t(tt);
}

std::ostream& operator<<(std::ostream& os, const DateStruct& dt) {
    os << dt.day << "." << dt.month << "." << dt.year;
    return os;
}

std::istream& operator>>(std::istream& is, DateStruct& dt) {
    char dot1, dot2;
    is >> dt.day >> dot1 >> dt.month >> dot2 >> dt.year;
    return is;
}

DateRangeSearch::DateRangeSearch(const std::vector<DateStruct>& datesList) 
    : dates(datesList) {}

void DateRangeSearch::setDates(const std::vector<DateStruct>& datesList) {
    dates = datesList;
}

void DateRangeSearch::generateRandomDates(size_t count) {
    dates.clear();
    dates.reserve(count);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> yearDist(2000, 2024);
    std::uniform_int_distribution<> monthDist(1, 12);
    
    for (size_t i = 0; i < count; ++i) {
        int year = yearDist(gen);
        int month = monthDist(gen);
        
        int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (month == 2) {
            bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            daysInMonth[1] = isLeap ? 29 : 28;
        }
        
        std::uniform_int_distribution<> dayDist(1, daysInMonth[month - 1]);
        int day = dayDist(gen);
        
        dates.emplace_back(day, month, year);
    }
}

bool DateRangeSearch::isDateInRange(const DateStruct& date, 
                                   const DateStruct& startDate, 
                                   const DateStruct& endDate) const {
    auto dateTime = date.toTimePoint();
    auto startTime = startDate.toTimePoint();
    auto endTime = endDate.toTimePoint();
    
    return dateTime >= startTime && dateTime <= endTime;
}

std::vector<DateStruct> DateRangeSearch::processChunk(const std::vector<DateStruct>& chunk,
                                                const DateStruct& startDate,
                                                const DateStruct& endDate) const {
    std::vector<DateStruct> chunkResults;
    
    for (const auto& date : chunk) {
        if (isDateInRange(date, startDate, endDate)) {
            chunkResults.push_back(date);
        }
    }
    
    return chunkResults;
}

std::pair<std::vector<DateStruct>, long long> 
DateRangeSearch::searchSingleThreaded(const DateStruct& startDate, 
                                     const DateStruct& endDate) const {
    auto startTime = std::chrono::high_resolution_clock::now();
    
    std::vector<DateStruct> results;
    
    for (const auto& date : dates) {
        if (isDateInRange(date, startDate, endDate)) {
            results.push_back(date);
        }
    }
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
    
    return {results, duration};
}

std::pair<std::vector<DateStruct>, long long> 
DateRangeSearch::searchMultiThreaded(const DateStruct& startDate,
                                    const DateStruct& endDate,
                                    int numThreads) const {
    auto startTime = std::chrono::high_resolution_clock::now();
    
    std::vector<std::thread> threads;
    std::vector<std::vector<DateStruct>> threadResults(numThreads);
    std::vector<std::vector<DateStruct>> chunks(numThreads);
    
    size_t chunkSize = dates.size() / numThreads;
    for (int i = 0; i < numThreads; ++i) {
        size_t startIdx = i * chunkSize;
        size_t endIdx = (i == numThreads - 1) ? dates.size() : (i + 1) * chunkSize;
        
        chunks[i] = std::vector<DateStruct>(dates.begin() + startIdx, 
                                           dates.begin() + endIdx);
        
        threads.emplace_back([this, i, &chunks, &threadResults, &startDate, &endDate]() {
            threadResults[i] = processChunk(chunks[i], startDate, endDate);
        });
    }
    
    for (auto& t : threads) {
        if (t.joinable()) t.join();
    }
    
    std::vector<DateStruct> allResults;
    for (const auto& result : threadResults) {
        allResults.insert(allResults.end(), result.begin(), result.end());
    }
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
    
    return {allResults, duration};
}

std::pair<std::vector<DateStruct>, long long> 
DateRangeSearch::searchAsync(const DateStruct& startDate,
                           const DateStruct& endDate,
                           int numThreads) const {
    auto startTime = std::chrono::high_resolution_clock::now();
    
    std::vector<std::future<std::vector<DateStruct>>> futures;
    std::vector<std::vector<DateStruct>> chunks(numThreads);
    
    size_t chunkSize = dates.size() / numThreads;
    for (int i = 0; i < numThreads; ++i) {
        size_t startIdx = i * chunkSize;
        size_t endIdx = (i == numThreads - 1) ? dates.size() : (i + 1) * chunkSize;
        
        chunks[i] = std::vector<DateStruct>(dates.begin() + startIdx, 
                                           dates.begin() + endIdx);
        
        futures.push_back(std::async(std::launch::async, 
            [this, &chunks, i, &startDate, &endDate]() {
                return processChunk(chunks[i], startDate, endDate);
        }));
    }
    
    std::vector<DateStruct> allResults;
    for (auto& fut : futures) {
        auto chunkResult = fut.get();
        allResults.insert(allResults.end(), chunkResult.begin(), chunkResult.end());
    }
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
    
    return {allResults, duration};
}

void DateRangeSearch::printResults(const std::vector<DateStruct>& results,
                                  long long singleThreadTime,
                                  long long multiThreadTime,
                                  long long asyncTime) {
    std::cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===\n";
    std::cout << "Найдено дат: " << results.size() << "\n\n";
    
    if (!results.empty()) {
        std::cout << "Первые 10 найденных дат:\n";
        int count = std::min(10, (int)results.size());
        for (int i = 0; i < count; ++i) {
            std::cout << "  " << results[i] << "\n";
        }
        if (results.size() > 10) {
            std::cout << "  ... и еще " << results.size() - 10 << " дат\n";
        }
    }
    
    std::cout << "\n=== ВРЕМЯ ВЫПОЛНЕНИЯ ===\n";
    std::cout << "Однопоточный поиск: " << singleThreadTime << " мс\n";
    std::cout << "Многопоточный поиск (" << std::thread::hardware_concurrency() 
              << " потоков): " << multiThreadTime << " мс\n";
    std::cout << "Асинхронный поиск (" << std::thread::hardware_concurrency() 
              << " потоков): " << asyncTime << " мс\n";
    
    if (singleThreadTime > 0) {
        double speedupMulti = (double)singleThreadTime / multiThreadTime;
        double speedupAsync = (double)singleThreadTime / asyncTime;
        std::cout << "\n=== УСКОРЕНИЕ ===\n";
        std::cout << "Ускорение многопоточного метода: " << speedupMulti << "x\n";
        std::cout << "Ускорение асинхронного метода: " << speedupAsync << "x\n";
    }
}