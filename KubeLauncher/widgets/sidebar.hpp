#pragma once
#include <ulix/element.hpp>

namespace kl::ws {
    inline static constexpr auto sidebar() noexcept -> ulx::element {
        return ulx::element("sidebar")
            .size(ulx::size::fullh(45))
            .back(22, 22, 22);
    }
}
