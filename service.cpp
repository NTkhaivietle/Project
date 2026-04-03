#include "service.h"
#include <queue>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

void KeHoachHocTap::reset() {
    graph.clear();
    inDegree.clear();
    danhsachmon.clear();
}

void KeHoachHocTap::themmon(const string& tenmon) {
    danhsachmon.insert(tenmon);
    if (graph.find(tenmon) == graph.end()) graph[tenmon] = {};
    if (inDegree.find(tenmon) == inDegree.end()) inDegree[tenmon] = 0;
}

bool KeHoachHocTap::quanhephuthuoc(const string& monhoc, const string& tienquyet) {
    if (danhsachmon.count(monhoc) == 0 || danhsachmon.count(tienquyet) == 0)
        return false;

    graph[tienquyet].insert(monhoc);
    inDegree[monhoc]++;
    return true;
}

bool KeHoachHocTap::tinhkhathi() {
    map<string, int> temp = inDegree;
    queue<string> q;

    for (auto& x : temp)
        if (x.second == 0) q.push(x.first);

    int count = 0;

    while (!q.empty()) {
        string u = q.front(); q.pop();
        count++;

        for (auto& v : graph[u]) {
            temp[v]--;
            if (temp[v] == 0) q.push(v);
        }
    }

    return count == danhsachmon.size();
}

vector<vector<string>> KeHoachHocTap::lichhocky() {
    vector<vector<string>> res;
    map<string, int> temp = inDegree;
    queue<string> q;

    for (auto& x : temp)
        if (x.second == 0) q.push(x.first);

    while (!q.empty()) {
        int n = q.size();
        vector<string> sem;

        for (int i = 0; i < n; i++) {
            string u = q.front(); q.pop();
            sem.push_back(u);

            for (auto& v : graph[u]) {
                temp[v]--;
                if (temp[v] == 0) q.push(v);
            }
        }
        res.push_back(sem);
    }

    return res;
}

bool KeHoachHocTap::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file) return false;

    reset();

    string line;
    int mode = 0; 
    // 1 = COURSES
    // 2 = RELATIONS
    // 3 = CONSTRAINTS

    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        // ===== SWITCH MODE =====
        if (line == "COURSES:") {
            mode = 1;
            continue;
        }
        else if (line == "RELATIONS:") {
            mode = 2;
            continue;
        }
        else if (line == "CONSTRAINTS:") {
            mode = 3;
            continue;
        }

        // ===== PARSE COURSES =====
        if (mode == 1) {
            // format: Ten|3
            size_t p = line.find("|");
            if (p == string::npos) continue;

            string name = line.substr(0, p);
            name.erase(0, name.find_first_not_of(" \t"));
            name.erase(name.find_last_not_of(" \t") + 1);

            themmon(name);
        }

        // ===== PARSE RELATIONS =====
        else if (mode == 2) {
            // format: A->B
            size_t p = line.find("->");
            if (p == string::npos) continue;

            string a = line.substr(0, p);
            string b = line.substr(p + 2);

            a.erase(0, a.find_first_not_of(" \t"));
            a.erase(a.find_last_not_of(" \t") + 1);
            b.erase(0, b.find_first_not_of(" \t"));
            b.erase(b.find_last_not_of(" \t") + 1);

            quanhephuthuoc(b, a); // ⚠️ nhớ đúng thứ tự
        }

        // ===== PARSE CONSTRAINTS (optional) =====
        else if (mode == 3) {
            // ví dụ: MAX_TERM=4
            // bạn có thể parse sau nếu cần
        }
    }

    return true;
}