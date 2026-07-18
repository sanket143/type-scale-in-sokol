#include "sokol_gfx.h"
#include "shaders/triangle.glsl.h"
#include "ext/vector_float3.hpp"
#include <cstdint>

typedef struct  {
    glm::vec3 position;
    uint32_t color;
} Vertex;

class GameState {
public:
  int m_width;
  int m_height;

  sg_pipeline m_pipeline;
  sg_bindings m_bindings;
  sg_pass_action m_pass_action;

  void init() {
    // window
    m_height = 540;
    m_width = 960;

    // pipeline
    Vertex vertices[] = {
      Vertex {
        .position = glm::vec3{ 0.0f,  0.5f, 0.5f },
        .color = 0xff0000ff
      },
      Vertex {
        .position = glm::vec3{ 0.5f,  -0.5f, 0.5f },
        .color = 0xff00ff00
      },
      Vertex {
        .position = glm::vec3{ -0.5f,  -0.5f, 0.5f },
        .color = 0xffff0000
      },
    };

    sg_buffer_desc v_buffer_desc = (sg_buffer_desc){
      .data = SG_RANGE(vertices),
      .label = "vertex-buffer"
    };

    m_bindings.vertex_buffers[0] = sg_make_buffer(&v_buffer_desc);

    sg_shader shd = sg_make_shader(triangle_shader_desc(sg_query_backend()));
    sg_pipeline_desc dsc = (sg_pipeline_desc){
      .shader = shd,
      .layout = {
        .attrs = {
          [ATTR_triangle_position].format = SG_VERTEXFORMAT_FLOAT3,
          [ATTR_triangle_color0].format = SG_VERTEXFORMAT_UBYTE4N,
        },
      },
      .label = "triangle-pipeline"
    };

    m_pipeline = sg_make_pipeline(&dsc);
    m_pass_action = (sg_pass_action){
      .colors[0] = {
        .load_action = SG_LOADACTION_CLEAR,
        .clear_value = {0, 0, 0, 1}
      },
    };
  };
};
