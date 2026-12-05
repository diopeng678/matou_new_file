#pragma once
#include <functional>
#include <iostream>
#include <unistd.h>

// 定义一个任务类型
using task_t = std::function<void()>;

void download() {
    std::cout << "下载任务运行中" << std::endl;
    sleep(3);
}

class Task {
    public:
    Task(){}
    Task(int x ,int y):_x(x),_y(y)
    {

    }
    void Execute() 
    {
        _result = _x + _y;
    }

    int X(){return _x;}
    int Y(){return _y;}
    int Result(){return _result;}

    private:
    int _x;
    int _y;
    int _result;
};