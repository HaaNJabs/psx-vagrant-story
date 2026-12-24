#include "debug/debug_menu.h"

#include "core.h"
#include "frame/frame_driver.h"
#include "frame/location_warp.h"
#include "game.h"
#include "runtime/session.h"

#include <lucent/log.h>

#include <vector>

namespace vagrant {

DebugMenu::DebugMenu() {
  warp({
      .levels = {"세이브 포인트"},
      .places =
          [](Core &) {
            std::vector<psx::game::WarpPlace> points;
            points.reserve(LocationWarp::kSavePoints.size());
            for (std::size_t point = 0; point < LocationWarp::kSavePoints.size(); ++point) {
              points.push_back({
                  .name = lucent::format("save point {}", point),
                  .arrive =
                      [point](Core &core) {
                        return core.game->frameDriverAs<FrameDriver>().armWarp(static_cast<std::uint32_t>(point));
                      },
              });
            }
            return points;
          },
      .refusal =
          [](Core &core) {
            return core.game->frameDriverIf<FrameDriver>() != nullptr ? std::string() : "게임 루프가 실행 중이 아닙니다";
          },
  });
  section("디버그");
  verb({
      .name = "start",
      .summary = "새 게임 시작 (세이브 포인트 또는 프롤로그)",
      .params = {psx::game::DebugParam::named("세이브 포인트",
                                              {.count =
                                                   [](Core &) {
                                                     return static_cast<int>(SavePointStart::newGameIndex()) + 1;
                                                   },
                                               .name =
                                                   [](Core &, int point) {
                                                     return static_cast<std::size_t>(point) ==
                                                                    SavePointStart::newGameIndex()
                                                                ? std::string("prologue")
                                                                : lucent::format("save point {}", point);
                                                   }})},
      .run =
          [](const psx::game::DebugCall &call) {
            call.reply = session(call.core).savePointStart.arm(call.values.u32(0));
          },
      .refusal =
          [](Core &core) {
            return session(core).titleExec.state() == TitleExecState::Cold ? std::string()
                                                                           : "타이틀 메뉴가 이미 열렸습니다";
          },
  });
  aboutLine("한국어 UI판 · 나눔고딕 글꼴 (SIL Open Font License)");
}

} // namespace vagrant
