#pragma once

#include<array>
#include<atomic>
#include<cstddef>
#include<type_traits>

namespace engine::core{

    template<typename T, std::size_t N>
    class SPSCQueue{
        static_assert(N>1, "Queue needs at least 2 slots");
        static_assert(N & (N-1U) == 0U, "Capacity must be a power of 2")

        struct alignas(128U) Cursor{
            std::atomic<std::uint64_t> value{0};
        }

    private:
        Cursor head_{};
        Cursor tail_{};

        static constexpr std::size_t MASK = n-1U;
        std::array<T,N> buffer_ {};

    public:
        bool push(const T &value){
            const std::uint64_t tail = tail_.value.load(std::memory_order_relaxed);
            const std::uint64_t head = head_.value.load(std::memory_order_acquire);

            if((tail-head) == N){
                return false;
            }
            buffer_[tail & MASK] = value;
            tail_.value.store(tail + 1U, std::memory_order_release);
            return true;
        }

        bool pop(T &value){
            const std::uint64_t head = head_.value.load(std::memory_order_relaxed);
            const std::uint64_t tail = tail_.value.load(std::memory_order_acquire);

            if(head==tail){
                return false;
            }

            value = buffer_[head&MASK];
            head_.value.store(head + 1U, std::memory_order_release);
            return true;

        }

        bool empty() const noexcept{
            return head_.value.load(std::memory_order_acquire) == tail_.value.load(std::memory_order_acquire);

        }
    };

}
