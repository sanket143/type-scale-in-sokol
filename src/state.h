#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "ext/matrix_clip_space.hpp"
#define STB_IMAGE_IMPLEMENTATION

#include <cstdint>
#include <print>
#include "sokol_letterbox.h"
#include "sokol_gfx.h"
#include "shaders/triangle.glsl.h"
#include "ext/vector_float3.hpp"
#include "ext/vector_float2.hpp"
#include "ext/matrix_float4x4.hpp"
#include "ext/matrix_transform.hpp"
#include "ext/matrix_clip_space.hpp"
#include "stb_image.h"

typedef struct  {
    glm::vec3 position;
    uint32_t color;
    glm::vec2 uv;
} Vertex;

class GameState {
public:
  int m_width;
  int m_height;

  // matrices
  glm::mat4 model;
  glm::mat4 view;
  glm::mat4 projection;
  float rotation;

  sg_pipeline m_pipeline;
  sg_bindings m_bindings;
  sg_pass_action m_pass_action;
  slbx_letterbox_desc lbox;

  stbi_uc* image_pixels;

  int m_used_chars[256] = {0};

  void init() {
    // window
    m_height = 320;
    m_width = 320;
    rotation = 0.5;

    model = glm::rotate(glm::mat4(1.0f), glm::radians(rotation), glm::vec3(1.0f, 0.0f, 0.0f));
    view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -3.0f));
    projection = glm::perspective(glm::radians(45.0), (double) m_width / m_height, 0.1, 100.0);

    int img_width, img_height, channels_in_file;

    stbi_set_flip_vertically_on_load(true);
    image_pixels = stbi_load(
      "assets/letters-sprite-sheet.png",
      &img_width, &img_height, &channels_in_file, 4
    );

    if(!image_pixels){
      std::println("Failed to load image");
    } else {
      std::println("Image details: {}, {}, {}", img_width, img_height, channels_in_file);
    }

    size_t pixel_data_size = img_width * img_height * 4;
    sg_image_desc img_desc = (sg_image_desc){
      .type = SG_IMAGETYPE_2D,
      .width = img_width,
      .height = img_height,
      .pixel_format = SG_PIXELFORMAT_RGBA8,
      .data.mip_levels[0] = {
        .ptr = image_pixels,
        .size = pixel_data_size
      },
      .label = "texcube-image",
    };

    sg_image img = sg_make_image(&img_desc);
    sg_view_desc view_dsc = (sg_view_desc){
       .texture {.image = img},
       .label = "checkboard"
    };

    m_bindings.views[VIEW_tex] = sg_make_view(&view_dsc);

    sg_sampler_desc sampler_dsc = (sg_sampler_desc){
      .min_filter = SG_FILTER_NEAREST,
      .mag_filter = SG_FILTER_NEAREST,
      .wrap_u = SG_WRAP_CLAMP_TO_BORDER,
      .wrap_v = SG_WRAP_CLAMP_TO_BORDER,
      .wrap_w = SG_WRAP_CLAMP_TO_BORDER,
      .border_color = SG_BORDERCOLOR_TRANSPARENT_BLACK,
      .label = "texcube-sampler",
    };

    m_bindings.samplers[SMP_smp] = sg_make_sampler(&sampler_dsc);

    float uv_max_x = 256.0 / img_width;
    float uv_max_y = 256.0 / img_height;

    // pipeline
    Vertex vertices[] = {
      Vertex {
        .position = glm::vec3{ 1.0f,  1.0f, 0.0f },
        .color = 0xff3c14dc,
        .uv = glm::vec2{uv_max_x, uv_max_y},
      },
      Vertex {
        .position = glm::vec3{ 1.0f,  -1.0f, 0.0f },
        .color = 0xff3c14dc,
        .uv = glm::vec2{uv_max_x, 0},
      },
      Vertex {
        .position = glm::vec3{ -1.0f,  -1.0f, 0.0f },
        .color = 0xff3c14dc,
        .uv = glm::vec2{0, 0},
      },
      Vertex {
        .position = glm::vec3{ -1.0f,  1.0f, 0.0f },
        .color = 0xff3c14dc,
        .uv = glm::vec2{0, uv_max_y},
      },
    };

    uint16_t indices[] = {0, 1, 3, 1, 2, 3};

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

    sg_shader shd = sg_make_shader(triangle_shader_desc(sg_query_backend()));

    sg_pipeline_desc dsc = (sg_pipeline_desc){
      .shader = shd,
      .index_type = SG_INDEXTYPE_UINT16,
      .cull_mode = SG_CULLMODE_BACK,
      .colors[0] = {
        .blend = {
          .enabled = true,
          .src_factor_rgb = SG_BLENDFACTOR_SRC_ALPHA,
          .dst_factor_rgb = SG_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
          .op_rgb = SG_BLENDOP_ADD,

          .src_factor_alpha = SG_BLENDFACTOR_ONE,
          .dst_factor_alpha = SG_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
          .op_alpha = SG_BLENDOP_ADD,
        }
      },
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
        .clear_value = {1.0, 1.0, 1.0, 1}
      },
    };

    lbox.anchor = SLBX_ANCHOR_CENTER;
    lbox.content_aspect_ratio = 1.0;
  };

  void end(){
    stbi_image_free(image_pixels);
  }
};

#endif
