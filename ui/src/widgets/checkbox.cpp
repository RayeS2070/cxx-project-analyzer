#include "checkbox.hpp"

#include <string>
#include <tuple>
#include <utility>

#include <core/components/components.hpp>
#include <core/components/text.hpp>
#include <core/render/context.hpp>
#include <core/render/context_layer.hpp>
#include <core/widget.hpp>

#include <entt/entity/entity.hpp>
#include <entt/entity/fwd.hpp>
#include <entt/entt.hpp>

#include <imgui.h>

namespace cxxa::ui {

auto Checkbox::Render(entt::registry& context, [[maybe_unused]] core::render::Context& render_contex) const -> void
{
    auto entity = Entity();
    auto&& [text, check] = context.get<core::components::Text, CheckState>(entity);
    bool check_value = check.value;
    ImGui::Checkbox(text.text.c_str(), &check_value);
    if (check_value != check.value) {
        context.replace<CheckState>(entity, CheckState { .value = check_value });
    }
}

}
