#include <core/widget.hpp>

#include <core/components/text.hpp>
#include <core/events/light_bus.hpp>
#include <core/render/context.hpp>

#include <optional>
#include <string_view>

#include <ctre.hpp>

#include <entt/core/compressed_pair.hpp>
#include <entt/entity/entity.hpp>
#include <entt/entity/fwd.hpp>
#include <entt/entt.hpp>
#include <entt/signal/sigh.hpp>

#include <spdlog/spdlog.h>

namespace cxxa::ui::core {

Widget::Widget(entt::entity entity)
    : entity_(entity)
{
}

Widget::Widget(Widget&& other) noexcept
    : Widget()
{
    std::swap(entity_, other.entity_);
}

Widget& Widget::operator=(Widget&& other) noexcept
{
    if (this != &other) {
        swap(*this, other);
    }
    return *this;
}

auto Widget::Entity() const noexcept -> entt::entity
{
    return entity_;
}

auto Widget::CreateLayerContext(entt::registry&) const -> render::AnyContextLayer { return {}; }

auto Widget::TransformUpdate([[maybe_unused]] entt::registry& context) const -> void { }

auto Widget::Render([[maybe_unused]] entt::registry& context, [[maybe_unused]] render::Context& render_contex) const -> void { }

auto Widget::IsNull() const -> bool
{
    return entity_ == entt::null;
}

auto swap(Widget& lhs, Widget& rhs) noexcept -> void
{
    std::swap(lhs.entity_, rhs.entity_);
}

}
