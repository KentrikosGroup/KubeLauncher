#pragma once
#include <ulix/shadow.hpp>
#include <ulix/anchor.hpp>
#include <ulix/size.hpp>
#include <ulix/element.hpp>

namespace kl::ws {
    inline static constexpr auto controlpanel() noexcept -> ulx::element {
        return ulx::element("controlpanel")
            .size(ulx::size::fulls())
            .pos(0, 5)
            .back(22, 22, 22)
            .corner(12, ulx::tlanc)
            .shadow(ulx::shadow(ulx::color(0, 0, 0, 127), 5));
    }
}
