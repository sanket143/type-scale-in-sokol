#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "sokol_letterbox.h"
#include "sokol_gfx.h"
#include "shaders/triangle.glsl.h"
#include "ext/vector_float3.hpp"
#include "ext/vector_float2.hpp"
#include <cstdint>

typedef struct  {
    glm::vec3 position;
    uint32_t color;
    glm::vec2 uv;
} Vertex;

class GameState {
public:
  int m_width;
  int m_height;

  sg_pipeline m_pipeline;
  sg_bindings m_bindings;
  sg_pass_action m_pass_action;
  slbx_letterbox_desc lbox;

  void init() {
    // window
    m_height = 720;
    m_width = 720;

    uint32_t pixels[4*4] = {
      0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF, 0xFF000000,
      0xFF000000, 0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF,
      0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF, 0xFF000000,
      0xFF000000, 0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF,
    };

    sg_image_desc img_desc = (sg_image_desc){
      .width = 4,
      .height = 4,
      .data.mip_levels[0] = SG_RANGE(pixels),
      .label = "texcube-image",
    };

    sg_image img = sg_make_image(&img_desc);
    sg_view_desc view_dsc = (sg_view_desc){
       .texture {.image = img},
       .label = "checkboard"
    };

    m_bindings.views[0] = sg_make_view(&view_dsc);

    sg_sampler_desc sampler_dsc = (sg_sampler_desc){
      .label = "texcube-sampler"
    };

    m_bindings.samplers[SMP_smp] = sg_make_sampler(&sampler_dsc);

    // pipeline
    Vertex vertices[] = {
      Vertex {
        .position = glm::vec3{ 0.5f,  0.5f, 0.5f },
        .color = 0xff3c14dc,
        .uv = glm::vec2{100, 100},
      },
      Vertex {
        .position = glm::vec3{ 0.5f,  -0.5f, 0.5f },
        .color = 0xff3c14dc,
        .uv = glm::vec2{0, 100},
      },
      Vertex {
        .position = glm::vec3{ -0.5f,  -0.5f, 0.5f },
        .color = 0xff3c14dc,
        .uv = glm::vec2{0, 0},
      },
      Vertex {
        .position = glm::vec3{ -0.5f,  0.5f, 0.5f },
        .color = 0xff3c14dc,
        .uv = glm::vec2{0, 100},
      },
    };

    uint16_t indices[] = {0, 2, 1, 2, 0, 3};

    sg_buffer_desc v_buffer_desc = (sg_buffer_desc){
      .data = SG_RANGE(vertices),
      .label = "vertex-buffer"
    };

    sg_buffer_desc v_index_buffer_desc = (sg_buffer_desc){
      .data = SG_RANGE(indices),
      .label = "index-buffer",
      .usage = { .index_buffer = true, },
    };

    m_bindings.vertex_buffers[0] = sg_make_buffer(&v_buffer_desc);
    m_bindings.index_buffer = sg_make_buffer(&v_index_buffer_desc);
    // m_bindings.index_buffer // why is this singular? and not plural?

    sg_shader shd = sg_make_shader(triangle_shader_desc(sg_query_backend()));
    sg_pipeline_desc dsc = (sg_pipeline_desc){
      .shader = shd,
      .index_type = SG_INDEXTYPE_UINT16,
      .layout = {
        .attrs = {
          [ATTR_triangle_position].format = SG_VERTEXFORMAT_FLOAT3,
          [ATTR_triangle_color0].format = SG_VERTEXFORMAT_UBYTE4N,
          [ATTR_triangle_texcoord0].format = SG_VERTEXFORMAT_FLOAT2,
        },
      },
      .label = "triangle-pipeline"
    };

    m_pipeline = sg_make_pipeline(&dsc);
    m_pass_action = (sg_pass_action){
      .colors[0] = {
        .load_action = SG_LOADACTION_CLEAR,
        .clear_value = {1, 1, 1, 1}
      },
    };

    lbox.anchor = SLBX_ANCHOR_CENTER;
    lbox.content_aspect_ratio = 1.0;
  };
};

#endif
