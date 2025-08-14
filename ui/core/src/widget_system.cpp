#include <core/widget_system.hpp>

#include <core/components/text.hpp>
#include <core/components/transform.hpp>
#include <core/components/tree.hpp>
#include <core/widget.hpp>

#include "anyany/anyany.hpp"

#include <entt/entity/entity.hpp>
#include <entt/entity/fwd.hpp>
#include <entt/entt.hpp>

#include <spdlog/spdlog.h>
#include <vector>

namespace cxxa::ui::core {

WidgetSystem::WidgetSystem()
    : root_(context_.create())
{
}

auto Destroy(entt::entity entity, entt::registry& context) -> void
{
    auto render_targets = std::move(context.get<components::Children>(entity));
    context.destroy(entity);

    for (auto ent : render_targets.children) {
        Destroy(ent, context);
    }
}

WidgetSystem::~WidgetSystem()
{
    try {
        Destroy(root_, context_);
    } catch (...) {
        spdlog::error("");
    }
}

WidgetSystem::WidgetSystem(WidgetSystem&& other) noexcept
    : root_(context_.create())
{
    swap(*this, other);
}

WidgetSystem& WidgetSystem::operator=(WidgetSystem&& other) noexcept
{
    if (this != &other) {
        swap(*this, other);
    }
    return *this;
}

auto WidgetSystem::RegisterChildWidget(const AnyWidget& child) -> void
{
    auto& component = context_.get_or_emplace<components::Children>(root_);
    component.children.push_back(aa::invoke<methods::Entity>(child));
}

auto WidgetSystem::RegisterChildWidget(const AnyWidget& parent, const AnyWidget& child) -> void
{
    auto parent_entity = aa::invoke<methods::Entity>(parent);
    auto child_entity = aa::invoke<methods::Entity>(child);

    context_.get_or_emplace<components::Children>(parent_entity)
        .children.push_back(child_entity);

    context_.get_or_emplace<components::Parent>(child_entity)
        .parent
        = parent_entity;
}

auto WidgetSystem::RunRender(render::Context& render_context) -> void
{
    auto& render_targets = context_.get<components::Children>(root_);
    Render(render_targets.children, render_context);
}

auto WidgetSystem::Render(const std::vector<entt::entity>& children, render::Context& render_context) -> void
{
    for (auto&& child_entity : children) {
        auto child_widget_it = std::ranges::find(widgets_list_, child_entity, [](AnyWidget& widget) { return aa::invoke<methods::Entity>(widget); });
        if (child_widget_it == widgets_list_.end()) {
            continue;
        }

        auto layer_context = aa::invoke<methods::CreateContextLayer>(*child_widget_it, context_);
        render_context.Push(std::move(layer_context));

        aa::invoke<methods::Render>(*child_widget_it, context_, render_context);
        const auto& targets = context_.get_or_emplace<components::Children>(child_entity);
        Render(targets.children, render_context);

        render_context.Pop();
    }
}

auto swap(WidgetSystem& lhs, WidgetSystem& rhs) noexcept -> void
{
    lhs.widgets_list_.swap(rhs.widgets_list_);
    lhs.context_.swap(rhs.context_);
    std::swap(lhs.root_, rhs.root_);
}

}
