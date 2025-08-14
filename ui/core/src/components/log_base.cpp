#include <core/components/log_base.hpp>

#include <ctre.hpp>

#include <entt/entt.hpp>

#include <spdlog/spdlog.h>

namespace cxxa::ui::core::components {

auto TryExtractTypename(std::string_view typeinfo) -> std::optional<std::string_view>
{
    constexpr auto pattern = ctll::fixed_string { "<([^,>]+)" };

    if (auto match = ctre::search<pattern>(typeinfo)) {
        return match.get<1>().to_view();
    }
    return std::nullopt;
}

void LoggableComponent::on_construct(std::string_view typeinfo, const entt::entity entt)
{
    auto type = TryExtractTypename(typeinfo);
    spdlog::debug("added type {} to entity with id = {}", type.value(), entt::to_integral(entt));
}

void LoggableComponent::on_update(std::string_view typeinfo, const entt::entity entt)
{
    auto type = TryExtractTypename(typeinfo);
    spdlog::debug("updated type {} to entity with id = {}", type.value(), entt::to_integral(entt));
}

void LoggableComponent::on_destroy(std::string_view typeinfo, const entt::entity entt)
{
    auto type = TryExtractTypename(typeinfo);
    spdlog::debug("destroyed type {} to entity with id = {}", type.value(), entt::to_integral(entt));
}

}
