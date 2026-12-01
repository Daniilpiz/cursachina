#pragma once
#include <mutex>
#include <condition_variable>

class SimpleBarrier {
public:
    explicit SimpleBarrier(int count) : count_(count) {}

    void wait() {
        std::unique_lock<std::mutex> lk(m_);
        int gen = generation_;
        if (++waiting_ == count_) {
            waiting_ = 0;
            ++generation_;
            cv_.notify_all();
        } else {
            cv_.wait(lk, [this, gen] { return gen != generation_; });
        }
    }

private:
    std::mutex m_;
    std::condition_variable cv_;
    int count_;
    int waiting_    = 0;
    int generation_ = 0;
};