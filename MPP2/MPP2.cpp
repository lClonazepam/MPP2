#include "MPP2.h"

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
