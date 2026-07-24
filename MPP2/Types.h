#pragma once

#include <string>
#include <vector>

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
