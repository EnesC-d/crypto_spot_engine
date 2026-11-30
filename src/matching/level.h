#pragma once

#include "matching/order.h"

namespace engine::matching{
    struct alignas(64) Level{
        core::Price price{0};
        core::Quantity total_qty{0};
        std::uint32_t order_count{0};
        Order* head{nullptr};
        Order* tail{nullptr};

        void push_order(Order* order)noexcept{
            order->prev = tail;
            order->next = nullptr;
            order->parent_level = this;

            if(tail != nullptr){
                tail->next = order;
            }else{
                head = order;
            }
            
            tail = order;
            total_qty+=order->display_qty;
            ++order_count;
        }

        void remove_order(Order* order)noexcept{
            if(head == nullptr){
                return;
            }else if(order_count == 1){
                head = nullptr;
                tail = nullptr;
                return;
            }

            if(order->prev ==nullptr){
                head = order->next;
                order->next->prev = nullptr;
            }else if(order->next ==nullptr){
                tail = order->prev;
                order->prev->next = nullptr;
            }else{
                order->prev->next = order->next;
                order->next->prev = order->prev;
            }

            order->next = nullptr;
            order->prev = nullptr;
            order->parent_level = nullptr;

            total_qty-=order->display_qty;
            --order_count;
        }

        Order* front() const noexcept{
            return head;
        }

        bool is_empty() const noexcept{
            return head == nullptr;
        }
    };
}