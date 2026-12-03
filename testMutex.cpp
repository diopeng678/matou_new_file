#include <iostream>
#include <mutex>
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include "Mutex.hpp"

using namespace MutexModule;

int ticket = 1000;

class ThreadData
{
   public:
    ThreadData(const std::string &n, Mutex &lock)
        : name(n),
          lockp(&lock)
    {

    }
    ~ThreadData() {}
    std::string name;
    Mutex *lockp;
};

void* route(void* arg)
{
    ThreadData* td = static_cast<ThreadData*>(arg);
    while(1)
    {
        LockGuard guard(*(td->lockp)); // LockGuard对象创建时会调用lock()方法加锁，析构时会调用unlock()方法解锁
        if(ticket > 0)
        {
            usleep(1000);
            std::cout << td->name << "卖票，票号为：" << ticket-- << std::endl;
        }
        else
        {
            std::cout << td->name << "票已售完" << std::endl;
            break;
        }
        usleep(1000);
    }
    return nullptr;  
}

int main()
{
    {
        int a = 10;
    }

    int a = 20;

    Mutex lock;
    pthread_t t1, t2, t3, t4;
    ThreadData *td1 = new ThreadData("thread 1", lock);
    pthread_create(&t1, NULL, route, td1);

    ThreadData *td2 = new ThreadData("thread 2", lock);
    pthread_create(&t2, NULL, route, td2);

    ThreadData *td3 = new ThreadData("thread 3", lock);
    pthread_create(&t3, NULL, route, td3);

    ThreadData *td4 = new ThreadData("thread 4", lock);
    pthread_create(&t4, NULL, route, td4);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);

    // pthread_mutex_destroy(&lock);
    return 0;
}