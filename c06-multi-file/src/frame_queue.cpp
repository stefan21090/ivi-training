#include "frame_queue.h"

void FrameQueue::push(const CanFrame& frame) {
    std::lock_guard<std::mutex> lock(mutex_);
    frames_.push(frame);
}

std::size_t FrameQueue::size() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return frames_.size();
}

bool FrameQueue::tryPop(CanFrame& frame){
    std::lock_guard<std::mutex> lock(mutex_);
    if(frames_.empty()){
        return false;
    }
    frame = frames_.front();
    frames_.pop();
    return true;
}
