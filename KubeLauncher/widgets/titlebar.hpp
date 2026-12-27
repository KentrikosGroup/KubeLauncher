#pragma once
#include <appsetup.hpp>
#include <ulix/image.hpp>
#include <ulix/layout.hpp>
#include <ulix/align.hpp>
#include <ulix/box.hpp>
#include <ulix/element.hpp>
#include <ulix/pixmap.hpp>
#include <ulix/point.hpp>
#include <ulix/size.hpp>
#include <ulix/gradbtn.hpp>
#include <ulix/label.hpp>
#include <ulix/texture.hpp>
#include <ulix/icon.hpp>

namespace kl::ws {
    inline static auto closebtn = ulx::gradbtn()
        .released(ulx::color(22, 22, 22))
        .hovered(ulx::color(196, 43, 28, 255))
        .pressed(ulx::color(190, 37, 22, 240), 0)
        .clicked([] ulx_lambda_pressed {
            ctx.exit();
        });

    inline static auto maxbtn = ulx::gradbtn()
        .released(ulx::color(22, 22, 22))
        .hovered(ulx::color(60, 60, 60, 225))
        .pressed(ulx::color(63, 63, 63, 240), 0)
        .clicked([] ulx_lambda_pressed {
            if (ctx.win_maxed()) {
                ctx.win_restore();
                return;
            } ctx.win_max();
        });

    inline static auto minbtn = ulx::gradbtn()
        .released(ulx::color(22, 22, 22))
        .hovered(ulx::color(60, 60, 60, 225))
        .pressed(ulx::color(63, 63, 63, 240), 0)
        .clicked([] ulx_lambda_pressed {
            ctx.win_min();
        });

    inline static auto insbtn = ulx::gradbtn()
        .released(ulx::color(22, 22, 22))
        .hovered(ulx::color(60, 60, 60, 225))
        .pressed(ulx::color(63, 63, 63, 240), 0);


    inline static ulx::icon close_ico, minimize_ico,
                            restore_ico, rectangle_ico,
                            icon_ico, expand_ico;
    inline static constexpr auto init_titlebar() noexcept -> void {
        close_ico = kl::svg("close.svg", 25, 25);
        minimize_ico = kl::svg("minimize.svg", 25, 25); 
        restore_ico = kl::svg("restore.svg", 25, 25);
        rectangle_ico = kl::svg("rectangle.svg", 25, 25);
        icon_ico = kl::svg("icon.svg", 25, 25);
        expand_ico = kl::svg("expand.svg", 15, 15);
    }

    inline static constexpr auto titlebar(ulx::context& ctx) noexcept -> ulx::element {
        return ulx::element("titlebar")
            .size(ulx::size::fullw(40))
            .back(22, 22, 22)
            .box(ulx::horbox)
            .align(ulx::alignright)
            .titleset()

            .child(ulx::element("closebtn", closebtn)
                .size(48.5, 40)
                .icon(close_ico, 25, 25)
            )
            .child(ulx::element("maxbtn", maxbtn)
                .size(48.5, 40)
                .closeset()
                .when(ctx.win_maxed(),
                    [] ulx_lambda_when { slf.icon(restore_ico, 25, 25); },
                    [] ulx_lambda_else { slf.icon(rectangle_ico, 25, 25); }
                )
            )
            .child(ulx::element("minbtn", minbtn)
                .size(48.5, 40)
                .icon(minimize_ico, 25, 25)
            )

            .child(ulx::element("alignleft-container")
                .size(ulx::size::fulls())
                .box(ulx::horbox)
                .align(ulx::alignleft)

                .child(ulx::texture("icon", icon_ico)
                    .size(25, 25)
                    .pos(7.5, 7.5))

                .child(ulx::element("insbtn", insbtn)
                    .pos(12.5, 7.5)
                    .size(0 + 9 +   15 + 4.5, 25)
                    .corner(6)
                    .box(ulx::horbox)

                    .child(ulx::label("current-instance", "No instances").pos(4.5, 3))
                    .call([] ulx_lambda_call { slf.size(28.5 + slf.get_curchild().get_w(), 25); })

                    .child(ulx::element("icon-container")
                        .size(15, 25)
                        .pos(4.5, 0)
                        .icon(expand_ico, 15, 15)
                    )
                )
            );
    }
}
