# pragma once

#include<iostream>
#include<pthread.h>
#include"Mutex.hpp"

using namespace MutexModule;

namespace CondModule 
{
    class Cond
    {
        public:
        Cond()
        {
            pthread_cond_init(&cond, NULL);
        }
        void Wait(Mutex& mutex)
        {
            int n = pthread_cond_wait(&cond, mutex.Get());
        }

        void Signal()
        {
            pthread_cond_signal(&cond);
        }

        void Broadcast()
        {
            int n = pthread_cond_broadcast(&cond);
        }

        ~ Cond()
        {
            pthread_cond_destroy(&cond);
        }
        private:
        pthread_cond_t cond;
    };
    

   
}