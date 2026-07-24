#pragma once

#include <string>

void paste();
bool SetClipboardText(const std::string& text);
std::wstring Utf8ToUtf16(const std::string& utf8);
