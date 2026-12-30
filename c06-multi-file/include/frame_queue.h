#pragma once

#include "can_frame.h"

#include <cstddef>
#include <queue>
#include <mutex>

class FrameQueue {
    public:
    void push(const CanFrame& frame);
    bool tryPop(CanFrame& frame);
    std::size_t size() const;

    private:
    std::queue<CanFrame> frames_;
    mutable std::mutex mutex_;
};
