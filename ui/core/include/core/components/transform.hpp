#pragma once

#include <glm/ext/vector_float2.hpp>
#include <glm/glm.hpp>

namespace cxxa::ui::core::components {

struct Transform {
    glm::vec2 position { 0.F };
    glm::vec2 size { 0.F };

    glm::vec2 world_position { 0.F };
    glm::vec2 world_size { 0.F };
};

}
