#include "Browser.h"

#include "Globals.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>
#include <windows.h>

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
