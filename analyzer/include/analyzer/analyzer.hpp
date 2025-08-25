#pragma once

#include <span>

namespace cxxa {

auto Run(std::span<const char *> argv) -> int;

}
