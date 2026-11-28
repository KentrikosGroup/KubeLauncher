#pragma once
#include <ulix/rtprints.hpp>
#include <ulix/types.hpp>
#include <ulix/context.hpp>
#include <ulix/screen.hpp>
#include <ulix/callonce.hpp>
#include <ulix/extensions/az.comments.hpp>


namespace kl {
    template<typename... t_args>
    inline static constexpr auto showerr(ulx::strvw fmt, const t_args&... args) noexcept {
        ulx::rtprintln("\x1b[91mKubeLauncher Error:\x1b[0m {}", ulx::rtformat(fmt, args...));
        ExitProcess(-1);
    }

    inline static constexpr auto ensure_cachedir_exists(ulx::path cwd) -> void {
        auto cache_path = cwd.with("cache");
        if (cache_path.exists()) return;
        if (!std::filesystem::create_directory(cache_path.str().cstr()))
            showerr("failed to make cache directory");
    }

    inline static ulx::wininfo window_info;
    inline static ulx::appinfo app_info;
    inline static ulx::renderinfo render_info;
    inline static ulx::path cwd;
    inline static ulx::path datas_dir;

    inline static constexpr auto svg(ulx::strvw name) -> ulx::path {
        return datas_dir.with("images", "svgs", name).str();
    }

    inline void init(char* argv[], ulx::context::rendercallback render_callback) {
        cwd = ulx::path(argv[0]).parent();
        datas_dir = cwd.with("datas");

        ensure_cachedir_exists(cwd);
        window_info = ulx::wininfo("KubeLauncher")
            .unattr(ulx::winattr::titledattr)
            .size(ulx::size::ratio(ulx::screen::w() * 0.8f, 0.625f))
            .min(ulx::size::ratio(ulx::screen::w() * 0.8f, 0.625f))
            .max(ulx::screen::size())
            .vtitlebar(40).vclose(48.5)
            .vmin(48.5).vmax(48.5);
        app_info = ulx::appinfo("KubeLauncher", cwd.with("cache"))
            .icon(datas_dir.with("images", "icon.ico"));
        render_info = ulx::renderinfo(render_callback);
    }

    inline int exec(ulx::u64 delay, ulx::context::tickcallback tick) {
        ulx::context ctx = ulx::context(app_info, window_info, render_info);
        ctx.win_move(ulx::point::center_to(ctx.win_size(), ulx::screen::size()));
        ctx.set_tick(tick, delay);

        ctx.win_show();
        return ctx.exec();
    }
}
