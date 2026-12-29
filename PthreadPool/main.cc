#include "Log.hpp"
#include "ThreadPool.hpp"
#include <functional>

int main()
{
    using namespace LogModule;
    Enable_Console_Log_Strategy();

    using Task = std::function<void()>;
    ThreadPoolModule::ThreadPool<Task> pool(3);

    if (!pool.Start())
    {
        LOG(LogLevel::ERROR) << "Failed to start thread pool";
        return 1;
    }

    for (int i = 0; i < 10; ++i)
    {
        if (!pool.Enqueue([i] {
                LOG(LogLevel::INFO) << "Running task " << i;
            }))
        {
            LOG(LogLevel::ERROR) << "Failed to enqueue task " << i;
            return 1;
        }
    }

    pool.Stop();
    return 0;
}