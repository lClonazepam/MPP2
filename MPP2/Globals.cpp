#include "Globals.h"

net::io_context ioc;
tcp::resolver resolver(ioc);
beast::tcp_stream http_stream(ioc);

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
