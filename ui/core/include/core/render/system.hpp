#pragma once

#include <core/render/context.hpp>

namespace cxxa::ui::core::render {

class System {
public:
    System() = default;
    ~System() = default;

    System(System&&) = default;
    System& operator=(System&&) = default;

    System(const System&) = delete;
    System& operator=(const System&) = delete;

    auto GetContext() -> Context&;

private:
    Context context_;
};

}
