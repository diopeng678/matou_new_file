#include"BlockQueue.hpp"
#include"Task.hpp"
#include<iostream>
#include<pthread.h>
#include<unistd.h>

// void *consumer(void *arg)
// {
//     BlockQueue<task_t> *bq = static_cast<BlockQueue<task_t>*>(arg);
//     while(1)
//     {
//         sleep(10);
//         std::cout << "消费者消费任务" << std::endl;
//         task_t t = bq->pop();
//         t();
//     }
// }

// void *producer(void *arg)
// {
//     BlockQueue<task_t> *bq = static_cast<BlockQueue<task_t>*>(arg);
//     while(1)
//     {
//         std::cout << "生产者生产任务" << std::endl;
//         bq ->Epueue(download);
//     }
// }

// int main()
// {
//     BlockQueue<task_t> *bp = new BlockQueue<task_t>();
//     //构建消费者线程和生产者线程

//     pthread_t c[2],p[3];
//     pthread_create(c,NULL,consumer,bp);
//     pthread_create(c+1,NULL,consumer,bp);
//     pthread_create(p,NULL,producer,bp);
//     pthread_create(p+1,NULL,producer,bp);
//     pthread_create(p+2,NULL,producer,bp);
//     pthread_join(c[0],NULL);
//     pthread_join(c[1],NULL);
//     pthread_join(p[0],NULL);
//     pthread_join(p[1],NULL);
//     pthread_join(p[2],NULL);

//     return 0;
// }

void *producer(void *arg)
{
    // 把线程参数还原成共享队列指针；生产者和消费者操作同一个队列。
    auto *bq = static_cast<BlockQueue<Task>*>(arg);
    while (1)
    {
        // 创建任务并放入队列；队列满时，Epueue 会等待消费者腾出空间。
        Task task(1, 2);
        bq->Epueue(task);
        std::cout << "生产者生产任务" << std::endl;
    }
}

void *consumer(void *arg)
{
    // 消费者也使用同一个共享队列。
    auto *bq = static_cast<BlockQueue<Task>*>(arg);
    while (1)
    {
        // 队列为空时，pop 会等待生产者放入任务。
        Task task = bq->pop();
        // 执行任务中的计算，并读取计算结果。
        task.Execute();
        std::cout << "计算结果：" << task.Result() << std::endl;
    }
}

int main()
{
    // 创建生产者和消费者共同使用的有界阻塞队列。
    BlockQueue<Task> *bp = new BlockQueue<Task>();

    // 创建 2 个消费者线程和 3 个生产者线程；传入队列指针 bp。
    pthread_t c[2],p[3];
    pthread_create(c,NULL,consumer,bp);
    pthread_create(c+1,NULL,consumer,bp);
    pthread_create(p,NULL,producer,bp);
    pthread_create(p+1,NULL,producer,bp);
    pthread_create(p+2,NULL,producer,bp);

    // 等待线程结束。当前线程函数是无限循环，因此程序会持续运行。
    pthread_join(c[0],NULL);
    pthread_join(c[1],NULL);
    pthread_join(p[0],NULL);
    pthread_join(p[1],NULL);
    pthread_join(p[2],NULL);

    return 0;
}

