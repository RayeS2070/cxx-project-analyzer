#pragma once

#include <core/components/log_base.hpp>
#include <core/render/context.hpp>
#include <core/render/context_layer.hpp>
#include <core/widget.hpp>

#include <entt/entity/entity.hpp>
#include <entt/entity/fwd.hpp>

namespace cxxa::ui {

struct VisiblityFlag : core::components::TypedLoggableComponentDebug<VisiblityFlag> {
    bool value;
};

class Window {
public:
    explicit Window(entt::entity entity);
    ~Window() = default;

    Window(Window&& other) noexcept = default;
    Window& operator=(Window&& right) noexcept = default;
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    [[nodiscard]] auto CreateLayerContext(entt::registry& context) const -> core::render::AnyContextLayer;

    [[nodiscard]] auto Entity() const -> entt::entity;

    auto TransformUpdate(entt::registry& context) const -> void;

    auto Render(entt::registry& context, core::render::Context& render_contex) const -> void;

private:
    entt::entity entity_ = entt::null;
};

}
