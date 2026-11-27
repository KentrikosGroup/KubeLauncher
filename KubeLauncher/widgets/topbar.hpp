#pragma once
#include "../appsetup.hpp"
#include "ulix/align.hpp"
#include "ulix/box.hpp"
#include "ulix/element.hpp"
#include "ulix/point.hpp"
#include "ulix/size.hpp"
#include <ulix/gradbutton.hpp>
#include <ulix/label.hpp>
#include <ulix/texture.hpp>

namespace kl::ws {
    inline static auto close_button = ulx::gradbutton("close-button", ulx::color(22, 22, 22));
    inline static auto max_button = ulx::gradbutton("max-button", ulx::color(22, 22, 22));
    inline static auto min_button = ulx::gradbutton("min-button", ulx::color(22, 22, 22));

    inline static constexpr auto topbar(ulx::context& ctx) -> ulx::element {
        return ulx::element("titlebar")
            .size(ulx::size::fullw(40))
            .back({22, 22, 22})
            .box(ulx::horbox)
            .align(ulx::alignright)
            
            .child(close_button.create(
                [] ulx_lambda_pressed {
                    ctx.exit();
                }, ulx::color(196, 43, 28, 240), ulx::color(196, 43, 28, 255))
                .size(48.5, 40)
                .icon("icon", kl::svg("close.svg"), {25, 25})
            )
            
            .child(max_button.create(
                [] ulx_lambda_pressed {
                    if (ctx.win_maxed()) {
                        ctx.win_restore();
                        return;
                    } ctx.win_max();
                }, ulx::color(60, 60, 60, 240), ulx::color(60, 60, 60, 225))
                .size(48.5, 40)

                .when(ctx.win_maxed(),
                    [] ulx_lambda_when { slf.icon("icon", kl::svg("restore.svg"), {25, 25}); },
                    [] ulx_lambda_else { slf.icon("icon", kl::svg("rectangle.svg"), {25, 25}); }
                )
            )
            
            .child(min_button.create(
                [] ulx_lambda_pressed {
                    ctx.win_min();
                }, ulx::color(60, 60, 60, 240), ulx::color(60, 60, 60, 225))
                .size(48.5, 40)
                .icon("icon", kl::svg("minimize.svg"), {25, 25})
            )
            
            .child(ulx::element("alignleft-container")
                .size(ulx::size::fulls())
                .box(ulx::horbox)
                .align(ulx::alignleft)

                .child(ulx::texture("icon", kl::svg("icon.svg"), ulx::size(25, 25), true)
                    .pos(ulx::point::center_to({25, 25}, {40, 40}))
                    .shadow({0, 0, 0, 50}, 10, 3, {0, 1})
                )
            );
    }
}
