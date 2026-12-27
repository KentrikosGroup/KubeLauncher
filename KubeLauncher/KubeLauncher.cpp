// #define ulx_opt_nologs
// #define ulx_opt_noassert
// #define ulx_opt_novkdebugs

#include <appsetup.hpp>
#include <ulix/texture.hpp>
#include <widgets/titlebar.hpp>
#include <widgets/sidebar.hpp>
#include <widgets/panel.hpp>
#include <ulix/layout.hpp>
#include <ulix/box.hpp>

inline constexpr auto render(ulx::context& ctx) noexcept -> ulx::scene {
    return ulx::scene()
        .back(22, 22, 22)
        .box(ulx::verbox)
        .align(ulx::aligntop)

        .child(kl::ws::titlebar(ctx))
        .child(ulx::layout("alignleft-container", ulx::horbox)
            .child(kl::ws::sidebar())
            .child(kl::ws::panel())
        );
}

auto main(int argc, char* argv[]) noexcept -> int {
    kl::init(argv);

    kl::ws::init_titlebar();

    return kl::exec(render);
}
