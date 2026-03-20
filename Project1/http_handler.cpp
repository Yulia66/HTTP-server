#include <iostream>
#include <thread>
#include <string>
#include <sstream>
#include <map>
#include <vector>
#include <cctype>
#include "parser.h"
#include "models.h"
#include "http_handler.h"
#include "task_manager.hpp"
#include <nlohmann/json.hpp>

using json = nlohmann::json;


 TaskManager task(6);
std::string handle_http_request(const ParsedHTTP& request) {
    // ПОКА ТОЛЬКО ЭТО! Просто ответ на /
    if (request.method == "GET" && request.path == "/") {
        return "HTTP/1.1 200 OK\r\n"
               "Content-Type: text/plain\r\n"
               "Content-Length: 12\r\n"
               "\r\n"
               "Hello World!";
    }


    //NMAP
    if((request.method == "POST" && request.path == "/tools/nmap")){

        json data = json::parse(request.body);
        if(!data.contains("target")){
            throw std::logic_error("Missing target field");
        }

        NmapUtil nmap;
        nmap.target = data["target"];

        if(data.contains("ports")){
            nmap.ports = data["ports"];
        }
        if(data.contains("port_range")){
            nmap.ports = data["port_range"];
        }
        std::vector<std::string> com = build_command(nmap);
        std::string task_id = std::to_string(task.submit_task(com));
       


       return "HTTP/1.1 202 Accepted\r\n"
               "Content-Type: application/json\r\n"
               "Content-Length: " + std::to_string(27 + task_id.length()) + "\r\n"
               "\r\n"
               "{\"task_id\":\"" + task_id + "\",\"status\":\"pending\"}";
    }


     if (request.method == "GET" && request.path.find("/tools/") == 0) {
        std::string s = request.path.substr(7);
        if(s.empty()){
            return "HTTP/1.1 400 Bad Request\r\n"
                   "Content-Length: 0\r\n\r\n";
        }
        
        int id = std::stoi(s);
        return task.get_status(id);
    
     }
    
    
    // Все остальное - 404
    return "HTTP/1.1 404 Not Found\r\n"
           "Content-Length: 0\r\n\r\n";
}
