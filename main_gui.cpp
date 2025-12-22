#include <windows.h>
#define ID_INPUT   101
#define ID_OUTPUT  102
#define ID_BUTTON  103
#define ID_EXIT    104

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {

    case WM_COMMAND:
        if (LOWORD(wParam) == ID_BUTTON) {
            char buffer[256];
            GetWindowText(GetDlgItem(hwnd, ID_INPUT), buffer, 256);
            SetWindowText(GetDlgItem(hwnd, ID_OUTPUT), buffer);
        }

        if (LOWORD(wParam) == ID_EXIT) {
            PostQuitMessage(0);
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    const char CLASS_NAME[] = "SimpleGUI";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "Simple GUI",
        WS_OVERLAPPEDWINDOW,
        200, 200, 400, 250,
        NULL,
        NULL,
        hInstance,
        NULL
    );

 
    CreateWindow(
        "EDIT", "",
        WS_CHILD | WS_VISIBLE | WS_BORDER,
        50, 30, 280, 25,
        hwnd,
        (HMENU)ID_INPUT,
        hInstance,
        NULL
    );

    
    CreateWindow(
        "EDIT", "",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_READONLY,
        50, 70, 280, 25,
        hwnd,
        (HMENU)ID_OUTPUT,
        hInstance,
        NULL
    );

    
    CreateWindow(
        "BUTTON", "Show text",
        WS_CHILD | WS_VISIBLE,
        50, 110, 130, 30,
        hwnd,
        (HMENU)ID_BUTTON,
        hInstance,
        NULL
    );

   
    CreateWindow(
        "BUTTON", "Exit",
        WS_CHILD | WS_VISIBLE,
        200, 110, 130, 30,
        hwnd,
        (HMENU)ID_EXIT,
        hInstance,
        NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
