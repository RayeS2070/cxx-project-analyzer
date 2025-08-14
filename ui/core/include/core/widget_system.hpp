#pragma once

#include <core/widget.hpp>

#include <concepts>
#include <deque>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include <anyany/anyany.hpp>

#include <entt/entity/fwd.hpp>
#include <entt/entt.hpp>

namespace cxxa::ui::core {

int RunDeamon(std::span<std::string_view> args);

class WidgetSystem {
public:
    explicit WidgetSystem();
    ~WidgetSystem();

    WidgetSystem(const WidgetSystem&) = delete;
    WidgetSystem& operator=(const WidgetSystem&) = delete;

    WidgetSystem(WidgetSystem&& other) noexcept;
    WidgetSystem& operator=(WidgetSystem&& other) noexcept;

    template <std::constructible_from<entt::entity> W>
        requires(std::constructible_from<AnyWidget, W>)
    [[nodiscard]] auto CreateWidget() -> AnyWidget&
    {
        auto& widget = widgets_list_.emplace_back();
        widget.emplace<W>(context_.create());
        return widget;
    }

    auto RegisterChildWidget(const AnyWidget& child) -> void;
    auto RegisterChildWidget(const AnyWidget& parent, const AnyWidget& child) -> void;

    template <typename Component>
    auto AddComponent(const AnyWidget& widget, Component&& component)
    {
        auto entity = aa::invoke<methods::Entity>(widget);
        context_.emplace_or_replace<std::decay_t<Component>>(entity, std::forward<Component>(component));
    }

    auto RunRender(render::Context& render_context) -> void;

private:
    auto Render(const std::vector<entt::entity>& children, render::Context& render_context) -> void;

    friend auto swap(WidgetSystem& lhs, WidgetSystem& rhs) noexcept -> void;

    // multiindex ?
    std::deque<AnyWidget> widgets_list_;

    entt::registry context_;
    entt::entity root_;
};

} // namespace cxxa::ui::core
