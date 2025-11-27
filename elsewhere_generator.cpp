#include <windows.h>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>

const wchar_t CLASS_NAME_WINDOW[] = L"ElsewhereGeneratorWindow";
const int ID_BUTTON_PICK = 1;

std::vector<std::string> words;

std::wstring utf8ToWide(const std::string& s) {
    if (s.empty()) return std::wstring();
    int sizeNeeded = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0);
    std::wstring result(sizeNeeded, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &result[0], sizeNeeded);
    return result;
}

void loadWords(const char* filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) return;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            words.push_back(line);
        }
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HWND hLabel;
    static HWND hButtonPick;

    switch (msg) {
    case WM_CREATE: {
        hLabel = CreateWindowW(
            L"STATIC",
            L"Lets see",
            WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 20, 260, 40,
            hwnd, NULL, NULL, NULL
        );

        hButtonPick = CreateWindowW(
            L"BUTTON",
            L"Click",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            80, 80, 140, 30,
            hwnd, (HMENU)ID_BUTTON_PICK, NULL, NULL
        );
        break;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == ID_BUTTON_PICK) {
            if (!words.empty()) {
                int index = rand() % static_cast<int>(words.size());
                std::wstring w = utf8ToWide(words[index]);
                if (w.empty()) {
                    SetWindowTextW(hLabel, L"(empty word)");
                }
                else {
                    SetWindowTextW(hLabel, w.c_str());
                }
            }
            else {
                SetWindowTextW(hLabel, L"(word list is empty)");
            }
        }
        break;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    srand(static_cast<unsigned int>(time(nullptr)));
    loadWords("words.txt");

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME_WINDOW;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClassW(&wc)) {
        return 0;
    }

    HWND hwnd = CreateWindowW(
        CLASS_NAME_WINDOW,
        L"Elsewhere Generator",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT,
        320, 180,
        NULL, NULL, hInstance, NULL
    );

    if (!hwnd) {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}
