#include <core/render/system.hpp>

namespace cxxa::ui::core::render {

auto System::GetContext() -> Context&
{
    return context_;
}

}
