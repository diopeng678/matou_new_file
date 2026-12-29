#pragma  once 

#include "Log.hpp"
#include"Thread.hpp"
#include"Cond.hpp"
#include"Mutex.hpp"
#include<queue>
#include<iostream>
#include<vector>
#include<string>
#include <functional>
#include <utility>

namespace ThreadPoolModule 
{
    using namespace ThreadModule;
    using namespace LogModule;
    using namespace CondModule;
    using namespace MutexModule;

    static const int gnum = 5;
    template<typename T>
    class ThreadPool
    {
        public:
        ThreadPool(int num = gnum)
            : _num(num), _started(false), _stopping(false)
        {
            for(int i = 0; i < num; i++)
            {
                _threads.emplace_back(
                    [this](){
                        HandlerTask();
                    }
                );
            }
        }

       

        bool Start()
        {
            if (_started || _stopping)
                return false;

            _started = true;
            for (auto& thread : _threads)
            {
                if (!thread.Start())
                {
                    Stop();
                    return false;
                }
            }
            return true;
        }

        bool Enqueue(T task)
        {
            {
                LockGuard lockguard(_mutex);
                if (!_started || _stopping)
                    return false;
                _taskq.push(std::move(task));
            }
            _cond.Signal();
            return true;
        }

        void Stop()
        {
            {
                LockGuard lockguard(_mutex);
                if (_stopping)
                    return;
                _stopping = true;
            }
            _cond.Broadcast();
            for (auto& thread : _threads)
                thread.Join();
            _started = false;
        }

        void HandlerTask()
        {
            while (true)
            {
                T t;
                {
                    LockGuard lockguard(_mutex);
                    while (_taskq.empty() && !_stopping)
                    {
                        _cond.Wait(_mutex);
                    }
                    if (_taskq.empty() && _stopping)
                        return;
                    t = std::move(_taskq.front());
                    _taskq.pop();
                }
                t();
            }
        }

        ~ThreadPool()
        {
            Stop();
        }
    private:
        std::vector<Thread> _threads;
        int _num; // 线程池中，线程的个数
        std::queue<T> _taskq;
        Cond _cond;
        Mutex _mutex;
        bool _started;
        bool _stopping;
    };
}