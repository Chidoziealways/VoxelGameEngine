//
// Created by Hanzo on 4/3/2026.
//

#pragma once

#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <wingdi.h>
#include <winuser.h>
// DirectX 12 specific headers.

#define MAX_NAME_STRING 256
#define HINSTANCE() GetModuleHandle(NULL)
#define Assert(x) \
    if (!(x)) {MessageBoxA(0, #x, "Assertion Failed", MB_OK); __debugbreak();}
#define Check(x) \
    if (!(x)) {MessageBoxA(0, #x, "Check Failed", MB_OK); __debugbreak();}
#define CheckSucceeded(hresult) \
    Check(SUCCEEDED(hresult))
constexpr double FIXED_DT = 1.0 / 60.0;

#include <string>

inline std::string wstring_to_string(const std::wstring& wstr)
{
    if (wstr.empty())
        return {};

    int size_needed = WideCharToMultiByte(
        CP_UTF8, 0,
        wstr.c_str(), (int)wstr.size(),
        nullptr, 0,
        nullptr, nullptr
    );

    std::string str(size_needed, 0);

    WideCharToMultiByte(
        CP_UTF8, 0,
        wstr.c_str(), (int)wstr.size(),
        str.data(), size_needed,
        nullptr, nullptr
    );

    return str;
}

inline std::wstring string_to_wstring(const std::string& str)
{
    if (str.empty()) return L"";

    int size_needed = MultiByteToWideChar(
        CP_UTF8,
        0,
        str.c_str(),
        (int)str.size(),
        nullptr,
        0
    );

    std::wstring wstr(size_needed, 0);

    MultiByteToWideChar(
        CP_UTF8,
        0,
        str.c_str(),
        (int)str.size(),
        &wstr[0],
        size_needed
    );

    return wstr;
}