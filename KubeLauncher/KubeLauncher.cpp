// #define ulx_opt_nologs
// #define ulx_opt_noassert
// #define ulx_opt_novkdebugs

#include <appsetup.hpp>
#include <widgets/topbar.hpp>

#include <ulix/iterator.hpp>

auto render(ulx::context& ctx) -> ulx::scene {
    return ulx::scene()
        .back(22, 22, 22)
        .box(ulx::verbox)
        .align(ulx::aligntop)
        .pad(0)

        .child(kl::ws::topbar(ctx))
        .child(ulx::texture("texture", kl::cwd.with("kentrikos.png"))
            .size(200, 200)
        )
    ;
}

auto main(int argc, char* argv[]) -> int {
    ulx::m();
    kl::init(argv, render);
    return kl::exec(0, {});
}
