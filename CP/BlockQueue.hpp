#pragma once
#include<iostream>
#include<pthread.h>
#include<queue>

const int defaultcapa = 10;

template<typename T>
class BlockQueue
{ 
    private:
    bool IsFull()
    {
        return _q.size() == _cap;
    }
    bool IsEmpty()
    {
        return _q.size() == 0;
    }
    public:
    BlockQueue(int cap = defaultcapa):_cap(cap),_csleep_num(0),_psleep_num(0)
    {
        pthread_mutex_init(&_mutex,NULL);
        pthread_cond_init(&_full_cond,NULL);
        pthread_cond_init(&_empty_cond,NULL);
    }


    void Epueue(const T& in)
    {   //生产者
        pthread_mutex_lock(&_mutex);
        while(IsFull())
        {
            _psleep_num++;
            std::cout << "生产者休眠中" << std::endl;
            pthread_cond_wait(&_full_cond,&_mutex);
            _psleep_num--;
        }
        _q.push(in);
        if(_csleep_num > 0)
        {
            pthread_cond_signal(&_empty_cond);
            std::cout << "唤醒消费者" << std::endl;
        }
        pthread_mutex_unlock(&_mutex);
    }

    T pop()
    {
        //消费者
        pthread_mutex_lock(&_mutex);
        while(IsEmpty())
        {
            _csleep_num++;
            std::cout << "消费者休眠中" << std::endl;
            pthread_cond_wait(&_empty_cond,&_mutex);
            _csleep_num--;
        }
        T data = _q.front();
        _q.pop();
        if(_psleep_num > 0)
        {
            pthread_cond_signal(&_full_cond);
            std::cout << "唤醒生产者" << std::endl;
        }

        pthread_mutex_unlock(&_mutex);
        return data;

    }

    ~BlockQueue()
    {
        pthread_mutex_destroy(&_mutex);
        pthread_cond_destroy(&_full_cond);
        pthread_cond_destroy(&_empty_cond);
    }

    

    private:
    std::queue<T> _q;//临界区资源
    int _cap;//队列容量大小

    pthread_mutex_t _mutex;
    pthread_cond_t _full_cond;
    pthread_cond_t _empty_cond;

    int _csleep_num;//消费者休眠个数
    int _psleep_num;//生产者休眠个数

};
