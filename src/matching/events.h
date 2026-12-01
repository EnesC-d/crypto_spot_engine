#pragma once

#include <cstdint>
#include <variant>
#include <type_traits>
#include "core/types.h"


namespace engine::matching{
    enum class ReasonCode : std::uint8_t{
        NONE = 0,
        ZERO_QUANTITY,
        NEGATIVE_PRICE,
        BOOK_EMPTY,
        DUPLICATE_ORDER_ID,
        ORDER_NOT_FOUND,
        ORDER_NOT_ACTIVE,
        FOK_INSUFFICIENT_LIQUIDITY,
        POST_ONLY_WOULD_CROSS,
        INVALID_MODIFICATION,
        INVALID_ICEBERG_DISPLAY,
        ORDER_POOL_EXHAUSTED,
    };

    enum class EventType : std::uint8_t{
        ORDER_ACCEPTED,
        ORDER_RESTED,
        ORDER_REJECTED,
        ORDER_REDUCED,
        ORDER_PARTIALLY_FILLED,
        ORDER_FILLED,
        ORDER_CANCELED,
        TRADE,
    };

    struct OrderEvent{
        core::SequenceTracker sequence_num;
        core::Timestamp timestamp;
        core::OrderId order_id;
    };

    struct OrderAccepted : OrderEvent{
        core::Symbol symbol;
        core::Side side;
        core::Price price;
        core::Quantity qty;
        core::OrderType order_type;
    };

    struct OrderRested : OrderEvent{
        core::Symbol symbol;
        core::Side side;
        core::Price price;
        core::Quantity qty;
    };

    struct OrderRejected  : OrderEvent{
        ReasonCode reason_code;
    };

    struct OrderReduced  : OrderEvent{
        core::Quantity reduced_qty;
    };

    struct OrderPartiallyFilled  : OrderEvent {
        core::Quantity filled_qty;
        core::Quantity remaining_qty;
        core::Price price;
    };

    struct OrderFilled : OrderEvent{
        core::Quantity filled_qty;
        core::Price price;
    };

    struct OrderCancelled : OrderEvent{
        core::Quantity canceled_qty;
    };

    struct Trade{
        core::SequenceTracker sequence_num;
        core::Timestamp timestamp;
        core::MatchId match_id;
        core::Symbol symbol;
        core::OrderId buy_order_id;
        core::OrderId sell_order_id;
        core::Price price;
        core::Quantity qty;
    };

    /*using EventPayload = std::variant<
        OrderAccepted,
        OrderRested,
        OrderRejected,
        OrderReduced,
        OrderPartiallyFilled,
        OrderFilled,
        OrderCancelled,
        Trade
    >;*/

    struct Event{
        EventType event_type{EventType::ORDER_REJECTED};

        union Payload{
            OrderAccepted order_accepted;
            OrderRested order_rested;
            OrderRejected order_rejected;
            OrderReduced order_reduced;
            OrderPartiallyFilled order_part_filled;
            OrderFilled order_filled;
            OrderCancelled order_cancelled;
            Trade trade;
        }payload{};

        template <typename T>
    static Event make(const T& value) noexcept {
        Event ev{};

        if constexpr (std::is_same_v<T, OrderAccepted>) {
            ev.event_type = EventType::ORDER_ACCEPTED;
            ev.payload.order_accepted = value;
        } else if constexpr (std::is_same_v<T, OrderRested>) {
            ev.event_type = EventType::ORDER_RESTED;
            ev.payload.order_rested = value;
        } else if constexpr (std::is_same_v<T, OrderRejected>) {
            ev.event_type = EventType::ORDER_REJECTED;
            ev.payload.order_rejected = value;
        } else if constexpr (std::is_same_v<T, OrderReduced>) {
            ev.event_type = EventType::ORDER_REDUCED;
            ev.payload.order_reduced = value;
        } else if constexpr (std::is_same_v<T, OrderPartiallyFilled>) {
            ev.event_type = EventType::ORDER_PARTIALLY_FILLED;
            ev.payload.order_part_filled = value;
        } else if constexpr (std::is_same_v<T, OrderFilled>) {
            ev.event_type = EventType::ORDER_FILLED;
            ev.payload.order_filled = value;
        } else if constexpr (std::is_same_v<T, OrderCancelled>) {
            ev.event_type = EventType::ORDER_CANCELED;
            ev.payload.order_cancelled = value;
        } else if constexpr (std::is_same_v<T, Trade>) {
            ev.event_type = EventType::TRADE;
            ev.payload.trade = value;
        } else {
            static_assert(!sizeof(T*), "Unsupported Event payload type");
        }

        return ev;
    }
    };
}

