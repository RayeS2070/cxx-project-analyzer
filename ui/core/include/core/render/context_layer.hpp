#pragma once

#include <string>

#include <anyany/anyany.hpp>

#include <entt/entity/fwd.hpp>

namespace cxxa::ui::core::render {

struct KeyMethod {
    template <typename Self>
    static std::string do_invoke(const Self& self)
    {
        return self.Key();
    }
};

using AnyContextLayer = aa::any_with<aa::move, KeyMethod>;

class BasicContextLayer {
public:
    BasicContextLayer(std::string key);

    auto Key() -> std::string;

private:
    std::string key_;
};

}
