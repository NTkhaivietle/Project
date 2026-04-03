#pragma once
#include <string>
#include <vector>
#include <map>
#include <set>

class KeHoachHocTap {
private:
    std::map<std::string, std::set<std::string>> graph;
    std::map<std::string, int> inDegree;
    std::set<std::string> danhsachmon;

public:
    void reset();

    void themmon(const std::string& tenmon);

    bool quanhephuthuoc(const std::string& monhoc, const std::string& tienquyet);

    bool tinhkhathi();

    std::vector<std::vector<std::string>> lichhocky();

    //thêm mới: load từ file
    bool loadFromFile(const std::string& filename);
};