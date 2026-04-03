#include <windows.h>
#include <iostream> 
#include <vector> 
#include <queue> 
#include <map> 
#include <set> 
#include <string> 
#include <sstream>

using namespace std;

// ============================================================
// 1. LOGIC THUẬT TOÁN (GIỮ NGUYÊN TỪ CODE CỦA BẠN)
// ============================================================
class KeHoachHocTap {
private:
    map<string, set<string>> graph;
    map<string, int> inDegree;
    set<string> danhsachmon;
public:
    void themmon(const string& tenmon) {
        danhsachmon.insert(tenmon);
        if (graph.find(tenmon) == graph.end()) graph[tenmon] = set<string>();
        if (inDegree.find(tenmon) == inDegree.end()) inDegree[tenmon] = 0;
    }
    bool quanhephuthuoc(const string& monhoc, const string& tienquyet) {
        if (danhsachmon.find(monhoc) == danhsachmon.end() || danhsachmon.find(tienquyet) == danhsachmon.end()) return false;
        graph[tienquyet].insert(monhoc);
        inDegree[monhoc]++;
        return true;
    }
    bool tinhkhathi() {
        if (danhsachmon.empty()) return true;
        map<string, int> tempInDegree = inDegree;
        queue<string> hangdoi;
        int somondaxuly = 0;
        for (auto const& x : tempInDegree) if (x.second == 0) hangdoi.push(x.first);
        while (!hangdoi.empty()) {
            string monhoc = hangdoi.front(); hangdoi.pop(); somondaxuly++;
            for (const string& phu : graph[monhoc]) {
                tempInDegree[phu]--;
                if (tempInDegree[phu] == 0) hangdoi.push(phu);
            }
        }
        return (somondaxuly == (int)danhsachmon.size());
    }
    vector<vector<string>> lichhocky() {
        vector<vector<string>> ketqua;
        map<string, int> tempInDegree = inDegree;
        queue<string> hangdoi;
        for (auto const& x : tempInDegree) if (x.second == 0) hangdoi.push(x.first);
        while (!hangdoi.empty()) {
            vector<string> hocky;
            int n = (int)hangdoi.size();
            for (int i = 0; i < n; i++) {
                string mon = hangdoi.front(); hangdoi.pop();
                hocky.push_back(mon);
                for (const string& phu : graph[mon]) {
                    tempInDegree[phu]--;
                    if (tempInDegree[phu] == 0) hangdoi.push(phu);
                }
            }
            ketqua.push_back(hocky);
        }
        return ketqua;
    }
};

// ============================================================
// 2. GIAO DIỆN GUI (WIN32 API)
// ============================================================
HWND hInputMon, hInputQH, hBtn, hOutput, hListTV;
KeHoachHocTap planner;

// Hàm xử lý sự kiện nút bấm
void XuLyLapKeHoach() {
    char bufM[2048], bufQ[4096];
    GetWindowTextA(hInputMon, bufM, 2048);
    GetWindowTextA(hInputQH, bufQ, 4096);

    planner = KeHoachHocTap(); // Reset dữ liệu

    // 1. Tách danh sách môn học (ngăn cách bởi dấu phẩy)
    stringstream ssM(bufM); string t;
    while (getline(ssM, t, ',')) {
        t.erase(0, t.find_first_not_of(" \t\r\n"));
        t.erase(t.find_last_not_of(" \t\r\n") + 1);
        if (!t.empty()) planner.themmon(t);
    }

    // 2. Tách quan hệ (định dạng Mon -> TienQuyet)
    stringstream ssQ(bufQ); string line;
    while (getline(ssQ, line)) {
        size_t p = line.find("->");
        if (p != string::npos) {
            string m = line.substr(0, p);
            string q = line.substr(p + 2);
            m.erase(0, m.find_first_not_of(" \t\r\n")); m.erase(m.find_last_not_of(" \t\r\n") + 1);
            q.erase(0, q.find_first_not_of(" \t\r\n")); q.erase(q.find_last_not_of(" \t\r\n") + 1);
            planner.quanhephuthuoc(m, q);
        }
    }

    // 3. Tính toán và Hiển thị
    string resTxt = "--- KET QUA SAP XEP (Thuat toan Kahn BFS) ---\r\n\r\n";
    if (!planner.tinhkhathi()) {
        resTxt += "LOI: Phat hien chu trinh phu thuoc!\r\nKhong the lap ke hoach hoc tap.";
    }
    else {
        auto hk = planner.lichhocky();
        for (size_t i = 0; i < hk.size(); i++) {
            resTxt += "Hoc ky " + to_string(i + 1) + ": ";
            for (size_t j = 0; j < hk[i].size(); j++) {
                resTxt += hk[i][j] + (j == hk[i].size() - 1 ? "" : " , ");
            }
            resTxt += "\r\n";
        }
        resTxt += "\r\nTong so hoc ky: " + to_string(hk.size());
    }
    SetWindowTextA(hOutput, resTxt.c_str());
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        // Độ rộng các ô (Widget Width) = 900
        // Lề trái (Margin Left) = 100

        // 1. Nhãn và ô nhập môn học
        CreateWindowA("STATIC", "1. Nhap danh sach mon hoc :",
            WS_VISIBLE | WS_CHILD, 100, 30, 300, 20, hwnd, NULL, NULL, NULL);
        hInputMon = CreateWindowA("EDIT", "Toan, Ly, Hoa, TinHoc, TriTueNhanTao",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 100, 55, 450, 35, hwnd, NULL, NULL, NULL);

        // 2. Nhãn và ô nhập quan hệ
        CreateWindowA("STATIC", "2. Thiet ke mon hoc can phai hoc :",
            WS_VISIBLE | WS_CHILD, 100, 110, 300, 20, hwnd, NULL, NULL, NULL);
        hInputQH = CreateWindowA("EDIT", "Ly -> Toan\r\nHoa -> Toan\r\nTriTueNhanTao -> TinHoc\r\nTinHoc -> Toan",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN, 100, 135, 450, 120, hwnd, NULL, NULL, NULL);

        // Nút bấm căn giữa (1100 - 400) / 2 = 350
        hBtn = CreateWindowA("BUTTON", "LAP KE HOACH VA HIEN THI KET QUA",
            WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 350, 275, 400, 50, hwnd, (HMENU)1, NULL, NULL);

        // 3. Kết quả
        CreateWindowA("STATIC", "--- KET QUA SAP XEP ---",
            WS_VISIBLE | WS_CHILD | SS_CENTER, 100, 345, 900, 20, hwnd, NULL, NULL, NULL);
        hOutput = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL | ES_AUTOVSCROLL, 100, 370, 900, 350, hwnd, NULL, NULL, NULL);

        // 4. Danh sach thanh vien
        CreateWindowA("STATIC", "Danh sach thanh vien :",
            WS_VISIBLE | WS_CHILD, 650, 30, 300, 20, hwnd, NULL, NULL, NULL);
        hListTV = CreateWindowA("EDIT", "  MA SO SV   |   Ho va Ten   | Muc Do Hoan Thanh",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 650, 55, 325, 25, hwnd, NULL, NULL, NULL);
        hListTV = CreateWindowA("EDIT", " 23AD11021  | Le Viet Khai | 100%",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 650, 80, 325, 25, hwnd, NULL, NULL, NULL);
        hListTV = CreateWindowA("EDIT", " 23AD11021  | Le Viet Khai | 100%",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 650, 105, 325, 25, hwnd, NULL, NULL, NULL);
        hListTV = CreateWindowA("EDIT", " 23AD11021  | Le Viet Khai | 100%",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 650, 130, 325, 25, hwnd, NULL, NULL, NULL);

        // Áp dụng font hệ thống cho chữ đẹp hơn

        HFONT hFontKetQua = CreateFontA(28, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_OUTLINE_PRECIS,
            CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            VARIABLE_PITCH, "Segoe UI");

        // 2. Tạo Font VỪA PHẢI cho Nút bấm (Cỡ 16 - in đậm) để không bị tràn chữ
        HFONT hFontNutBam = CreateFontA(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_OUTLINE_PRECIS,
            CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            VARIABLE_PITCH, "Segoe UI");

        // 3. Áp dụng từng loại font vào đúng ô
        SendMessage(hOutput, WM_SETFONT, (WPARAM)hFontKetQua, TRUE); // Kết quả vẫn to như ý bạn
        SendMessage(hBtn, WM_SETFONT, (WPARAM)hFontNutBam, TRUE);    // Nút bấm sẽ hiện đầy đủ chữ

        break;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == 1) XuLyLapKeHoach();
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcA(hwnd, msg, wp, lp);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
    WNDCLASSA wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "StudyPlannerGUI";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);

    if (!RegisterClassA(&wc)) return 0;

    int winW = 1100;
    int winH = 800;
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int posX = (screenW - winW) / 2;
    int posY = (screenH - winH) / 2;

    HWND hwnd = CreateWindowExA(0, "StudyPlannerGUI", "He Thong Lap Ke Hoach Hoc Tap ",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 1100, 800, NULL, NULL, hInst, NULL);

    if (!hwnd) return 0;

    ShowWindow(hwnd, nShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return (int)msg.wParam;
}