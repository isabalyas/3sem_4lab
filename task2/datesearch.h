#ifndef DATE_SEARCH_H
#define DATE_SEARCH_H

#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <mutex>
#include <future>
#include <random>

struct DateStruct {
    int day;
    int month;
    int year;
    
    DateStruct() : day(1), month(1), year(2000) {}
    DateStruct(int d, int m, int y) : day(d), month(m), year(y) {}
    
    bool isValid() const;
    std::chrono::system_clock::time_point toTimePoint() const;
    
    friend std::ostream& operator<<(std::ostream& os, const DateStruct& dt);
    friend std::istream& operator>>(std::istream& is, DateStruct& dt);
};

class DateRangeSearch {
private:
    std::vector<DateStruct> dates;
    
    bool isDateInRange(const DateStruct& date, 
                      const DateStruct& startDate, 
                      const DateStruct& endDate) const;
    
    std::vector<DateStruct> processChunk(const std::vector<DateStruct>& chunk,
                                        const DateStruct& startDate,
                                        const DateStruct& endDate) const;

public:
    DateRangeSearch() = default;
    explicit DateRangeSearch(const std::vector<DateStruct>& datesList);
    
    void setDates(const std::vector<DateStruct>& datesList);
    void generateRandomDates(size_t count);
    
    std::pair<std::vector<DateStruct>, long long> 
    searchSingleThreaded(const DateStruct& startDate, 
                        const DateStruct& endDate) const;
    
    std::pair<std::vector<DateStruct>, long long> 
    searchMultiThreaded(const DateStruct& startDate,
                       const DateStruct& endDate,
                       int numThreads) const;
    
    std::pair<std::vector<DateStruct>, long long> 
    searchAsync(const DateStruct& startDate,
               const DateStruct& endDate,
               int numThreads) const;
    
    static void printResults(const std::vector<DateStruct>& results,
                            long long singleThreadTime,
                            long long multiThreadTime,
                            long long asyncTime);
};

#endif