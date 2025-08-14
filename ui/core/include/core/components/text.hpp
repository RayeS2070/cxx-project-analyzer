#pragma once

#include <string>

#include <glm/ext/vector_float4.hpp>

namespace cxxa::ui::core::components {

struct Text {
    std::string text;
    int font_id = 0;
    glm::vec4 color { 0, 0, 0, 1 };
};

}
