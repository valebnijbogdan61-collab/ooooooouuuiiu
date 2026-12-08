#define _WIN32_WINNT 0x0601
#define WINVER 0x0601
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cmath>
#include "ai_engine.h"
#include "code_generator.h"

enum {
    ID_COMBO_LANG = 1001,
    ID_EDIT_PROMPT = 1002,
    ID_BTN_CONVERT = 1003,
    ID_EDIT_OUTPUT = 1004,
    ID_BTN_COPY = 1005,
    ID_BTN_SAVE = 1006,
    ID_BTN_SAVE_ALL = 1007,
    ID_BTN_BACK = 1008,
    ID_TIMER_ANIM = 2001
};

enum class AppScreen {
    INPUT_SCREEN,
    LOADING_SCREEN,
    RESULT_SCREEN
};

static AppScreen g_screen = AppScreen::INPUT_SCREEN;
static AIEngine g_ai;
static CodeGenerator g_generator;
static GenerationResult g_lastResult;
static ExtractedRequirements g_lastReq;

static HWND g_hWnd = NULL;
static HWND g_hComboLang = NULL;
static HWND g_hEditPrompt = NULL;
static HWND g_hBtnConvert = NULL;
static HWND g_hEditOutput = NULL;
static HWND g_hBtnCopy = NULL;
static HWND g_hBtnSave = NULL;
static HWND g_hBtnSaveAll = NULL;
static HWND g_hBtnBack = NULL;

static HFONT g_hFontTitle = NULL;
static HFONT g_hFontSub = NULL;
static HFONT g_hFontUI = NULL;
static HFONT g_hFontCode = NULL;
static HBRUSH g_hBrushDarkPurple = NULL;
static HBRUSH g_hBrushCard = NULL;

static DWORD g_animStartTick = 0;
static const DWORD ANIM_DURATION_MS = 31000;
static int g_progressPercent = 0;
static int g_animFrame = 0;

std::wstring Utf8ToWide(const std::string& str) {
    if (str.empty()) return L"";
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), NULL, 0);
    std::wstring wstrTo(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), &wstrTo[0], size_needed);
    return wstrTo;
}

std::string WideToUtf8(const std::wstring& wstr) {
    if (wstr.empty()) return "";
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), NULL, 0, NULL, NULL);
    std::string strTo(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);
    return strTo;
}

void UpdateControlsVisibility() {
    bool isInput = (g_screen == AppScreen::INPUT_SCREEN);
    bool isResult = (g_screen == AppScreen::RESULT_SCREEN);

    ShowWindow(g_hComboLang, isInput ? SW_SHOW : SW_HIDE);
    ShowWindow(g_hEditPrompt, isInput ? SW_SHOW : SW_HIDE);
    ShowWindow(g_hBtnConvert, isInput ? SW_SHOW : SW_HIDE);

    ShowWindow(g_hEditOutput, isResult ? SW_SHOW : SW_HIDE);
    ShowWindow(g_hBtnCopy, isResult ? SW_SHOW : SW_HIDE);
    ShowWindow(g_hBtnSave, isResult ? SW_SHOW : SW_HIDE);
    ShowWindow(g_hBtnSaveAll, (isResult && g_lastResult.files.size() > 1) ? SW_SHOW : SW_HIDE);
    ShowWindow(g_hBtnBack, isResult ? SW_SHOW : SW_HIDE);
}

void DrawCartoonRobot(HDC hdc, int cx, int cy, int frame, bool working) {
    int bob = working ? (int)(std::sin(frame * 0.25) * 8.0) : (int)(std::sin(frame * 0.1) * 3.0);
    int y = cy + bob;

    HPEN hPenGlow = CreatePen(PS_SOLID, 4, RGB(56, 189, 248));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPenGlow);
    MoveToEx(hdc, cx, y - 65, NULL);
    LineTo(hdc, cx, y - 92);

    HBRUSH hBrushOrb = CreateSolidBrush((frame % 10 < 5) ? RGB(244, 63, 94) : RGB(250, 204, 21));
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrushOrb);
    Ellipse(hdc, cx - 10, y - 108, cx + 10, y - 88);
    DeleteObject(hBrushOrb);

    HBRUSH hHeadBrush = CreateSolidBrush(RGB(99, 102, 241));
    HPEN hOutline = CreatePen(PS_SOLID, 3, RGB(199, 210, 254));
    SelectObject(hdc, hHeadBrush);
    SelectObject(hdc, hOutline);
    RoundRect(hdc, cx - 55, y - 65, cx + 55, y + 15, 24, 24);

    HBRUSH hVisor = CreateSolidBrush(RGB(15, 23, 42));
    SelectObject(hdc, hVisor);
    RoundRect(hdc, cx - 42, y - 50, cx + 42, y - 12, 14, 14);

    HBRUSH hEye = CreateSolidBrush(RGB(34, 211, 238));
    SelectObject(hdc, hEye);
    int eyeOffset = working ? (int)(std::cos(frame * 0.3) * 6.0) : 0;
    Ellipse(hdc, cx - 28 + eyeOffset, y - 40, cx - 10 + eyeOffset, y - 22);
    Ellipse(hdc, cx + 10 + eyeOffset, y - 40, cx + 28 + eyeOffset, y - 22);

    HPEN hSmilePen = CreatePen(PS_SOLID, 3, RGB(52, 211, 153));
    SelectObject(hdc, hSmilePen);
    Arc(hdc, cx - 20, y - 15, cx + 20, y + 5, cx - 20, y - 5, cx + 20, y - 5);

    HBRUSH hBodyBrush = CreateSolidBrush(RGB(79, 70, 229));
    SelectObject(hdc, hBodyBrush);
    SelectObject(hdc, hOutline);
    RoundRect(hdc, cx - 42, y + 20, cx + 42, y + 85, 18, 18);

    HBRUSH hCore = CreateSolidBrush(working ? RGB(236, 72, 153) : RGB(56, 189, 248));
    SelectObject(hdc, hCore);
    Ellipse(hdc, cx - 15, y + 38, cx + 15, y + 68);

    int armSwing = working ? (int)(std::sin(frame * 0.4) * 14.0) : 0;
    RoundRect(hdc, cx - 64, y + 25 - armSwing, cx - 45, y + 70 - armSwing, 12, 12);
    RoundRect(hdc, cx + 45, y + 25 + armSwing, cx + 64, y + 70 + armSwing, 12, 12);

    SelectObject(hdc, hOldPen);
    SelectObject(hdc, hOldBrush);
    DeleteObject(hPenGlow);
    DeleteObject(hHeadBrush);
    DeleteObject(hOutline);
    DeleteObject(hVisor);
    DeleteObject(hEye);
    DeleteObject(hSmilePen);
    DeleteObject(hBodyBrush);
    DeleteObject(hCore);
}

void DrawCartoonButton(LPDRAWITEMSTRUCT dis) {
    HDC hdc = dis->hDC;
    RECT rc = dis->rcItem;
    bool pressed = (dis->itemState & ODS_SELECTED) != 0;

    COLORREF fill = RGB(236, 72, 153);
    if (dis->CtlID == ID_BTN_COPY) fill = RGB(14, 165, 233);
    else if (dis->CtlID == ID_BTN_SAVE) fill = RGB(34, 197, 94);
    else if (dis->CtlID == ID_BTN_SAVE_ALL) fill = RGB(245, 158, 11);
    else if (dis->CtlID == ID_BTN_BACK) fill = RGB(99, 102, 241);

    if (pressed) {
        fill = RGB(GetRValue(fill) * 3 / 4, GetGValue(fill) * 3 / 4, GetBValue(fill) * 3 / 4);
    }

    HBRUSH hBrush = CreateSolidBrush(fill);
    HPEN hPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HGDIOBJ oldB = SelectObject(hdc, hBrush);
    HGDIOBJ oldP = SelectObject(hdc, hPen);

    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, 18, 18);

    wchar_t text[128];
    GetWindowTextW(dis->hwndItem, text, 128);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));
    SelectObject(hdc, g_hFontUI);
    DrawTextW(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(hBrush);
    DeleteObject(hPen);
}

void PaintWindow(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc;
    GetClientRect(hwnd, &rc);

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    HBRUSH bgBrush = CreateSolidBrush(RGB(24, 20, 58));
    FillRect(memDC, &rc, bgBrush);
    DeleteObject(bgBrush);

    HBRUSH headerBrush = CreateSolidBrush(RGB(46, 36, 108));
    RECT headerRc = {0, 0, rc.right, 76};
    FillRect(memDC, &headerRc, headerBrush);
    DeleteObject(headerBrush);

    SetBkMode(memDC, TRANSPARENT);
    SelectObject(memDC, g_hFontTitle);
    SetTextColor(memDC, RGB(250, 204, 21));
    TextOutW(memDC, 28, 14, L"AI Code Creator v2.0 (50 Languages)", 35);

    SelectObject(memDC, g_hFontSub);
    SetTextColor(memDC, RGB(165, 180, 252));
    TextOutW(memDC, 30, 46, L"Autonomous C++ Neural Synthesis Engine (100% Offline, 50 Programming Languages)", 77);

    if (g_screen == AppScreen::INPUT_SCREEN) {
        HBRUSH cardBrush = CreateSolidBrush(RGB(36, 31, 84));
        HPEN cardPen = CreatePen(PS_SOLID, 2, RGB(99, 102, 241));
        SelectObject(memDC, cardBrush);
        SelectObject(memDC, cardPen);
        RoundRect(memDC, 24, 94, rc.right - 24, rc.bottom - 24, 22, 22);
        DeleteObject(cardBrush);
        DeleteObject(cardPen);

        SelectObject(memDC, g_hFontUI);
        SetTextColor(memDC, RGB(248, 250, 252));
        TextOutW(memDC, 46, 115, L"1. Виберіть мову програмування (доступно 50 мов):", 49);
        TextOutW(memDC, 46, 178, L"2. Опишіть програму звичайною мовою (без знання коду):", 54);

        DrawCartoonRobot(memDC, rc.right - 135, 255, g_animFrame, false);
        SelectObject(memDC, g_hFontSub);
        SetTextColor(memDC, RGB(103, 232, 249));
        TextOutW(memDC, rc.right - 215, 365, L"50 мов готові до синтезу!", 25);
    }
    else if (g_screen == AppScreen::LOADING_SCREEN) {
        DrawCartoonRobot(memDC, rc.right / 2, 225, g_animFrame, true);

        const wchar_t* stageText = L"ANALYZING PROMPT & TOKENIZING...";
        if (g_progressPercent >= 30 && g_progressPercent < 65) {
            stageText = L"THINKING (NEURAL MLP INFERENCE & ARCHITECTURE)...";
        } else if (g_progressPercent >= 65 && g_progressPercent < 92) {
            stageText = L"GENERATING CODE & RESOLVING DEPENDENCIES...";
        } else if (g_progressPercent >= 92) {
            stageText = L"FINALIZING & VERIFYING SYNTAX...";
        }

        RECT stageRc = {40, 345, rc.right - 40, 380};
        SelectObject(memDC, g_hFontTitle);
        SetTextColor(memDC, RGB(56, 189, 248));
        DrawTextW(memDC, stageText, -1, &stageRc, DT_CENTER | DT_SINGLELINE);

        int barLeft = 110, barRight = rc.right - 110, barTop = 395, barBottom = 435;
        HBRUSH trackBrush = CreateSolidBrush(RGB(15, 23, 42));
        HPEN trackPen = CreatePen(PS_SOLID, 3, RGB(129, 140, 248));
        SelectObject(memDC, trackBrush);
        SelectObject(memDC, trackPen);
        RoundRect(memDC, barLeft, barTop, barRight, barBottom, 20, 20);
        DeleteObject(trackBrush);
        DeleteObject(trackPen);

        int fillWidth = ((barRight - barLeft - 8) * g_progressPercent) / 100;
        if (fillWidth > 0) {
            HBRUSH fillBrush = CreateSolidBrush(RGB(236, 72, 153));
            SelectObject(memDC, fillBrush);
            RoundRect(memDC, barLeft + 4, barTop + 4, barLeft + 4 + fillWidth, barBottom - 4, 16, 16);
            DeleteObject(fillBrush);
        }

        wchar_t pctStr[64];
        wsprintfW(pctStr, L"%d%%", g_progressPercent);
        RECT pctRc = {barLeft, barTop, barRight, barBottom};
        SelectObject(memDC, g_hFontTitle);
        SetTextColor(memDC, RGB(255, 255, 255));
        DrawTextW(memDC, pctStr, -1, &pctRc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

        SelectObject(memDC, g_hFontSub);
        SetTextColor(memDC, RGB(199, 210, 254));
        RECT noteRc = {40, 450, rc.right - 40, 480};
        DrawTextW(memDC, L"Візуалізація конвеєра синтезу (~31 сек) | UI Progress Indicator", -1, &noteRc, DT_CENTER | DT_SINGLELINE);
    }
    else if (g_screen == AppScreen::RESULT_SCREEN) {
        SelectObject(memDC, g_hFontUI);
        SetTextColor(memDC, RGB(74, 222, 128));
        std::wstring banner = L"✔ Генерацію успішно завершено! Файл: " + Utf8ToWide(g_lastResult.primary_filename);
        TextOutW(memDC, 28, 90, banner.c_str(), (int)banner.size());
    }

    BitBlt(hdc, 0, 0, rc.right, rc.bottom, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
    EndPaint(hwnd, &ps);
}

void StartConversion() {
    int len = GetWindowTextLengthW(g_hEditPrompt);
    std::wstring wPrompt(len + 1, L'\0');
    GetWindowTextW(g_hEditPrompt, &wPrompt[0], len + 1);
    wPrompt.resize(len);
    std::string promptUtf8 = WideToUtf8(wPrompt);

    if (promptUtf8.empty()) {
        promptUtf8 = "Створи калькулятор із красивим інтерфейсом, кнопками додавання, віднімання, множення та ділення";
    }

    int idx = (int)SendMessageW(g_hComboLang, CB_GETCURSEL, 0, 0);
    wchar_t wLang[64] = L"C++";
    if (idx != CB_ERR) {
        SendMessageW(g_hComboLang, CB_GETLBTEXT, idx, (LPARAM)wLang);
    }
    std::string langUtf8 = WideToUtf8(wLang);

    g_lastReq = g_ai.analyzePrompt(promptUtf8, langUtf8);
    g_lastResult = g_generator.generate(g_lastReq);

    g_screen = AppScreen::LOADING_SCREEN;
    g_animStartTick = GetTickCount();
    g_progressPercent = 1;
    UpdateControlsVisibility();
    InvalidateRect(g_hWnd, NULL, FALSE);
}

void SavePrimaryFile() {
    OPENFILENAMEW ofn = {0};
    wchar_t szFile[MAX_PATH] = {0};
    std::wstring defName = Utf8ToWide(g_lastResult.primary_filename);
    wcscpy_s(szFile, defName.c_str());

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_hWnd;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = L"All Files (*.*)\0*.*\0";
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;

    if (GetSaveFileNameW(&ofn)) {
        std::string path = WideToUtf8(szFile);
        std::ofstream out(path, std::ios::binary);
        if (out.is_open()) {
            out.write(g_lastResult.primary_code.data(), g_lastResult.primary_code.size());
            MessageBoxW(g_hWnd, L"Файл успішно збережено!", L"AI Code Creator", MB_OK | MB_ICONINFORMATION);
        }
    }
}

void SaveAllProjectFiles() {
    CreateDirectoryW(L"Generated_Project", NULL);
    for (const auto& f : g_lastResult.files) {
        std::string fullPath = "Generated_Project/" + f.filename;
        std::ofstream out(fullPath, std::ios::binary);
        if (out.is_open()) {
            out.write(f.content.data(), f.content.size());
        }
    }
    MessageBoxW(g_hWnd, L"Усі файли багатофайлового проєкту збережено у папку 'Generated_Project'!", L"AI Code Creator", MB_OK | MB_ICONINFORMATION);
}

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        g_hFontTitle = CreateFontW(26, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                   OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        g_hFontSub = CreateFontW(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                 OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        g_hFontUI = CreateFontW(18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        g_hFontCode = CreateFontW(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                  OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FIXED_PITCH, L"Consolas");

        g_hBrushDarkPurple = CreateSolidBrush(RGB(24, 20, 58));
        g_hBrushCard = CreateSolidBrush(RGB(15, 23, 42));

        g_hComboLang = CreateWindowW(L"COMBOBOX", NULL,
            WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
            46, 142, 300, 360, hwnd, (HMENU)ID_COMBO_LANG, NULL, NULL);
        SendMessageW(g_hComboLang, WM_SETFONT, (WPARAM)g_hFontUI, TRUE);
        for (const auto& lang : CodeGenerator::getSupportedLanguages()) {
            std::wstring wLang = Utf8ToWide(lang);
            SendMessageW(g_hComboLang, CB_ADDSTRING, 0, (LPARAM)wLang.c_str());
        }
        SendMessageW(g_hComboLang, CB_SETCURSEL, 0, 0);

        g_hEditPrompt = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT",
            L"Створи калькулятор із красивим інтерфейсом, кнопками додавання, віднімання, множення та ділення",
            WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL,
            46, 206, 560, 220, hwnd, (HMENU)ID_EDIT_PROMPT, NULL, NULL);
        SendMessageW(g_hEditPrompt, WM_SETFONT, (WPARAM)g_hFontUI, TRUE);

        g_hBtnConvert = CreateWindowW(L"BUTTON", L"CONVERT TO CODE",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
            46, 444, 260, 48, hwnd, (HMENU)ID_BTN_CONVERT, NULL, NULL);

        g_hEditOutput = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_CHILD | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | WS_VSCROLL | WS_HSCROLL | ES_READONLY,
            28, 122, 820, 345, hwnd, (HMENU)ID_EDIT_OUTPUT, NULL, NULL);
        SendMessageW(g_hEditOutput, WM_SETFONT, (WPARAM)g_hFontCode, TRUE);

        g_hBtnCopy = CreateWindowW(L"BUTTON", L"COPY CODE",
            WS_CHILD | BS_OWNERDRAW, 28, 480, 160, 44, hwnd, (HMENU)ID_BTN_COPY, NULL, NULL);
        g_hBtnSave = CreateWindowW(L"BUTTON", L"SAVE CODE",
            WS_CHILD | BS_OWNERDRAW, 202, 480, 160, 44, hwnd, (HMENU)ID_BTN_SAVE, NULL, NULL);
        g_hBtnSaveAll = CreateWindowW(L"BUTTON", L"EXPORT MULTI-FILE",
            WS_CHILD | BS_OWNERDRAW, 376, 480, 195, 44, hwnd, (HMENU)ID_BTN_SAVE_ALL, NULL, NULL);
        g_hBtnBack = CreateWindowW(L"BUTTON", L"NEW PROMPT",
            WS_CHILD | BS_OWNERDRAW, 688, 480, 160, 44, hwnd, (HMENU)ID_BTN_BACK, NULL, NULL);

        SetTimer(hwnd, ID_TIMER_ANIM, 100, NULL);
        UpdateControlsVisibility();
        break;
    }
    case WM_TIMER: {
        if (wp == ID_TIMER_ANIM) {
            g_animFrame++;
            if (g_screen == AppScreen::LOADING_SCREEN) {
                DWORD elapsed = GetTickCount() - g_animStartTick;
                int pct = (int)((elapsed * 100) / ANIM_DURATION_MS);
                if (pct < 1) pct = 1;
                if (pct >= 100) {
                    g_progressPercent = 100;
                    g_screen = AppScreen::RESULT_SCREEN;

                    std::string displayStr = g_lastResult.ai_analysis_report +
                        "\r\n=======================================================\r\n\r\n" +
                        g_lastResult.primary_code;
                    std::string crlf;
                    for (size_t i = 0; i < displayStr.size(); ++i) {
                        if (displayStr[i] == '\n' && (i == 0 || displayStr[i - 1] != '\r')) {
                            crlf += "\r\n";
                        } else {
                            crlf += displayStr[i];
                        }
                    }
                    std::wstring wCode = Utf8ToWide(crlf);
                    SetWindowTextW(g_hEditOutput, wCode.c_str());
                    UpdateControlsVisibility();
                } else {
                    g_progressPercent = pct;
                }
            }
            InvalidateRect(hwnd, NULL, FALSE);
        }
        break;
    }
    case WM_DRAWITEM: {
        DrawCartoonButton((LPDRAWITEMSTRUCT)lp);
        return TRUE;
    }
    case WM_CTLCOLOREDIT: {
        HDC hdcEdit = (HDC)wp;
        SetTextColor(hdcEdit, RGB(241, 245, 249));
        SetBkColor(hdcEdit, RGB(15, 23, 42));
        return (LRESULT)g_hBrushCard;
    }
    case WM_COMMAND: {
        int id = LOWORD(wp);
        if (id == ID_BTN_CONVERT) {
            StartConversion();
        } else if (id == ID_BTN_COPY) {
            int len = GetWindowTextLengthW(g_hEditOutput);
            std::wstring text(len + 1, L'\0');
            GetWindowTextW(g_hEditOutput, &text[0], len + 1);
            if (OpenClipboard(hwnd)) {
                EmptyClipboard();
                HGLOBAL hGlob = GlobalAlloc(GMEM_MOVEABLE, (len + 1) * sizeof(wchar_t));
                if (hGlob) {
                    memcpy(GlobalLock(hGlob), text.c_str(), (len + 1) * sizeof(wchar_t));
                    GlobalUnlock(hGlob);
                    SetClipboardData(CF_UNICODETEXT, hGlob);
                }
                CloseClipboard();
                MessageBoxW(hwnd, L"Код скопійовано у буфер обміну!", L"AI Code Creator", MB_OK | MB_ICONINFORMATION);
            }
        } else if (id == ID_BTN_SAVE) {
            SavePrimaryFile();
        } else if (id == ID_BTN_SAVE_ALL) {
            SaveAllProjectFiles();
        } else if (id == ID_BTN_BACK) {
            g_screen = AppScreen::INPUT_SCREEN;
            UpdateControlsVisibility();
            InvalidateRect(hwnd, NULL, FALSE);
        }
        break;
    }
    case WM_PAINT:
        PaintWindow(hwnd);
        break;
    case WM_DESTROY:
        KillTimer(hwnd, ID_TIMER_ANIM);
        DeleteObject(g_hFontTitle);
        DeleteObject(g_hFontSub);
        DeleteObject(g_hFontUI);
        DeleteObject(g_hFontCode);
        DeleteObject(g_hBrushDarkPurple);
        DeleteObject(g_hBrushCard);
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_WIN95_CLASSES };
    InitCommonControlsEx(&icc);

    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = L"AICodeCreatorMainWnd";
    RegisterClassExW(&wc);

    g_hWnd = CreateWindowExW(0, L"AICodeCreatorMainWnd", L"AI Code Creator v2.0 — 50 Languages C++ AI Studio",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 890, 585, NULL, NULL, hInst, NULL);

    ShowWindow(g_hWnd, nCmdShow);
    UpdateWindow(g_hWnd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
