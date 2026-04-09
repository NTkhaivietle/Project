#include <windows.h>
#include <string>
#include "service.h"

using namespace std;

HWND hBtn, hOutput;
KeHoachHocTap planner;

void XuLyLapKeHoach() {
    planner.reset();

    if (!planner.loadFromFile("db.txt")) {
        SetWindowTextA(hOutput, "Loi: Khong the load file db.txt!");
        return;
    }

    string res = "=== THONG TIN HE THONG ===\r\n\r\n";

    // ===== MON HOC =====
    res += "=== DANH SACH MON ===\r\n";
    for (auto& [ten, mon] : planner.getMonHoc()) {
        res += "- " + ten + " (" + to_string(mon.tinchi) + " TC)\r\n";
    }

    // ===== RELATION =====
    res += "\r\n=== QUAN HE TIEN QUYET ===\r\n";
    for (auto& [u, ds] : planner.getGraph()) {
        for (auto& v : ds) {
            res += u + " -> " + v + "\r\n";
        }
    }

    // ===== CONSTRAINT =====
    res += "\r\n=== RANG BUOC ===\r\n";
    res += "Max hoc ky: " + to_string(planner.getMaxTerm()) + "\r\n";
    res += "Min TC / ky: " + to_string(planner.getMinCredit()) + "\r\n";
    res += "Max TC / ky: " + to_string(planner.getMaxCredit()) + "\r\n\r\n";

    // ===== CHECK =====
    if (!planner.tinhkhathi()) {
        res += "LOI: Co chu trinh phu thuoc!";
        SetWindowTextA(hOutput, res.c_str());
        return;
    }

    // ===== LAP KE HOACH =====
    res += "=== KE HOACH HOC TAP ===\r\n\r\n";

    auto hk = planner.lichhocky();

    for (int i = 0; i < hk.size(); i++) {
        res += "Hoc ky " + to_string(i + 1) + ": ";

        int tong = 0;

        for (auto& mon : hk[i]) {
            int tc = planner.getMonHoc().at(mon).tinchi;
            tong += tc;

            res += mon + "(" + to_string(tc) + ") ";
        }

        res += "| Tong: " + to_string(tong) + " TC\r\n";
    }

    res += "\r\nTong so hoc ky: " + to_string(hk.size());

    SetWindowTextA(hOutput, res.c_str());
}

// ===== GUI =====
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        CreateWindowA("STATIC",
            "Lap Ke Hoach Hoc Tap (Topological Sort)",
            WS_VISIBLE | WS_CHILD,
            200, 20, 600, 30,
            hwnd, NULL, NULL, NULL);

        hBtn = CreateWindowA("BUTTON",
            "Load & Lap Ke Hoach",
            WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
            400, 70, 250, 50,
            hwnd, (HMENU)1, NULL, NULL);

        hOutput = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER |
            ES_MULTILINE | ES_READONLY |
            WS_VSCROLL | ES_AUTOVSCROLL,
            100, 150, 900, 500,
            hwnd, NULL, NULL, NULL);

        HFONT hFont = CreateFontA(20, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_OUTLINE_PRECIS,
            CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            VARIABLE_PITCH, "Segoe UI");

        SendMessage(hOutput, WM_SETFONT, (WPARAM)hFont, TRUE);
        SendMessage(hBtn, WM_SETFONT, (WPARAM)hFont, TRUE);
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

// ===== MAIN =====
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "PlannerGUI";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA(
        "PlannerGUI",
        "Study Planner",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        200, 100, 1100, 750,
        NULL, NULL, hInst, NULL
    );

    ShowWindow(hwnd, nShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return 0;
}