#pragma once

#include <functional>
#include <future>
#include<iostream>
#include<string>
#include<string.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include"Log.hpp"

const int defaultfd = -1;

using namespace LogModule;

using func_t = std::function<std::string(const std::string&)>;

class Udpserver
{
public:
    Udpserver(uint16_t port, func_t func)
    : _socketfd(defaultfd),
      _port(port),
      _isrunning(false),
      _func(func)
            {
            }
    void Init()
    {
        //建立套接字
        _socketfd = socket(AF_INET,SOCK_DGRAM,0);
        if(_socketfd < 0)
        {
            LOG(LogLevel::FATAL) << "socket fail !" <<_socketfd;
            exit(1);
        }
        LOG(LogLevel::INFO) << "socket sucess !!!" <<_socketfd;

        struct sockaddr_in local;
        bzero(&local, sizeof(local));
        local.sin_family = AF_INET;
        local.sin_port = htons(_port);
        local.sin_addr.s_addr = INADDR_ANY;  
        int n = bind(_socketfd, (const struct sockaddr*) &local, sizeof(local));
        if(n < 0)
        {
            LOG(LogLevel::FATAL) << "bind error !!!";
            exit(1);
        }
        LOG(LogLevel::INFO)<< "Bind Success , socket :"<< _socketfd;
    }

    void Start()
    {
        _isrunning = true;
        while(_isrunning)
        {
            char buffer[1024];
            struct sockaddr_in peer;
            socklen_t len = sizeof(peer);
            ssize_t s = recvfrom(_socketfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr *) &peer, &len);
            if(s > 0)
            {
                int peer_port = ntohs(peer.sin_port);
                std::string peer_ip = inet_ntoa(peer.sin_addr);//4字节风格的ip -> 点分十进制的IP
                buffer[s] = 0;
                std::string result = _func(buffer);
                sendto(_socketfd, result.c_str(),result.size(), 0, (struct sockaddr *) &peer,len);
            }   
            
        }
    }

    ~Udpserver()
    {

    };

private:
    int _socketfd;
    u_int16_t _port;
    //std::string _ip;//字符串风格 , 点分十进制
    bool _isrunning;
    func_t _func; 

};
