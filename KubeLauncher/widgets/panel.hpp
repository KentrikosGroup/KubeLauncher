#pragma once
#include <ulix/box.hpp>
#include <ulix/label.hpp>
#include <ulix/shadow.hpp>
#include <ulix/anchor.hpp>
#include <ulix/size.hpp>
#include <ulix/element.hpp>

namespace kl::ws {
    inline static constexpr auto panel() noexcept -> ulx::element {
        return ulx::element("panel")
            .size(ulx::size::fulls())
            .back(22, 22, 22)
            .corner(8, ulx::tlanc)
            .shadow(ulx::shadow(ulx::color(0, 0, 0, 64), 7.5).inset())

            .box(ulx::verbox)
            .child(ulx::label("hw", "Hello, 世界", ulx::font("msyh.ttc")))
            .child(ulx::label("hw", "Hello, 世界", ulx::font("msyh.ttc", 8)));
    }
}
