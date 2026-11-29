// #define ulx_opt_nologs
// #define ulx_opt_noassert
// #define ulx_opt_novkdebugs

#include <appsetup.hpp>
#include <widgets/topbar.hpp>

inline constexpr auto render(ulx::context& ctx) noexcept -> ulx::scene {
    return ulx::scene()
        .back(22, 22, 22)
        .box(ulx::verbox)
        .align(ulx::aligntop)
        .pad(0)

        .child(kl::ws::topbar(ctx));
}

auto main(int argc, char* argv[]) noexcept -> int {
    kl::init(argv, render);
    auto a = ulx::steady::now();
    bool changed = false;
    return kl::exec(0, {});
}
