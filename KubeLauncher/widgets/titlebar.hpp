#pragma once
#include <appsetup.hpp>
#include <ulix/color.hpp>
#include <ulix/state.hpp>
#include <ulix/texture.hpp>
#include <ulix/layout.hpp>
#include <ulix/align.hpp>
#include <ulix/box.hpp>
#include <ulix/element.hpp>
#include <ulix/pixmap.hpp>
#include <ulix/point.hpp>
#include <ulix/size.hpp>
#include <ulix/gradbtn.hpp>
#include <ulix/label.hpp>
#include <ulix/image.hpp>
#include <ulix/texasset.hpp>

namespace kl::ws {
    struct texassets {
        inline static ulx::texasset
            close, min, restore, rect,
            icon, expand;

        inline static constexpr auto init() noexcept -> void {
            close   = ulx::pixmap::from_svg(kl::svg("close.svg"), 25, 25);
            min     = ulx::pixmap::from_svg(kl::svg("minimize.svg"), 25, 25);
            restore = ulx::pixmap::from_svg(kl::svg("restore.svg"), 25, 25);
            rect    = ulx::pixmap::from_svg(kl::svg("rectangle.svg"), 25, 25);
            icon    = ulx::pixmap::from_svg(kl::svg("icon.svg"), 25, 25);
            expand  = ulx::pixmap::from_svg(kl::svg("expand.svg"), 15, 15);
        }
    };

    inline static constexpr auto titlebar(ulx::context& ctx) noexcept -> ulx::element {
        return ulx::element("titlebar")
            .size(ulx::size::fullw(40))
            .back(22, 22, 22)
            .box(ulx::horbox)
            .align(ulx::alignright)
            .titleset()

            .child(ulx::element("closebtn")
                .size(48.5, 40)
                .icon(texassets::close, 25, 25)
                .state([] ulx_lambda_state -> ulx::stateasset {
                    return ulx::gradbtn()
                        .released(ulx::color(22, 22, 22))
                        .hovered(ulx::color(196, 43, 28, 255))
                        .pressed(ulx::color(190, 37, 22, 240), 0)
                        .clicked([] ulx_lambda_pressed {
                            ctx.exit();
                        });
                })
            )

            .child(ulx::element("maxbtn")
                .size(48.5, 40)
                .maxset()
                .when(ctx.win_maxed(),
                    [] ulx_lambda_when { slf.icon(texassets::restore, 25, 25); },
                    [] ulx_lambda_else { slf.icon(texassets::rect, 25, 25); }
                )
                .state([] ulx_lambda_state -> ulx::stateasset {
                    return ulx::gradbtn()
                        .released(ulx::color(22, 22, 22))
                        .hovered(ulx::color(60, 60, 60, 225))
                        .pressed(ulx::color(63, 63, 63, 240), 0)
                        .clicked([] ulx_lambda_pressed {
                            if (ctx.win_maxed()) {
                                ctx.win_restore();
                                return;
                            } ctx.win_max();
                        });
                })
            )

            .child(ulx::element("minbtn")
                .size(48.5, 40)
                .icon(texassets::min, 25, 25)
                .state([] ulx_lambda_state -> ulx::stateasset {
                    return ulx::gradbtn()
                        .released(ulx::color(22, 22, 22))
                        .hovered(ulx::color(60, 60, 60, 225))
                        .pressed(ulx::color(63, 63, 63, 240), 0)
                        .clicked([] ulx_lambda_pressed {
                            ctx.win_min();
                        });
                })
            )

            .child(ulx::element("alignleft-container")
                .size(ulx::size::fulls())
                .box(ulx::horbox)
                .align(ulx::alignleft)

                .child(ulx::image("icon", texassets::icon)
                    .size(25, 25)
                    .pos(7.5, 7.5))

                .child(ulx::element("insbtn")
                    .pos(12.5, 7.5)
                    .size(0 + 9 +   15 + 4.5, 25)
                    .corner(6)
                    .box(ulx::horbox)
                    .state([] ulx_lambda_state -> ulx::stateasset {
                        return ulx::gradbtn()
                            .released(ulx::color(22, 22, 22))
                            .hovered(ulx::color(60, 60, 60, 225))
                            .pressed(ulx::color(63, 63, 63, 240), 0);
                    })

                    .child(ulx::label("current-instance", "No instances").pos(4.5, 3))
                    .call([] ulx_lambda_call { slf.size(28.5 + slf.get_curchild().get_w(), 25); })

                    .child(ulx::element("icon-container")
                        .size(15, 25)
                        .pos(4.5, 0)
                        .icon(texassets::expand, 15, 15)
                    )
                )
            );
    }
}
