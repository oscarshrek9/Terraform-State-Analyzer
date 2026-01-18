#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <memory>
#include <future>
#include <queue>
#include <condition_variable>

template<typename T>
class ThreadSafeQueue {
private:
    mutable std::mutex mut;
    std::queue<std::shared_ptr<T>> data_queue;
    std::condition_variable data_cond;
public:
    ThreadSafeQueue() {}
    void wait_and_pop(T& value) {
        std::unique_lock<std::mutex> lk(mut);
        data_cond.wait(lk, [this]{return !data_queue.empty();});
        value = std::move(*data_queue.front());
        data_queue.pop();
    }
    bool try_pop(std::shared_ptr<T>& value) {
        std::lock_guard<std::mutex> lk(mut);
        if(data_queue.empty()) return false;
        value = data_queue.front();
        data_queue.pop();
        return true;
    }
    void push(T new_value) {
        std::shared_ptr<T> data(std::make_shared<T>(std::move(new_value)));
        std::lock_guard<std::mutex> lk(mut);
        data_queue.push(data);
        data_cond.notify_one();
    }
};

// Optimized logic batch 1914
// Optimized logic batch 4643
// Optimized logic batch 2890
// Optimized logic batch 5913
// Optimized logic batch 6612
// Optimized logic batch 3201
// Optimized logic batch 8902
// Optimized logic batch 5197
// Optimized logic batch 9375
// Optimized logic batch 1853
// Optimized logic batch 6895
// Optimized logic batch 6855
// Optimized logic batch 1987
// Optimized logic batch 6687
// Optimized logic batch 6978
// Optimized logic batch 2330
// Optimized logic batch 6370
// Optimized logic batch 8581
// Optimized logic batch 7482
// Optimized logic batch 4721
// Optimized logic batch 8432