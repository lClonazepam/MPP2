#include "Clipboard.h"

#include <cwchar>
#include <windows.h>

std::wstring Utf8ToUtf16(const std::string& utf8) {
	if (utf8.empty()) return std::wstring();
	int len = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, nullptr, 0);
	if (len == 0) return std::wstring();
	std::wstring wstr(len, L'\0');//transfer
	MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, wstr.data(), len);
	wstr.pop_back();
	return wstr;
}

bool SetClipboardText(const std::string& text) {
	std::wstring wtext;
	if (!text.empty()) {
		int len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.c_str(), -1, nullptr, 0);
		UINT codePage = CP_UTF8;
		DWORD flags = MB_ERR_INVALID_CHARS;
		if (len == 0) {
			codePage = CP_ACP;
			flags = 0;
			len = MultiByteToWideChar(codePage, flags, text.c_str(), -1, nullptr, 0);
		}
		if (len == 0) {
			return false;
		}
		wtext.resize(len);
		if (MultiByteToWideChar(codePage, flags, text.c_str(), -1, wtext.data(), len) == 0) {
			return false;
		}
		wtext.pop_back();
	}
	if (!OpenClipboard(nullptr)) {
		return false;
	}
	if (!EmptyClipboard()) {
		CloseClipboard();
		return false;
	}
	size_t byteSize = (wtext.length() + 1) * sizeof(wchar_t);
	HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, byteSize);
	if (!hMem) {
		CloseClipboard();
		return false;
	}
	wchar_t* pMem = (wchar_t*)GlobalLock(hMem);
	if (!pMem) {
		GlobalFree(hMem);
		CloseClipboard();
		return false;
	}
	wcscpy_s(pMem, wtext.length() + 1, wtext.c_str());
	GlobalUnlock(hMem);
	if (SetClipboardData(CF_UNICODETEXT, hMem) == nullptr) {
		GlobalFree(hMem);
		CloseClipboard();
		return false;
	}
	CloseClipboard();
	return true;
}

void paste() {
	keybd_event(VK_CONTROL, 0, 0, 0);
	keybd_event('V', 0, 0, 0);
	keybd_event('V', 0, KEYEVENTF_KEYUP, 0);
	keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
}
