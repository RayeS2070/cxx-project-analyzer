#pragma once

#include <entt/fwd.hpp>

namespace cxxa::ui::core::components {

constexpr static auto kIsDebug {
#ifdef NDEBUG
    false
#else
    true
#endif
};

struct LoggableComponent {
    static void on_construct(std::string_view type, const entt::entity entt);
    static void on_update(std::string_view type, const entt::entity entt);
    static void on_destroy(std::string_view type, const entt::entity entt);
};

template <typename, bool>
struct TypedLoggableComponent { };

template <typename T>
struct TypedLoggableComponent<T, true> : LoggableComponent {
    static void on_construct([[maybe_unused]] entt::registry& registry, const entt::entity entt)
    {
        LoggableComponent::on_construct(__PRETTY_FUNCTION__, entt);
    }

    static void on_update([[maybe_unused]] entt::registry& registry, const entt::entity entt)
    {
        LoggableComponent::on_update(__PRETTY_FUNCTION__, entt);
    }

    static void on_destroy([[maybe_unused]] entt::registry& registry, const entt::entity entt)
    {
        LoggableComponent::on_destroy(__PRETTY_FUNCTION__, entt);
    }
};

template <typename T>
using TypedLoggableComponentDebug = TypedLoggableComponent<T, kIsDebug>;

template <typename T>
using TypedLoggableComponentAny = TypedLoggableComponent<T, true>;

}
