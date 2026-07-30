#define SOKOL_TIME_IMPL

#include "ext/matrix_transform.hpp"
#include "ext/vector_float3.hpp"
#include "state.h"
#include "sokol_log.h"
#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_glue.h"
#include "ext/matrix_float4x4.hpp"
#include "gtc/type_ptr.hpp"
#include "trigonometric.hpp"
#include <print>

GameState game_state;

static const int scale_characters[5] = {
  SAPP_KEYCODE_S,
  SAPP_KEYCODE_C,
  SAPP_KEYCODE_A,
  SAPP_KEYCODE_L,
  SAPP_KEYCODE_E,
};

void print_matrix(glm::mat4 matrix){
  for(int i = 0; i < 4; i++){
    std::print("{}: ", i);
    for(int j = 0; j < 4; j++){
      std::print("{} ", matrix[i][j]);
    }

    std::println("");
  }

  std::println("");
}

void init(void) {
  sg_desc desc = (sg_desc){
    .logger.func = slog_func,
    .environment = sglue_environment(),
  };

  glm::mat4 test = glm::rotate(glm::mat4(1.0f), glm::radians(0.0f), glm::vec3(1.0f, 0.0f, 0.0f));
  print_matrix(test);
  test = glm::rotate(test, glm::radians(45.0f), glm::vec3(1.0, 0.0f, 0.0f));
  print_matrix(test);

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


  for(int i = 0; i < 5; i++){
    vs_params_t vs_params;

    glm::mat4 m = glm::translate(game_state.model, glm::vec3(-1.0 + 0.5 * i, 0.0, 0.0));
    m = glm::scale(m, glm::vec3(0.2, 0.2, 0.2));
    // m = glm::rotate(m, glm::radians(game_state.rotation), glm::vec3(0.0, 0.0, 1.0));

    memcpy(vs_params.model , glm::value_ptr(m), sizeof(glm::mat4));
    memcpy(vs_params.view , glm::value_ptr(game_state.view), sizeof(glm::mat4));
    memcpy(vs_params.projection, glm::value_ptr(game_state.projection), sizeof(glm::mat4));

    vs_params.idx = i;
    vs_params.is_active = game_state.m_used_chars[scale_characters[i]];

    // game_state.model = glm::rotate(game_state.model, glm::radians(game_state.rotation), glm::vec3(0.0, 0.0, 1.0));

    sg_range sr = SG_RANGE(vs_params);
    sg_apply_uniforms(UB_vs_params, &sr);

    sg_draw(0, 6, 1);
  }

  sg_apply_viewport(0, 0, sapp_width(), sapp_height(), true);
  sg_apply_scissor_rect(0, 0, sapp_width(), sapp_height(), true);

  sg_end_pass();
  sg_commit();
}

void cleanup(void) {
  game_state.end();
  sg_shutdown();
}

void input(const sapp_event *e) {
  switch(e->type){
    case SAPP_EVENTTYPE_KEY_DOWN: {
      switch(e->key_code){
        case SAPP_KEYCODE_S:
        case SAPP_KEYCODE_C:
        case SAPP_KEYCODE_A:
        case SAPP_KEYCODE_L:
        case SAPP_KEYCODE_E:
          game_state.m_used_chars[e->key_code] = 1;
          break;
        default:
          break;
      }

      break;
    }
  }
}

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
