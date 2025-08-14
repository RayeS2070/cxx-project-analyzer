#include <core/render/context.hpp>

namespace cxxa::ui::core::render {

auto Context::Push(AnyContextLayer&& context_layer) -> void
{
    stack_.push_back(std::move(context_layer));
}

auto Context::Top() -> AnyContextLayer&
{
    return stack_.back();
}

auto Context::Pop() -> void
{
    stack_.pop_back();
}

}
