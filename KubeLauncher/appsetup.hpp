#pragma once
#include <ulix/context_ci.hpp>
#include <ulix/context.hpp>
#include <ulix/point.hpp>
#include <ulix/rtprints.hpp>
#include <ulix/types.hpp>
#include <ulix/screen.hpp>
#include <ulix/extensions/az.comments.hpp>
#include <ulix/winattr.hpp>


namespace kl {
    inline static constexpr auto ensure_cachedir_exists(ulx::path cwd) noexcept -> void {
        auto cache_path = cwd.with("cache");
        if (cache_path.exists()) return;
        if (!cache_path.create_dir()) { ulx::println("kubelauncher: create cache directory failed"); ExitProcess(-1); }
    }

    inline static ulx::path cwd;
    inline static ulx::path datas_dir;

    inline static constexpr auto svg(ulx::strvw name) noexcept -> ulx::path {
        return datas_dir.with("images", "svgs", name);
    }

    inline static constexpr auto init(char* argv[]) noexcept -> void {
        cwd = ulx::path(argv[0]).parent();
        datas_dir = cwd.with("datas");
        ensure_cachedir_exists(cwd);
    }

    inline static constexpr auto exec(ulx::context::rcallback render) noexcept -> int {
        auto isize = ulx::size::ratio(ulx::screen::w() * 0.8f, 0.625f);
        auto ctx = ulx::context(
            ulx::context_ci("KubeLauncher", "KubeLauncher", render, cwd.with("cache"))
                .icon(datas_dir.with("images", "icon.ico"))
                .attr(ulx::resizableattr | ulx::borderedattr)
                .minsize(isize)
                .maxsize(ulx::screen::size())
        );

        ctx.win_move(ulx::point::center_to(isize, ulx::screen::size()));
        ctx.win_resize(isize);
        ctx.win_show();
        return ctx.exec();
    }
}
