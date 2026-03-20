  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <unistd.h>
  #include <cstring>
  #include <iostream>

  #define PORT 8080

  int main() {

    int client = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    if(inet_pton(AF_INET, "127.0.0.1",&serv_addr.sin_addr) <= 0){
      std::cerr << "Invalid address / Address not supported" << std::endl;
      return -1;
    }

    connect(client,(struct sockaddr *)&serv_addr, sizeof(serv_addr));

    std::cout << "Подключено к серверу!" << std::endl;

    //char *hello = "hello from client";
   // while(true){
      std::string hello;
      hello = 
        "POST /tools/nmap HTTP/1.1\r\n"
        "Host: example.com\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: 27\r\n"  // Обновите длину
        "\r\n"
        "{\"target\":\"value\"}";  // ✅ Правильный JSON

      std::string cl;
      cl = 
        "GET /tools/0 HTTP/1.1\r\n"
        "Host: example.com\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: 27\r\n"  // Обновите длину
        "\r\n"
        "{\"target\":\"value\"}";  // ✅ Правильный JSON
      send(client,hello.c_str(), strlen(hello.c_str()),0 );
      std::cout <<"Message sent"<< std::endl;
      char buffer[1024];
      int bytes =recv(client,buffer,sizeof(buffer)-1,0);
      std::cout <<buffer  << std::endl;



    sleep(6);

      send(client,cl.c_str(), strlen(cl.c_str()),0 );
      std::cout <<"Message sent"<< std::endl;
      char buffer_2[1024];
      int bytes_2 =recv(client,buffer_2,sizeof(buffer_2)-1,0);
      std::cout <<buffer_2  << std::endl;
      /*char buffer[1024];
      int bytes =recv(client,buffer,sizeof(buffer)-1,0);
      if (bytes > 0) {
      buffer[bytes] = '\0';  // ← ВАЖНО! Добавляем нулевой символ
      std::cout << buffer;
    }*/
//}


    return 0;
  }

