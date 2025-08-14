#pragma once

#include <core/render/context_layer.hpp>

#include <list>
#include <vector>

namespace cxxa::ui::core::render {

class Context {
public:
    Context() = default;

    auto Push(AnyContextLayer&& context_layer) -> void;

    auto Top() -> AnyContextLayer&;

    auto Pop() -> void;

private:
    std::vector<AnyContextLayer> stack_;
};

}
