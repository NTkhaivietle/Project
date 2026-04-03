#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <stdexcept>
using namespace std;

// Thuật toán Kahn Topological Sort với tên môn học (chuỗi)
vector<string> sapXepTopo(const unordered_map<string, vector<string>>& doThi)
{
    // Tính bậc vào (indegree) cho từng môn
    unordered_map<string, int> bacVao;
    for (auto& node : doThi) {
        bacVao[node.first] = 0;
    }
    for (auto& node : doThi) {
        for (auto& neighbor : node.second) {
            bacVao[neighbor]++;
        }
    }

    // Hàng đợi các môn không có tiên quyết
    queue<string> q;
    for (auto& node : doThi) {
        if (bacVao[node.first] == 0) {
            q.push(node.first);
        }
    }

    vector<string> thuTu;

    while (!q.empty()) {
        string u = q.front();
        q.pop();
        thuTu.push_back(u);

        for (auto& v : doThi.at(u)) {
            bacVao[v]--;
            if (bacVao[v] == 0) {
                q.push(v);
            }
        }
    }

    if (thuTu.size() != doThi.size()) {
        throw invalid_argument("Phát hiện chu trình! Không thể sắp xếp topo.");
    }

    return thuTu;
}

int main() {
    cout << "=== Ứng dụng thuật toán Kahn trong lập kế hoạch học tập ===\n";

    int n;
    cout << "Nhập số lượng môn học: ";
    cin >> n;
    cin.ignore();

    unordered_map<string, vector<string>> doThi;
    vector<string> monHoc;

    cout << "Nhập tên các môn học:\n";
    for (int i = 0; i < n; i++) {
        string subject;
        getline(cin, subject);
        monHoc.push_back(subject);
        doThi[subject] = {};
    }

    int m;
    cout << "Nhập số lượng quan hệ tiên quyết (u -> v nghĩa là u phải học trước v): ";
    cin >> m;
    cin.ignore();

    cout << "Nhập từng quan hệ:\n";
    for (int i = 0; i < m; i++) {
        string u, v;
        cout << "Môn tiên quyết: ";
        getline(cin, u);
        cout << "Môn học sau: ";
        getline(cin, v);

        if (doThi.find(u) == doThi.end() || doThi.find(v) == doThi.end()) {
            cerr << "Quan hệ chứa môn học không tồn tại!\n";
            continue;
        }
        doThi[u].push_back(v);
    }

    try {
        vector<string> topo = sapXepTopo(doThi);
        cout << "\nThứ tự học hợp lệ:\n";
        for (auto& s : topo) cout << s << " -> ";
        cout << "Hoàn thành\n";
    } catch (const invalid_argument& e) {
        cout << e.what() << "\n";
    }

    return 0;
}
