#pragma once
#include <string>
#include <vector>
#include <numeric>

struct Student {
    std::string name;
    std::string surname;
    std::vector<int> hw;
    int exam = 0;
    double finalGrade = 0.0;

    void calculateFinal() {
        double avg = 0.0;
        if (!hw.empty()) {
            double sum = std::accumulate(hw.begin(), hw.end(), 0.0);
            avg = sum / hw.size();
        }
        finalGrade = 0.4 * avg + 0.6 * exam;
    }
};

inline bool compareStudents(const Student& a, const Student& b) {
    return a.finalGrade > b.finalGrade;
}