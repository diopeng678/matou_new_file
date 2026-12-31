#include <iostream>
#include <memory>
#include "UdpServer.hpp"

// 用来进行测试的
std::string defaulthandler(const std::string &message)
{
    std::string hello = "hello, ";
    hello += message;
    return hello;
}



// ./udpserver port
int main(int argc, char *argv[])
{
    if(argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " port" << std::endl;
        return 1;
    }
    // std::string ip = argv[1];
    uint16_t port = std::stoi(argv[1]);

    Enable_Console_Log_Strategy();

    std::unique_ptr<Udpserver> usvr = std::make_unique<Udpserver>(port, defaulthandler);
    usvr->Init();
    usvr->Start();
    return 0;
}