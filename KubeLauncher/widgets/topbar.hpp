#pragma once
#include <appsetup.hpp>
#include <ulix/layout.hpp>
#include <ulix/align.hpp>
#include <ulix/box.hpp>
#include <ulix/element.hpp>
#include <ulix/point.hpp>
#include <ulix/size.hpp>
#include <ulix/gradbutton.hpp>
#include <ulix/label.hpp>
#include <ulix/texture.hpp>
#include <ulix/fontmetrics.hpp>

namespace kl::ws {
    inline static auto closebtn = ulx::gradbutton(
        "close-button", ulx::color(22, 22, 22), ulx::color(196, 43, 28, 240), ulx::color(196, 43, 28, 255),
        [] ulx_lambda_pressed { ctx.exit(); }, 0 );
    inline static auto maxbtn = ulx::gradbutton(
        "max-button", ulx::color(22, 22, 22), ulx::color(60, 60, 60, 240), ulx::color(60, 60, 60, 225),
        [] ulx_lambda_pressed {
            if (ctx.win_maxed()) {
                ctx.win_restore();
                return;
            } ctx.win_max();
        }, 0 );
    inline static auto minbtn = ulx::gradbutton(
        "min-button", ulx::color(22, 22, 22), ulx::color(60, 60, 60, 240), ulx::color(60, 60, 60, 225),
        [] ulx_lambda_pressed { ctx.win_min(); }, 0 );

    inline static auto insbtn = ulx::gradbutton(
        "min-button", ulx::color(22, 22, 22), ulx::color(60, 60, 60, 240), ulx::color(60, 60, 60, 225),
        [] ulx_lambda_pressed {  }, 0 );

    inline static constexpr auto topbar(ulx::context& ctx) -> ulx::element {
        ulx::f32 inslabel_w = ulx::widthofs("No instances", ulx::font());

        return ulx::element("titlebar")
            .size(ulx::size::fullw(40))
            .back(22, 22, 22)
            .box(ulx::horbox)
            .align(ulx::alignright)


            .child(closebtn.create()
                .size(48.5, 40)
                .icon(kl::svg("close.svg"), 25, 25)
            )
            .child(maxbtn.create()
                .size(48.5, 40)
                .when(ctx.win_maxed(),
                    [] ulx_lambda_when { slf.icon(kl::svg("restore.svg"), 25, 25); },
                    [] ulx_lambda_else { slf.icon(kl::svg("rectangle.svg"), 25, 25); }
                )
            )
            .child(minbtn.create()
                .size(48.5, 40)
                .icon(kl::svg("minimize.svg"), 25, 25)
            )

            .child(ulx::element("alignleft-container")
                .size(ulx::size::fulls())
                .box(ulx::horbox)
                .align(ulx::alignleft)

                .child(ulx::texture("icon", ulx::svg(kl::svg("icon.svg"), 25, 25))
                    .pos(7.5, 7.5)
                )

                .child(insbtn.create()
                    .pos(20, 7.5)
                    .size(inslabel_w + 9 +   15 + 4.5, 25)
                    .corner(6)
                    .box(ulx::horbox)
                    .pad(9)

                    .child(ulx::label("current-instance", "No instances")
                        .pos(4.5, 3)
                    )

                    .child(ulx::element("icon-container")
                        .size(15, 25)
                        .icon(kl::svg("expand.svg"), 15, 15)
                    )
                )
            );
    }
}
