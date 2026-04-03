#include <windows.h>
#include <string>
#include "service.h"

using namespace std;

// ================= GLOBAL =================
HWND hBtn, hOutput;
KeHoachHocTap planner;

// ================= XỬ LÝ =================
void XuLyLapKeHoach() {
    planner.reset();

    // 👉 Load từ file
    if (!planner.loadFromFile("db.txt")) {
        SetWindowTextA(hOutput, "Loi: Khong the load file data.txt!");
        return;
    }

    string res = "=== KET QUA LAP KE HOACH ===\r\n\r\n";

    if (!planner.tinhkhathi()) {
        res += "LOI: Phat hien chu trinh phu thuoc!\r\nKhong the lap ke hoach.";
    }
    else {
        auto hk = planner.lichhocky();

        for (int i = 0; i < hk.size(); i++) {
            res += "Hoc ky " + to_string(i + 1) + ": ";

            for (auto& mon : hk[i]) {
                res += mon + " ";
            }
            res += "\r\n";
        }

        res += "\r\nTong so hoc ky: " + to_string(hk.size());
    }

    SetWindowTextA(hOutput, res.c_str());
}

// ================= WINDOW PROC =================
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {

    case WM_CREATE: {
        // Tiêu đề
        CreateWindowA("STATIC",
            "Ung dung Lap Ke Hoach Hoc Tap (Topological Sort)",
            WS_VISIBLE | WS_CHILD,
            200, 20, 700, 30,
            hwnd, NULL, NULL, NULL);

        // Nút bấm
        hBtn = CreateWindowA("BUTTON",
            "Load File va Lap Ke Hoach",
            WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
            400, 70, 300, 50,
            hwnd, (HMENU)1, NULL, NULL);

        // Output
        hOutput = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER |
            ES_MULTILINE | ES_READONLY |
            WS_VSCROLL | ES_AUTOVSCROLL,
            100, 150, 900, 500,
            hwnd, NULL, NULL, NULL);

        // Font đẹp hơn
        HFONT hFont = CreateFontA(
            22, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_OUTLINE_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            VARIABLE_PITCH,
            "Segoe UI"
        );

        SendMessage(hOutput, WM_SETFONT, (WPARAM)hFont, TRUE);
        SendMessage(hBtn, WM_SETFONT, (WPARAM)hFont, TRUE);

        break;
    }

    case WM_COMMAND:
        if (LOWORD(wp) == 1) {
            XuLyLapKeHoach();
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcA(hwnd, msg, wp, lp);
    }

    return 0;
}

// ================= WINMAIN =================
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow) {

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "StudyPlannerGUI";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);

    RegisterClassA(&wc);

    // Center window
    int winW = 1100;
    int winH = 750;
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);

    HWND hwnd = CreateWindowA(
        "StudyPlannerGUI",
        "Lap Ke Hoach Hoc Tap - Kahn Topological Sort",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        (screenW - winW) / 2,
        (screenH - winH) / 2,
        winW, winH,
        NULL, NULL, hInst, NULL
    );

    ShowWindow(hwnd, nShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return (int)msg.wParam;
}