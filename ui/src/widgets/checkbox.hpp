#pragma once

#include <core/components/log_base.hpp>
#include <core/render/context.hpp>
#include <core/render/context_layer.hpp>
#include <core/widget.hpp>

#include <entt/entity/entity.hpp>
#include <entt/entity/fwd.hpp>

namespace cxxa::ui {

struct CheckState : public core::components::TypedLoggableComponentDebug<CheckState> {
    bool value;
};

class Checkbox : public core::Widget {
public:
    using core::Widget::Widget;

    auto Render(entt::registry& context, core::render::Context& render_contex) const -> void;
};

}
