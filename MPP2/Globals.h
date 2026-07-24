#pragma once

#include "Types.h"

#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/websocket.hpp>
#include <map>
#include <nlohmann/json.hpp>
#include <string>
#include <utility>

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = net::ip::tcp;
using json = nlohmann::json;

extern net::io_context ioc;
extern tcp::resolver resolver;
extern beast::tcp_stream http_stream;

extern const Menu mainmenu;
extern const Menu editmenu;
extern const Options chromepathoption;
extern const Options websiteoption;
extern const Options portoption;
extern std::string chromePath;
extern std::string website;
extern std::string port;
extern std::string userDataDir;
extern std::map<std::string, std::string> URLmap;
extern int id;
extern bool languageisEN;
extern int serialnum;
extern std::string consttextCH;
extern std::string consttextEN;
extern std::pair<std::string, std::string> globalkeypair;
