#pragma once

#include "core/render/context_layer.hpp"
#include <core/render/context.hpp>

#include <vector>

#include <entt/core/type_traits.hpp>
#include <entt/entity/entity.hpp>
#include <entt/entity/fwd.hpp>

#include <anyany/anyany.hpp>

namespace cxxa::ui::core {

class Widget {
public:
    explicit Widget(entt::entity entity = entt::null);
    ~Widget() = default;

    Widget(Widget&& other) noexcept;
    Widget& operator=(Widget&&) noexcept;

    Widget(const Widget&) = delete;
    Widget& operator=(const Widget&) = delete;

    [[nodiscard]] auto CreateLayerContext(entt::registry& context) const -> render::AnyContextLayer;

    [[nodiscard]] auto Entity() const noexcept -> entt::entity;

    auto TransformUpdate(entt::registry& context) const -> void;

    auto Render(entt::registry& context, render::Context& render_contex) const -> void;

    [[nodiscard]] auto IsNull() const -> bool;

    friend auto swap(Widget& lhs, Widget& rhs) noexcept -> void;

private:
    entt::entity entity_;
};

namespace methods {

    struct CreateContextLayer {
        template <typename Self>
        static render::AnyContextLayer do_invoke(const Self& self, entt::registry& context)
        {
            return self.CreateLayerContext(context);
        }
    };

    struct Entity {
        template <typename Self>
        static entt::entity do_invoke(const Self& self)
        {
            return self.Entity();
        }
    };

    struct TransformUpdate {
        template <typename Self>
        static void do_invoke(const Self& self, entt::registry& context)
        {
            self.TransformUpdate(context);
        }
    };

    struct Render {
        template <typename Self>
        static void do_invoke(const Self& self, entt::registry& context, render::Context& render_contex)
        {
            self.Render(context, render_contex);
        }
    };
}

using AnyWidget = aa::any_with<aa::move,
    methods::CreateContextLayer,
    methods::Entity,
    methods::TransformUpdate,
    methods::Render>;

} // namespace cxxa::ui::core
