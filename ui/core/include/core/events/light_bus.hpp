#pragma once

#include <entt/entt.hpp>

namespace cxxa::ui::core {

class MediumBus {

    template <typename E, typename... Args>
    void Post(Args&&... args)
    {
        light_.enqueue<E>(std::forward<Args>(args)...);
    }

    template <typename Event, typename Function>
    void Subscribe(Function&& func)
    {
        light_.sink<Event>().connect(std::forward<Function>(func));
    }

    void DispatchAll()
    {
        light_.update();
    }

private:
    entt::dispatcher light_;
};

}
