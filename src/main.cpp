#include "sokol_app.h"
#include "sokol_audio.h"
#include "sokol_gfx.h"
#include "sokol_glue.h"
#include "sokol_letterbox.h"
#include "sokol_log.h"
#include "state.h"

AppState gameState;

void init(void) {
  sg_desc desc = (sg_desc){
    .logger.func = slog_func,
    .environment = sglue_environment(),
  };

  sg_setup(&desc);

  gameState.init();
}

void frame(void) {
  sg_pass pass = (sg_pass){
    .action = gameState.m_pass_action,
    .swapchain = sglue_swapchain()
  };

  sg_begin_pass(&pass);
  sg_apply_pipeline(gameState.m_pipeline);
  sg_apply_bindings(gameState.m_bindings);

  sg_draw(0, 3, 1);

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
    .width = gameState.m_width,
    .height = gameState.m_height,
    .depth_format = SAPP_PIXELFORMAT_NONE,
    .window_title = "Kenney Jam 20206",
    .icon.sokol_default = true,
    .logger.func = slog_func,
    .html5.canvas_resize = true,
    .html5.update_document_title = true,
  };
}
