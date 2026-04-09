#include "service.h"
#include <queue>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

void KeHoachHocTap::reset() {
    graph.clear();
    inDegree.clear();
    monhocMap.clear();
    maxTerm = 0;
    minCredit = 0;
    maxCredit = 100;
}

void KeHoachHocTap::themmon(const string& tenmon, int tinchi) {
    monhocMap[tenmon] = { tenmon, tinchi };

    if (graph.find(tenmon) == graph.end())
        graph[tenmon] = {};

    if (inDegree.find(tenmon) == inDegree.end())
        inDegree[tenmon] = 0;
}

bool KeHoachHocTap::quanhephuthuoc(const string& monhoc, const string& tienquyet) {
    if (monhocMap.count(monhoc) == 0 || monhocMap.count(tienquyet) == 0)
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

    return count == monhocMap.size();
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

    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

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

        if (mode == 1) {
            size_t p = line.find("|");
            if (p == string::npos) continue;

            string name = line.substr(0, p);
            int tinchi = stoi(line.substr(p + 1));

            // trim
            name.erase(0, name.find_first_not_of(" \t"));
            name.erase(name.find_last_not_of(" \t") + 1);

            themmon(name, tinchi);
        }
        else if (mode == 2) {
            size_t p = line.find("->");
            if (p == string::npos) continue;

            string a = line.substr(0, p);
            string b = line.substr(p + 2);

            a.erase(0, a.find_first_not_of(" \t"));
            a.erase(a.find_last_not_of(" \t") + 1);
            b.erase(0, b.find_first_not_of(" \t"));
            b.erase(b.find_last_not_of(" \t") + 1);

            quanhephuthuoc(b, a);
        }
        else if (mode == 3) {
            size_t p = line.find("=");
            if (p == string::npos) continue;

            string key = line.substr(0, p);
            string val = line.substr(p + 1);

            if (key == "MAX_TERM") maxTerm = stoi(val);
            else if (key == "MIN_CREDIT") minCredit = stoi(val);
            else if (key == "MAX_CREDIT") maxCredit = stoi(val);
        }
    }

    return true;
}

// ===== GETTER =====
const map<string, MonHoc>& KeHoachHocTap::getMonHoc() const {
    return monhocMap;
}

const map<string, set<string>>& KeHoachHocTap::getGraph() const {
    return graph;
}

int KeHoachHocTap::getMinCredit() const { return minCredit; }
int KeHoachHocTap::getMaxCredit() const { return maxCredit; }
int KeHoachHocTap::getMaxTerm() const { return maxTerm; }