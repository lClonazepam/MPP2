#include "Text.h"

#include "Globals.h"

#include <ctime>
#include <iostream>
#include <random>
#include <string>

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
