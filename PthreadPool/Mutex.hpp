#pragma once
#include<pthread.h>
#include<iostream>

namespace MutexModule
{
    class Mutex
    {
    public:
        Mutex()
        {
            pthread_mutex_init(&mutex, NULL);
        } 
        void lock()
        {
            pthread_mutex_lock(&mutex);
        }
        void unlock()
        {
            pthread_mutex_unlock(&mutex);
        }
        ~Mutex()
        {
            pthread_mutex_destroy(&mutex);
        }
         pthread_mutex_t *Get()
        {
            return &mutex;
        }
    private:
        pthread_mutex_t mutex;

    };

    class LockGuard
    {
    public:
        LockGuard(Mutex& m):mutex(m)
        {
            mutex.lock();
        }
        ~LockGuard()
        {
            mutex.unlock();
        }

        private:
            Mutex& mutex;
    };
};

