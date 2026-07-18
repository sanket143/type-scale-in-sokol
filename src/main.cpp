#include "state.h"
#include "sokol_log.h"
#include "sokol_app.h"
#include "sokol_audio.h"
#include "sokol_gfx.h"
#include "sokol_glue.h"

GameState game_state;

void init(void) {
  sg_desc desc = (sg_desc){
    .logger.func = slog_func,
    .environment = sglue_environment(),
  };

  sg_setup(&desc);

  game_state.init();
}

void frame(void) {
  sg_pass pass = (sg_pass){
    .action = game_state.m_pass_action,
    .swapchain = sglue_swapchain()
  };


  sg_begin_pass(&pass);

  const slbx_viewport vp = slbx_letterbox(sapp_width(), sapp_height(), &game_state.lbox);

  sg_apply_viewport(vp.x, vp.y, vp.width, vp.height, true);
  sg_apply_scissor_rect(vp.x, vp.y, vp.width, vp.height, true);

  sg_apply_pipeline(game_state.m_pipeline);
  sg_apply_bindings(game_state.m_bindings);

  sg_draw(0, 6, 1);

  sg_apply_viewport(0, 0, sapp_width(), sapp_height(), true);
  sg_apply_scissor_rect(0, 0, sapp_width(), sapp_height(), true);

  sg_end_pass();
  sg_commit();
}

void cleanup(void) { sg_shutdown(); }

void input(const sapp_event *e) {}

sapp_desc sokol_main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;

  return (sapp_desc){
    .init_cb = init,
    .frame_cb = frame,
    .cleanup_cb = cleanup,
    .event_cb = input,
    .width = game_state.m_width,
    .height = game_state.m_height,
    .depth_format = SAPP_PIXELFORMAT_NONE,
    .window_title = "Kenney Jam 2026",
    .icon.sokol_default = true,
    .logger.func = slog_func,
    .html5.canvas_resize = true,
    .html5.update_document_title = true,
  };
}
