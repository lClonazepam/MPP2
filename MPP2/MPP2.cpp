#include <iostream>
#include <conio.h>
#include <vector>
#include <fstream>
#include <string>
#include <boost/beast/websocket.hpp>
#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <nlohmann/json.hpp>

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = net::ip::tcp;
using json = nlohmann::json;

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

int receivekey();
void edit(Options option);
void inputmenu(const Menu& menunow, int& selectmenu);
void manager(int& select, const int& recentmenu);
void modelA();
void modelB();
void modelC();
void Editmodel();
void selectmenufunc(const Menu& menunow);

const Menu mainmenu({ "1.Groupchat mode","2.Assemblyline mode","3.Hierarchical Supervisor-Worker Mode","4.Help","5.Edit","6.Exit" }, 0);
const Menu editmenu({ "1.Edit chromepath", "2.Edit website of ai", "3.Edit port","4.Back to main menu" }, 1);
const Options chromepathoption("chromepath", "\"C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe\"", "chromepath", "X:\\xxx\\xxx\\chrome.exe", "chrome.exe", 'c');
const Options websiteoption("website", "https://grok.com", "website", "https://xxxx.com", "http", 'w');
const Options portoption("port", "9222", "port", "9222", "9222", 'p');
std::string chromePath = "\"C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe\"";//default chrome path
std::string website = "https://grok.com";//default website
std::string port = "9222";//default port
std::string syscommand = chromePath + " --remote -debugging -port=" + port + " --user-data-dir = %TEMP% \\chrome-debug-profile--new-window " + website;

int main() {
	system(syscommand.c_str());
	net::io_context ioc;
	tcp::resolver resolver(ioc);
	beast::tcp_stream http_stream(ioc);
	try {
		auto endpoint = resolver.resolve("localhost", port);
		http_stream.connect(endpoint);
	}
	catch (...) {
		std::cout << "Failed to connect to the specified port. Please check if the port is correct and if the Chrome browser is running." << std::endl;
		return 0;
	}
	std::cout << "The chrome has already opened.\nPlease make sure you are ready to begin:You need open all of pages that you need and close those you don't need it." << std::endl;
	system("pause");
	selectmenufunc(mainmenu);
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
			chromePath = "'" + changeresult + "'";//Update
		}
		else {
			port = changeresult;//Update
		}
			std::cout << "The "<<option.optionname<<" has been changed to : " << changeresult << " successfully!" << std::endl;
	}
	else if (choose != 'n'||choose != 'N') {
		std::cout << "Invalid input. The "<<option.optionname<<" will not be changed." << std::endl;
		selectmenufunc(editmenu);
	}
	system("pause");
}