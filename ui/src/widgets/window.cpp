#include "window.hpp"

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

class WindowContext {
public:
    explicit WindowContext(std::string_view key, const std::string& title, bool& is_open)
        : key_(key)
        , is_open_(is_open)
    {
        if (is_open_) {
            ImGui::Begin(title.data(), &is_open);
        }
    }

    ~WindowContext()
    {
        if (is_open_) {
            ImGui::End();
        }
    }

    WindowContext(WindowContext&& other) noexcept
        : is_open_(false)
    {
        std::swap(key_, other.key_);
        std::swap(is_open_, other.is_open_);
    }

    WindowContext& operator=(WindowContext&& right) noexcept = default;

    WindowContext(const WindowContext&) = delete;
    WindowContext& operator=(const WindowContext&) = delete;

    [[nodiscard]] auto Key() const -> std::string { return key_; }

private:
    std::string key_;
    bool is_open_;
};

Window::Window(entt::entity entity)
    : entity_(entity)
{
}

auto Window::CreateLayerContext(entt::registry& context) const -> core::render::AnyContextLayer
{
    auto&& [title, flag] = context.get<core::components::Text, VisiblityFlag>(entity_);
    auto local_flag = flag.value;
    core::render::AnyContextLayer result;
    result.emplace<WindowContext>("", title.text, local_flag);
    if (local_flag != flag.value)
        context.replace<VisiblityFlag>(Entity(), VisiblityFlag { .value = local_flag });
    return result;
}

auto Window::Entity() const -> entt::entity
{
    return entity_;
}

auto Window::TransformUpdate(entt::registry& context) const -> void
{
    std::ignore = context;
    std::ignore = entity_;
}

auto Window::Render([[maybe_unused]] entt::registry& context, [[maybe_unused]] core::render::Context& render_context) const -> void
{
}

}
