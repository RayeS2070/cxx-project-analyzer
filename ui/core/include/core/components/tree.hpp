#include <core/components/log_base.hpp>

namespace cxxa::ui::core::components {

struct Children : public TypedLoggableComponentDebug<Children> {
    std::vector<entt::entity> children;
};

struct Parent {
    entt::entity parent;
};

}
