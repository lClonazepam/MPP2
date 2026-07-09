#include <iostream>
#include <conio.h>
#include <vector>
#include <fstream>
#include <string>
#include <boost/beast/websocket.hpp>
#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <nlohmann/json.hpp>
#include <windows.h>
#include <map>
#include <filesystem>
#include <random>
#include <ctime>
#include <cctype>

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = net::ip::tcp;
using json = nlohmann::json;
net::io_context ioc;
tcp::resolver resolver(ioc);
beast::tcp_stream http_stream(ioc);

class Options {
public:
	std::string optionname;
	std::string optioncons;
	std::string optionv;
	std::string optionnotcie;
	std::string optionchecker;
	char optioncheckerchar;
	Options(std::string optionname, std::string optioncons, std::string optionv, std::string optionnotice, std::string optionchecher, char optioncherchar) :optionname(optionname), optioncons(optioncons), optionv(optionv), optionnotcie(optionnotice), optionchecker(optionchecher), optioncheckerchar(optioncherchar) {}
};
class Menu {
public:
	std::vector<std::string> menu;
	int recent_menu;
	Menu(std::vector<std::string>menu, int recent_menu) : menu(menu), recent_menu(recent_menu) {}
};

void connect(std::string res_json);
void reconnect();//TODO
void paste();
bool SetClipboardText(const std::string& text);
int receivekey();
void launchChrome();
void edit(Options option);
void inputmenu(const Menu& menunow, int& selectmenu);
void manager(int& select, const int& recentmenu);
void modelA();
void modelB();
void modelC();
void Editmodel();
void selectmenufunc(const Menu& menunow);
std::string generatetext();//TODO
std::string getresponse();
std::string getjs(std::string prekey);
std::pair<std::string, std::string> Keypair();
std::wstring Utf8ToUtf16(const std::string& utf8);
void changelanguage();

const Menu mainmenu({ "1.Groupchat mode","2.Assemblyline mode","3.Hierarchical Supervisor-Worker Mode","4.Help","5.Edit","6.Exit" }, 0);
const Menu editmenu({ "1.Edit chromepath", "2.Edit website of ai", "3.Edit port","4.Edit language","5.Back to main menu"}, 1);
const Options chromepathoption("chromepath", "C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe", "chromepath", "X:\\xxx\\xxx\\chrome.exe", "chrome.exe", 'c');
const Options websiteoption("website", "https://chat.deepseek.com", "website", "https://xxxx.com", "http", 'w');
const Options portoption("port", "9222", "port", "9222", "9222", 'p');
std::string chromePath = R"(C:\Program Files\Google\Chrome\Application\chrome.exe)";
std::string website = "https://chat.deepseek.com";
std::string port = "9222";
std::string userDataDir = ".\\chrome-debug-profile";
std::map<std::string,std::string> URLmap;//front URL match debug URL
int id = 1;//chrome id
bool languageisEN = false;
int serialnum = 0;
std::string consttextCH = "请你将决定递交给其他Agent的文本规整为没有换行、没有表格，只有一个完整的连贯段落的形式，并在该文本的前端和后端分别加上";
std::string consttextEN = "Please format the text you decide to submit to other agents into a single, continuous paragraph without line breaks or tables, and use *TODO before and after the paragraph.";//TODO
std::pair<std::string, std::string> globalkeypair;

int main() {
	std::cout << "Please choose the input language(notice:This option will change the text language that this program input in your chatbox.)\nYou can also change it later.\n1 for EN\n2 for CH(default)" << std::endl;//TODO,changelanguagelater
	changelanguage();
	globalkeypair = Keypair();
	//generatekey at first
	try {
		if (!std::filesystem::create_directories("HTML/transfertext")) {
			std::cout << "The directory has already been there." << std::endl;
		}
	}
	catch (std::filesystem::filesystem_error const& e) {
		std::cout << "An error occured:" << e.what() << std::endl;
		exit(0);
	}
	launchChrome();
	SetClipboardText(generatetext());
	std::cout << "chromePath: [" << chromePath << "]" << std::endl;
	try {
		auto endpoint = resolver.resolve("127.0.0.1", port);
		http_stream.connect(endpoint);
	}
	catch (...) {
		std::cout << "Failed to connect to the specified port. Please check if the port is correct and if the Chrome browser is running." << std::endl;
		exit(0);
	}
	std::string res_json = getresponse();//后期的TCP握手需要提前断开原来的或者move，等待开发
	std::cout << "\n===============================================================\n";
	std::cout << "The chrome has already opened.\nPlease make sure you are ready to begin:You need open all of pages that you need and close those you don't need it.\nYou need to make sure that your cursor is in the input box." << std::endl;
	std::cout << "===============================================================\n";
	system("pause");
	std::cout << "Please change to chatbox in 5s,or try paste later." << std::endl;
	Sleep(5000);
	paste();
	connect(res_json);
	selectmenufunc(mainmenu);//=======================================================================================================================================================================
	return 0;
}

int receivekey() {
	int kb = _getch();
	if (kb == 224) {
		if (_getch() == 80) {
			return 10001;
		}
		else if (_getch() == 72) {
			return 10002;
		}
		else {
			return 10000;
		}
	}
	else if (kb == 27) {
		return 10003;//esc
	}
	else if (kb == 13) {
		return 10004;//enter
	}
	else {
		return 10000;
	}
}

void inputmenu(const Menu& menunow,int& selectmenu) {
	for (std::string x : menunow.menu) {
		std::cout << x;
		if (menunow.menu[selectmenu] == x) {
			std::cout << "   <--\n";
		}
		else {
			std::cout << "\n";
		}
	}
	std::cout << "Press Esc can also exit..." << std::endl;
}

void manager(int& select,const int& recentmenu) {
	if (recentmenu == 0) {
		switch (select) {//mainmenu
		case 0:
			modelA();
			break;
		case 1:
			modelB();
			break;
		case 2:
			modelC();
			break;
		case 3:
			std::cout << "Help: Use Up/Down arrow keys to navigate the menu, Enter to select, and Esc to exit." << std::endl;
			system("pause");
			break;
		case 4:
			system("cls");
			selectmenufunc(editmenu);
		case 5:
			exit(0);
		}
	}
	else {//Editmenu
		switch (select) {
		case 0:
			edit(chromepathoption);
			break;
		case 1:
			edit(websiteoption);
			break;
		case 2:
			edit(portoption);
			break;
		case 3:
			changelanguage();
			break;
		case 4:
			system("cls");
			selectmenufunc(mainmenu);
		}
	}
}

void modelA() {
	std::cout << "Model A selected." << std::endl;
	system("pause");
}

void modelB() {
	std::cout << "Model B selected." << std::endl;
	system("pause");
}

void modelC() {
	std::cout << "Model C selected." << std::endl;
	system("pause");
}

void selectmenufunc(const Menu& menunow) {
	int selectmenu = 0;
	while (true) {
		inputmenu(menunow,selectmenu);
		int rc = receivekey();
		switch (rc) {
		case 10001:
			if (selectmenu < menunow.menu.size() - 1) {
				selectmenu++;
				break;
			}
			else {
				selectmenu = 0;
				break;
			}
		case 10002:
			if (selectmenu > 0) {
				selectmenu--;
				break;
			}
			else {
				selectmenu = menunow.menu.size() - 1;
				break;
			}
		case 10003:
			exit(0);
		case 10004:
			manager(selectmenu,menunow.recent_menu);
		}
		system("cls");
	}
}

void edit(Options option) {
	std::cout << "The default "<<option.optionname<<" is " << option.optioncons << " Are you sure you want to change it?(y/n)" << std::endl;
	char choose;
	try {
		std::cin >> choose;
	}
	catch (...) {
		std::cout << "Invalid input. The website will not be changed." << std::endl;
	}
	if (choose == 'y'||choose == 'Y') {
		std::cout << "Please enter the new " << option.optionv << "(Please input like "<<option.optionnotcie<<"):" << std::endl;
		std::string changeresult;
		std::getline(std::cin, changeresult);
		if (changeresult.find(option.optionchecker) == std::string::npos) {
			std::cout << "You may not input correctly->Please check your path has "<<option.optionchecker << std::endl;
			system("cls");
			selectmenufunc(editmenu);
		}
		if (option.optionchecker == "w") {
			website = changeresult;//Update
		}
		else if (option.optionchecker == "c") {
			chromePath =changeresult;//Update
		}
		else {
			port = changeresult;//Update
		}
			std::cout << "The "<<option.optionname<<" has been changed to : " << changeresult << " successfully!" << std::endl;
	}
	else if (choose != 'n'&& choose != 'N') {
		std::cout << "Invalid input. The "<<option.optionname<<" will not be changed." << std::endl;
		selectmenufunc(editmenu);
	}
	system("pause");
}

void launchChrome() {
	char tempPath[MAX_PATH];
	DWORD len = GetEnvironmentVariable("TEMP", tempPath, MAX_PATH);
	userDataDir = (len > 0 && len < MAX_PATH) ? std::string(tempPath) + "\\chrome-debug-profile" : "C:\\temp\\chrome-debug-profile";

	std::string cmd = "\"" + chromePath + "\" --remote-debugging-port=" + port +
		" --user-data-dir=\"" + userDataDir + "\"" +
		" --new-window " + website;
	std::vector<char> cmdLine(cmd.begin(), cmd.end());
	cmdLine.push_back('\0');

	STARTUPINFO si = { sizeof(STARTUPINFO) };
	PROCESS_INFORMATION pi = {};
	if (CreateProcess(
		NULL,
		cmdLine.data(),
		NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);
	}
	else {
		std::cout << "Failed to start. Error code：" << GetLastError() << std::endl;
		return;
	}

	for (int i = 0; i < 50; ++i) {
		net::io_context ioc;
		tcp::resolver resolver(ioc);
		beast::tcp_stream stream(ioc);
		beast::error_code ec;
		auto endpoints = resolver.resolve("127.0.0.1", port, ec);
		if (!ec) {
			stream.connect(endpoints, ec);
			if (!ec) {
				std::cout << "Chrome launched successfully and TCP connection established.\n";
				return;
			}
		}
		Sleep(200);
	}

	std::cout << "Chrome launched, but TCP connection was not established." << std::endl;
}

std::string getresponse() {
	http::request<http::string_body> req{ http::verb::get, "/json", 11 };
	req.set(http::field::host, "localhost:9222");
	req.set(http::field::user_agent, "Boost-Beest");
	http::write(http_stream, req);
	beast::flat_buffer buffer;
	http::response<http::string_body> res;
	http::read(http_stream, buffer, res);
	if (res.result_int() != 200) {
		std::cout << "The Chrome didn't response." << std::endl;
	}
	else {
		std::string json_text = res.body();
		return json_text;
	}
}

std::string getjs(std::string prekey) {
	std::string request1 = R"((function() {
        var full = document.documentElement.outerHTML;
        var marker = ')" + prekey;
	std::string request2 = R"(';
        var index = full.indexOf(marker);
        if (index !== -1) {
            return full.substring(index + marker.length);
        } else {
            return full;
        }
    })())";
	return request1 + request2;
}

std::pair<std::string,std::string> Keypair() {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::string hex_chars = "0123456789ABCDEF";
	std::string hexresult = "";
	std::uniform_int_distribution<> dis(0, 15);
	for (int i = 0;i < 4;i++) {
		hexresult += hex_chars[dis(gen)];
	}
	time_t now = time(0);
	std::string serialnumstr = std::to_string(serialnum);
	std::string nowstr = std::to_string(now);
	std::string frontkey = "~ZF" + serialnum + nowstr + hexresult + "FZ~";//frontkeygenerate
	std::string endkey = "~ZE" + serialnum + nowstr + hexresult + "EZ~";//frontkeygenerate
	std::pair <std::string, std::string> keypair = { frontkey,endkey };
	return keypair;
}

void connect(std::string res_json) {
	auto pages = nlohmann::json::parse(res_json);
	std::string new_localserver = "localhost:" + port;
	for (const auto& page : pages) {
		if (page.contains("url") && page["url"].is_string()) {
			std::string url = page["url"].get<std::string>();
			if (page.contains("webSocketDebuggerUrl") && page["webSocketDebuggerUrl"].is_string()) {
				std::string debuggerurl = page["webSocketDebuggerUrl"].get<std::string>();
				int num = 5 + new_localserver.length();
				debuggerurl.erase(debuggerurl.begin(), debuggerurl.begin() + num);//divide
				URLmap[url] = debuggerurl; ///match
			}
			else {
				std::cout << "Didn't find debuggerurl." << std::endl;
				exit(0);
			}
		}
		else {
			std::cout << "Didn't find any URL! It seems like you haven't opened any website.\nPlease try again." << std::endl;
			exit(0);
		}
	}
	bool foundKey = false;
	for (std::map<std::string, std::string>::iterator urlmapchecker = URLmap.begin();urlmapchecker != URLmap.end();++urlmapchecker) {
		try {
			net::io_context ws_ioc;
			tcp::resolver ws_resolver(ws_ioc);
			websocket::stream<tcp::socket> ws(ws_ioc);
			auto endpoints = ws_resolver.resolve("127.0.0.1", port);
			net::connect(ws.next_layer(), endpoints);
			std::cout << "Socket transferred to Websocket stream successfully!" << std::endl;
			ws.handshake(new_localserver, urlmapchecker->second);
			ws.text(true);
			json request;
			request["id"] = id;
			request["method"] = "Runtime.evaluate";
			std::string const& prekey = globalkeypair.first;
			std::string expression = "(function(){var marker=" + json(prekey).dump() + ";var sources=[document.body?document.body.innerText:'',document.body?document.body.textContent:'',document.documentElement.outerHTML];for(var i=0;i<sources.length;i++){var full=sources[i]||'';var index=full.lastIndexOf(marker);if(index!==-1)return {found:true,text:full.substring(index+marker.length)};}return {found:false,text:''};})()";
			request["params"]["expression"] = expression;
			request["params"]["returnByValue"] = true;
			ws.write(net::buffer(request.dump()));
			beast::flat_buffer buffer;
			ws.read(buffer);
			std::string html_json = beast::buffers_to_string(buffer.data());
			auto html_res = json::parse(html_json);
			if (html_res.contains("error")) {
				std::cerr << "CDP error:\n" << html_res["error"]["message"] << std::endl;
				exit(0);
			}
			if (html_res.contains("result") && html_res["result"].contains("result") && html_res["result"]["result"].contains("value")) {
				auto value = html_res["result"]["result"]["value"];
				if (!value.value("found", false)) {
					std::cout << "Didn't find specified key in " << urlmapchecker->first << std::endl;
					continue;
				}
				std::string html = value.value("text", "");
				//TEST
				std::ofstream out_html("savehtmltest.html", std::ios::binary);
				out_html << html;
				if (!out_html.good()) {
					std::cerr << "Error occurred while writing to file!" << std::endl;
					exit(0);
				}
				foundKey = true;
				break;
				//TEST
			}
			else {
				std::cerr << "Unexceppted result." << std::endl;
				exit(0);
			}
		}
		catch (beast::system_error const& e) {
			std::cerr << "Failed to finish handshake,because " << e.what() << std::endl;
			exit(0);
		}
		std::cout << "Websocket handshake succeeded!" << std::endl;
	}
	if (!foundKey) {
		std::cout << "Didn't find specified key." << std::endl;
	}
	system("pause");
	system("cls");
}

void reconnect(){
	std::cout << "TODO" << std::endl;
	//TODO
}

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

std::string generatetext() {//后期加传参
	if (languageisEN) {
		std::string returnedtextEN = "";//TODO
		return returnedtextEN;
	}
	else {
		std::string returnedtextCH = consttextCH + globalkeypair.first + "和" + globalkeypair.second;
		return returnedtextCH;
	}
}

void changelanguage() {
	int languageresult;
	while (true) {
		try {
			std::cin >> languageresult;
			break;
		}
		catch (...) {
			std::cout << "Invalid input";
		}
	}
	if (languageresult == 1) {
		languageisEN = true;
	}
	else {
		languageisEN = false;
	}
}

void paste() {
	keybd_event(VK_CONTROL, 0, 0, 0);
	keybd_event('V', 0, 0, 0);
	keybd_event('V', 0, KEYEVENTF_KEYUP, 0);
	keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
}
//todolist:
//1.实现查找到关键块（注意记录有效prompt）->现阶段情况：已经完成密钥生成并查找模块，需要完成自动提供prompt逻辑后方可测试。
//2.函数封装html获取代码（注意直接在str中就用指针完成裁剪后记录）
// 3.实现单个Mutation Observer监听回复完成事件并自动记录
// 4.实现多线程监听和记录
// 5.实现自动输入
// 6.实现广播逻辑（正式beta）
//7.优化html获取代码
//8.持续优化查找算法
