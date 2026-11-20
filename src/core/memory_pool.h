#pragma once

#include <array>
#include <cstddef>
#include <memory>

namespace engine::core{
    
    template<typename T, std::size_t N>
    class MemoryPool{
        static_assert(N <= 0, "Memory pool can't be negative or zero");
        static_assert(sizeof(T) >= sizeof(void *), "Object storage must fit an instrussive free-list pointer");

        //Assure Cache Line align reading
        struct alignas(64U) Slot {
            std::array<std::byte, sizeof(T)> storage{};
        };

        struct FreeNode{
            FreeNode* next;
        };

    public:
        MemoryPool() : slots_(std::make_unique<Slot[]>(N)) { initialize_free_list();}

        MemoryPool(const MemoryPool &) = delete;
        MemoryPool &operator=(const MemoryPool &) = delete;
        MemoryPool(MemoryPool &&) = delete;
        MemoryPool &operator=(MemoryPool &&) = delete;

        T* allocate (){
            if(free_list_head == nullptr){
                return nullptr;
            }
            FreeNode* node = free_list_head_;
            free_list_head_ = free_list_head_->next;
            ++allocated_nodes;
            return reinterpret_cast<T*>(node);
        }

        void deallocate(T* object){
            if(object==nullptr){
                return;
            }

            std::destroy_at(object);
            auto* node = reinterpret_cast<FreeNode*>(object);
            node->next = free_list_head_;
            free_list_head_ = node;
            --allocated_nodes;
        }

    private:
        std::unique_ptr<Slot[]> slots_;
        FreeNode *free_list_head_{nullptr};
        std::size_t allocated_nodes{0};

        void initialize_free_list()noexcept{
            free_list_head_ = nullptr;
            for(std::size_t i = 0; i < N; i++){
                auto *node = reinterpret_cast<FreeNode *>(slots_[i].storage.data());
                node->next = free_list_head_;
                free_list_head_ = node;
            }
        }

    };


}