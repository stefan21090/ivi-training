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
    void waitPop(CanFrame& frame);
    std::size_t size() const;

    private:
    std::queue<CanFrame> frames_;
    mutable std::mutex mutex_;
    std::condition_variable frameReady_;
};
