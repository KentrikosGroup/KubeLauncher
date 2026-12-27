#pragma once
#include <ulix/context.hpp>
#include <ulix/rtprints.hpp>
#include <ulix/svg.hpp>
#include <ulix/types.hpp>
#include <ulix/screen.hpp>
#include <ulix/extensions/az.comments.hpp>


namespace kl {
    inline static constexpr auto ensure_cachedir_exists(ulx::path cwd) noexcept -> void {
        auto cache_path = cwd.with("cache");
        if (cache_path.exists()) return;
        if (!cache_path.create_dir()) { ulx::println("kubelauncher: create cache directory failed"); ExitProcess(-1); }
    }

    inline static ulx::path cwd;
    inline static ulx::path datas_dir;

    inline static constexpr auto svg(ulx::strvw name, ulx::u32 w, ulx::u32 h) noexcept -> ulx::svg {
        return ulx::svg(datas_dir.with("images", "svgs", name), w, h);
    }

    inline static constexpr auto init(char* argv[]) noexcept -> void {
        cwd = ulx::path(argv[0]).parent();
        datas_dir = cwd.with("datas");
        ensure_cachedir_exists(cwd);
    }

    inline static constexpr auto exec(ulx::context::rendercallback render_callback) noexcept -> int {
        auto initalsize = ulx::size::ratio(ulx::screen::w() * 0.8f, 0.625f);
        auto ctx = ulx::context(
            ulx::appinfo("KubeLauncher", cwd.with("cache"))
                .icon(datas_dir.with("images", "icon.ico")),
            ulx::wininfo("KubeLauncher")
                .pos(ulx::point::center_to(initalsize, ulx::screen::size()))
                .unattr(ulx::winattr::titledattr)
                .size(initalsize)
                .min(initalsize)
                .max(ulx::screen::size()),
            ulx::renderinfo(render_callback)
        );

        ctx.win_show();
        return ctx.exec();
    }
}
