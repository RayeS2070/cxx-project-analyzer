#pragma once

#include <atomic>
#include <memory>

struct CancellationToken {
    std::atomic<bool> cancelled{false};
    void cancel() { cancelled.store(true, std::memory_order_relaxed); }
    [[nodiscard]] bool is_cancelled() const { return cancelled.load(std::memory_order_relaxed); }
};
using CancellationTokenPtr = std::shared_ptr<CancellationToken>;
