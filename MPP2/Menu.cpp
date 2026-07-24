#include "Menu.h"

#include "Browser.h"
#include "Globals.h"
#include "Text.h"

#include <conio.h>
#include <cstdlib>
#include <iostream>
#include <string>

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
