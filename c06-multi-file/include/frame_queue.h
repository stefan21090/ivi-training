#pragma once

#include "can_frame.h"

#include <cstddef>
#include <queue>
#include <mutex>
#include <condition_variable>

class FrameQueue {
    public:
    void push(const CanFrame& frame);
    bool tryPop(CanFrame& frame);
    bool waitPop(CanFrame& frame);
    void close();
    std::size_t size() const;

    private:
    std::queue<CanFrame> frames_;
    mutable std::mutex mutex_;
    std::condition_variable frameReady_;
    bool closed_ = false;
};
