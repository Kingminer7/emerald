#pragma once

#include <asp/sync/Mutex.hpp>
#include <arc/time/Sleep.hpp>

namespace emerald::utils {
    // Thank you dank
    /// Async rate limiter. Used by icon cache.
    struct RateLimiter {
        asp::Duration interval;
        asp::Mutex<asp::Instant> nextPermit {asp::Instant::now() };

        auto wait() {
            asp::Instant deadline;
            auto now = asp::Instant::now();

            {
                auto guard = nextPermit.lock();
                deadline = std::max(now, *guard);
                *guard = deadline + interval;
            }

            return arc::sleepUntil(deadline);
        }
    };
}