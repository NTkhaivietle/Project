#pragma once
#include <string>
#include <vector>
#include <map>
#include <set>

struct MonHoc {
    std::string ten;
    int tinchi;
};

class KeHoachHocTap {
private:
    std::map<std::string, std::set<std::string>> graph;
    std::map<std::string, int> inDegree;

    std::map<std::string, MonHoc> monhocMap;

    int maxTerm = 0;
    int minCredit = 0;
    int maxCredit = 100;

public:
    void reset();

    void themmon(const std::string& tenmon, int tinchi);

    bool quanhephuthuoc(const std::string& monhoc, const std::string& tienquyet);

    bool tinhkhathi();

    std::vector<std::vector<std::string>> lichhocky();

    bool loadFromFile(const std::string& filename);

    // getter
    const std::map<std::string, MonHoc>& getMonHoc() const;
    const std::map<std::string, std::set<std::string>>& getGraph() const;

    int getMinCredit() const;
    int getMaxCredit() const;
    int getMaxTerm() const;
};