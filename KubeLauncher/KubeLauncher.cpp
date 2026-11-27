// #define ULIXRELEASE
#include "appsetup.hpp"
#include "ulix/__inside_impl/texture_image_manager.hpp"
#include "ulix/pixmap.hpp"
#include "ulix/texture.hpp"
#include "widgets/topbar.hpp"

#include <ulix/gradbutton.hpp>
#include <ulix/label.hpp>

inline static auto Microsoft_Yahei = ulx::font("msyh.ttc");

inline static auto tex = ulx::pixmap(kl::cwd.with("kentrikos.png"));
inline static auto img = ulx::image(tex);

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
    kl::init(argv, render);
    return kl::exec(0, {});
}
