#include "frame_queue.h"

void FrameQueue::push(const CanFrame& frame) {
    std::lock_guard<std::mutex> lock(mutex_);
    frames_.push(frame);
    frameReady_.notify_one();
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

bool FrameQueue::waitPop(CanFrame& frame){
    std::unique_lock<std::mutex> lock(mutex_);
    while(frames_.empty() && !closed_){
        frameReady_.wait(lock); //finchè la fila è vuota, dormi
    }
    if(frames_.empty()){
        return false;
    }
    frame = frames_.front();
    frames_.pop();
    return true;
}

void FrameQueue::close(){
    std::lock_guard<std::mutex> lock(mutex_);
    closed_=true;
    frameReady_.notify_all();
}
