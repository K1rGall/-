#include <SDL.h>
#include <SDL_ttf.h>

#include <CLI/CLI.hpp>
#include <fmt/core.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>
#include <numeric>

#include "core/Factory.h"
#include "io/JsonLoader.h"
#include "render/PpmRenderer.h"
#include "util/Error.h"

namespace {
struct Rgb {
  std::uint8_t r;
  std::uint8_t g;
  std::uint8_t b;
};

struct Glyph {
  unsigned char rows[7];
};

Glyph glyph_for(char c) {
  // 5x7 bitmap font (MSB -> LSB), only A-Z, 0-9, space, dot, colon, minus, slash.
  switch (c) {
    case 'A': return {{0x1E, 0x21, 0x21, 0x3F, 0x21, 0x21, 0x21}};
    case 'B': return {{0x3E, 0x21, 0x21, 0x3E, 0x21, 0x21, 0x3E}};
    case 'C': return {{0x1E, 0x21, 0x20, 0x20, 0x20, 0x21, 0x1E}};
    case 'D': return {{0x3C, 0x22, 0x21, 0x21, 0x21, 0x22, 0x3C}};
    case 'E': return {{0x3F, 0x20, 0x20, 0x3E, 0x20, 0x20, 0x3F}};
    case 'F': return {{0x3F, 0x20, 0x20, 0x3E, 0x20, 0x20, 0x20}};
    case 'G': return {{0x1E, 0x21, 0x20, 0x2F, 0x21, 0x21, 0x1E}};
    case 'H': return {{0x21, 0x21, 0x21, 0x3F, 0x21, 0x21, 0x21}};
    case 'I': return {{0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x1F}};
    case 'J': return {{0x0F, 0x02, 0x02, 0x02, 0x22, 0x22, 0x1C}};
    case 'K': return {{0x21, 0x22, 0x24, 0x38, 0x24, 0x22, 0x21}};
    case 'L': return {{0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x3F}};
    case 'M': return {{0x21, 0x33, 0x2D, 0x21, 0x21, 0x21, 0x21}};
    case 'N': return {{0x21, 0x31, 0x29, 0x25, 0x23, 0x21, 0x21}};
    case 'O': return {{0x1E, 0x21, 0x21, 0x21, 0x21, 0x21, 0x1E}};
    case 'P': return {{0x3E, 0x21, 0x21, 0x3E, 0x20, 0x20, 0x20}};
    case 'Q': return {{0x1E, 0x21, 0x21, 0x21, 0x25, 0x22, 0x1D}};
    case 'R': return {{0x3E, 0x21, 0x21, 0x3E, 0x24, 0x22, 0x21}};
    case 'S': return {{0x1F, 0x20, 0x20, 0x1E, 0x01, 0x01, 0x3E}};
    case 'T': return {{0x3F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}};
    case 'U': return {{0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x1E}};
    case 'V': return {{0x21, 0x21, 0x21, 0x21, 0x21, 0x12, 0x0C}};
    case 'W': return {{0x21, 0x21, 0x21, 0x21, 0x2D, 0x33, 0x21}};
    case 'X': return {{0x21, 0x21, 0x12, 0x0C, 0x12, 0x21, 0x21}};
    case 'Y': return {{0x21, 0x21, 0x12, 0x0C, 0x04, 0x04, 0x04}};
    case 'Z': return {{0x3F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x3F}};
    case '0': return {{0x1E, 0x21, 0x23, 0x25, 0x29, 0x31, 0x1E}};
    case '1': return {{0x04, 0x0C, 0x14, 0x04, 0x04, 0x04, 0x1F}};
    case '2': return {{0x1E, 0x21, 0x01, 0x06, 0x18, 0x20, 0x3F}};
    case '3': return {{0x1E, 0x21, 0x01, 0x0E, 0x01, 0x21, 0x1E}};
    case '4': return {{0x06, 0x0A, 0x12, 0x22, 0x3F, 0x02, 0x02}};
    case '5': return {{0x3F, 0x20, 0x3E, 0x01, 0x01, 0x21, 0x1E}};
    case '6': return {{0x0E, 0x10, 0x20, 0x3E, 0x21, 0x21, 0x1E}};
    case '7': return {{0x3F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10}};
    case '8': return {{0x1E, 0x21, 0x21, 0x1E, 0x21, 0x21, 0x1E}};
    case '9': return {{0x1E, 0x21, 0x21, 0x1F, 0x01, 0x02, 0x1C}};
    case '.': return {{0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x06}};
    case ':': return {{0x00, 0x06, 0x06, 0x00, 0x06, 0x06, 0x00}};
    case '-': return {{0x00, 0x00, 0x00, 0x1E, 0x00, 0x00, 0x00}};
    case '/': return {{0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x00}};
    default: return {{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}};
  }
}

void draw_text(SDL_Renderer* renderer, int x, int y, int scale, SDL_Color color,
               const std::string& text) {
  SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
  int cursor = x;
  for (char ch : text) {
    if (ch == ' ') {
      cursor += 6 * scale;
      continue;
    }
    Glyph g = glyph_for(ch);
    for (int row = 0; row < 7; ++row) {
      for (int col = 0; col < 5; ++col) {
        if (g.rows[row] & (1u << (4 - col))) {
          SDL_Rect px{cursor + col * scale, y + row * scale, scale, scale};
          SDL_RenderFillRect(renderer, &px);
        }
      }
    }
    cursor += 6 * scale;
  }
}

struct TextTexture {
  SDL_Texture* texture = nullptr;
  int w = 0;
  int h = 0;
  std::string text;
};

void update_text(SDL_Renderer* renderer, TTF_Font* font, const std::string& text,
                 SDL_Color color, TextTexture& out) {
  if (out.texture && out.text == text) return;
  if (out.texture) {
    SDL_DestroyTexture(out.texture);
    out.texture = nullptr;
  }
  out.text = text;
  out.w = 0;
  out.h = 0;
  if (text.empty() || !font) return;
  SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), color);
  if (!surface) return;
  out.texture = SDL_CreateTextureFromSurface(renderer, surface);
  out.w = surface->w;
  out.h = surface->h;
  SDL_FreeSurface(surface);
}

std::filesystem::path pick_font_path() {
  std::vector<std::filesystem::path> candidates = {
      "C:/Windows/Fonts/segoeui.ttf",
      "C:/Windows/Fonts/consola.ttf",
      "C:/Windows/Fonts/arial.ttf",
      "C:/Windows/Fonts/calibri.ttf",
  };
  for (const auto& path : candidates) {
    if (std::filesystem::exists(path)) return path;
  }
  return {};
}

void draw_text_tex(SDL_Renderer* renderer, int x, int y, const TextTexture& tex) {
  if (!tex.texture) return;
  SDL_Rect dst{x, y, tex.w, tex.h};
  SDL_RenderCopy(renderer, tex.texture, nullptr, &dst);
}

std::uint32_t pack_color(std::uint8_t r, std::uint8_t g, std::uint8_t b) {
  return 0xFF000000u | (static_cast<std::uint32_t>(r) << 16) |
         (static_cast<std::uint32_t>(g) << 8) | static_cast<std::uint32_t>(b);
}

std::uint8_t to_u8(double v) {
  int iv = static_cast<int>(std::lround(v * 255.0));
  iv = std::clamp(iv, 0, 255);
  return static_cast<std::uint8_t>(iv);
}

Rgb hsv_to_rgb(double h, double s, double v) {
  h = std::fmod(h, 360.0);
  if (h < 0.0) h += 360.0;
  s = std::clamp(s, 0.0, 1.0);
  v = std::clamp(v, 0.0, 1.0);

  double c = v * s;
  double x = c * (1.0 - std::fabs(std::fmod(h / 60.0, 2.0) - 1.0));
  double m = v - c;
  double r1 = 0.0;
  double g1 = 0.0;
  double b1 = 0.0;

  if (h < 60.0) {
    r1 = c;
    g1 = x;
  } else if (h < 120.0) {
    r1 = x;
    g1 = c;
  } else if (h < 180.0) {
    g1 = c;
    b1 = x;
  } else if (h < 240.0) {
    g1 = x;
    b1 = c;
  } else if (h < 300.0) {
    r1 = x;
    b1 = c;
  } else {
    r1 = c;
    b1 = x;
  }

  return {to_u8(r1 + m), to_u8(g1 + m), to_u8(b1 + m)};
}

std::vector<std::uint32_t> build_palette(std::size_t states, std::string_view scheme) {
  if (states == 0) states = 1;
  std::vector<std::uint32_t> out;
  out.reserve(states);

  if (scheme == "classic") {
    auto base = ca::PpmRenderer::default_palette();
    if (base.empty()) base.push_back({0, 0, 0});
    for (std::size_t i = 0; i < states; ++i) {
      const auto& c = base[std::min(i, base.size() - 1)];
      out.push_back(pack_color(c.r, c.g, c.b));
    }
    return out;
  }

  out.resize(states, pack_color(0, 0, 0));
  if (states <= 1) return out;
  const double denom = static_cast<double>(states - 1);
  for (std::size_t i = 1; i < states; ++i) {
    double h = 359.0 * static_cast<double>(i - 1) / denom;
    auto rgb = hsv_to_rgb(h, 0.85, 0.95);
    out[i] = pack_color(rgb.r, rgb.g, rgb.b);
  }
  return out;
}

void fill_pixels(std::vector<std::uint32_t>& pixels, const ca::Grid& grid,
                 const std::vector<std::uint32_t>& palette) {
  const std::size_t n = static_cast<std::size_t>(grid.size());
  const std::size_t palette_size = palette.size();
  const std::uint32_t fallback = palette.back();

  for (ca::Index y = 0; y < static_cast<ca::Index>(n); ++y) {
    for (ca::Index x = 0; x < static_cast<ca::Index>(n); ++x) {
      auto v = grid.at_curr(x, y);
      std::size_t idx = static_cast<std::size_t>(v);
      std::uint32_t color = idx < palette_size ? palette[idx] : fallback;
      pixels[static_cast<std::size_t>(y) * n + static_cast<std::size_t>(x)] = color;
    }
  }
}

struct Metrics {
  double density = 0.0;
  double mean = 0.0;
};

Metrics compute_metrics(const ca::Grid& grid) {
  const std::size_t n = static_cast<std::size_t>(grid.size());
  const std::size_t total = n * n;
  std::size_t alive = 0;
  std::uint64_t sum = 0;

  for (ca::Index y = 0; y < static_cast<ca::Index>(n); ++y) {
    for (ca::Index x = 0; x < static_cast<ca::Index>(n); ++x) {
      auto v = grid.at_curr(x, y);
      if (v != 0) ++alive;
      sum += static_cast<std::uint64_t>(v);
    }
  }

  Metrics m;
  if (total > 0) {
    m.density = static_cast<double>(alive) / static_cast<double>(total);
    m.mean = static_cast<double>(sum) / static_cast<double>(total);
  }
  return m;
}

void draw_metrics_overlay(SDL_Renderer* renderer, const Metrics& m,
                          const std::vector<double>& density_history,
                          std::size_t states, bool show_metrics,
                          bool use_ttf, TTF_Font* label_font,
                          TextTexture& metrics_label, TextTexture& density_label,
                          TextTexture& mean_label,
                          TextTexture& density_value, TextTexture& mean_value) {
  SDL_Rect toggle{12, 12, 110, 24};
  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
  SDL_Color toggle_fill = show_metrics ? SDL_Color{46, 120, 130, 220}
                                       : SDL_Color{80, 88, 100, 200};
  SDL_SetRenderDrawColor(renderer, toggle_fill.r, toggle_fill.g, toggle_fill.b,
                         toggle_fill.a);
  SDL_RenderFillRect(renderer, &toggle);
  SDL_SetRenderDrawColor(renderer, 10, 14, 22, 220);
  SDL_RenderDrawRect(renderer, &toggle);
  if (use_ttf) {
    update_text(renderer, label_font, "METRICS", SDL_Color{230, 235, 240, 255},
                metrics_label);
    draw_text_tex(renderer, toggle.x + 8, toggle.y + 3, metrics_label);
  } else {
    draw_text(renderer, toggle.x + 8, toggle.y + 5, 2, SDL_Color{230, 235, 240, 255},
              "METRICS");
  }

  if (!show_metrics) {
    return;
  }

  SDL_SetRenderDrawColor(renderer, 10, 14, 22, 180);
  SDL_Rect panel{12, 42, 260, 92};
  SDL_RenderFillRect(renderer, &panel);

  // density bar
  SDL_SetRenderDrawColor(renderer, 46, 120, 130, 220);
  int bar_w = static_cast<int>(200 * std::clamp(m.density, 0.0, 1.0));
  SDL_Rect bar{20, 58, bar_w, 10};
  SDL_RenderFillRect(renderer, &bar);

  // mean bar (normalized by states)
  SDL_SetRenderDrawColor(renderer, 180, 180, 200, 220);
  double denom = states > 1 ? static_cast<double>(states - 1) : 1.0;
  int mean_w = static_cast<int>(200 * std::clamp(m.mean / denom, 0.0, 1.0));
  SDL_Rect bar2{20, 78, mean_w, 8};
  SDL_RenderFillRect(renderer, &bar2);

  // history sparkline
  if (density_history.size() > 1) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 180);
    int x0 = 20;
    int y0 = 114;
    int w = 200;
    int h = 12;
    std::size_t count = density_history.size();
    for (std::size_t i = 1; i < count; ++i) {
      double a = std::clamp(density_history[i - 1], 0.0, 1.0);
      double b = std::clamp(density_history[i], 0.0, 1.0);
      int x1 = x0 + static_cast<int>((i - 1) * w / (count - 1));
      int x2 = x0 + static_cast<int>(i * w / (count - 1));
      int y1 = y0 - static_cast<int>(a * h);
      int y2 = y0 - static_cast<int>(b * h);
      SDL_RenderDrawLine(renderer, x1, y1, x2, y2);
    }
  }

  // labels
  SDL_Color label = SDL_Color{230, 235, 240, 255};
  SDL_Color value = SDL_Color{200, 210, 220, 255};
  if (use_ttf) {
    update_text(renderer, label_font, "DENSITY", label, density_label);
    update_text(renderer, label_font, "MEAN", label, mean_label);
    update_text(renderer, label_font, fmt::format("{:.3f}", m.density), value, density_value);
    update_text(renderer, label_font, fmt::format("{:.3f}", m.mean), value, mean_value);
    draw_text_tex(renderer, 20, 44, density_label);
    draw_text_tex(renderer, 120, 44, density_value);
    draw_text_tex(renderer, 20, 66, mean_label);
    draw_text_tex(renderer, 120, 66, mean_value);
  } else {
    draw_text(renderer, 20, 44, 2, label, "DENSITY");
    draw_text(renderer, 120, 44, 2, value, fmt::format("{:.3f}", m.density));
    draw_text(renderer, 20, 66, 2, label, "MEAN");
    draw_text(renderer, 120, 66, 2, value, fmt::format("{:.3f}", m.mean));
  }
}
}  // namespace

int main(int argc, char** argv) {
  CLI::App app{"CA Engine GUI"};
  std::string config_path;
  int cell_size = 16;
  int fps = 30;
  std::size_t steps_per_frame = 1;
  std::size_t threads = 1;
    bool no_vsync = false;
    std::string palette_scheme = "hsv";
    bool show_metrics = true;

    app.add_option("-c,--config", config_path, "Path to config JSON")->required();
  app.add_option("--cell", cell_size, "Cell size in pixels")
      ->check(CLI::PositiveNumber);
  app.add_option("--fps", fps, "Target FPS (used only when vsync is off)")
      ->check(CLI::PositiveNumber);
  app.add_option("--steps-per-frame", steps_per_frame, "Simulation steps per frame")
      ->check(CLI::PositiveNumber);
  app.add_option("-t,--threads", threads, "Threads for parallel step (>=1)")
      ->check(CLI::PositiveNumber);
  app.add_flag("--no-vsync", no_vsync, "Disable vsync and use --fps limiter");
    app.add_option("--palette", palette_scheme, "Palette: hsv|classic")
      ->check(CLI::IsMember({"hsv", "classic"}));
    app.add_flag("--metrics", show_metrics, "Show metrics overlay (default on)");
    app.add_flag("--no-metrics", show_metrics, "Hide metrics overlay")
      ->default_val(false);

  try {
    app.parse(argc, argv);
  } catch (const CLI::ParseError& e) {
    return app.exit(e);
  }

  try {
    auto cfg = ca::JsonLoader::from_file(config_path);
    auto automaton = ca::build_automaton(cfg);

    if (cfg.grid.size <= 0) {
      fmt::println(stderr, "Grid size must be positive");
      return 1;
    }

    const int grid_size = static_cast<int>(cfg.grid.size);
    const int window_w = grid_size * cell_size;
    const int window_h = grid_size * cell_size;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
      fmt::println(stderr, "SDL_Init failed: {}", SDL_GetError());
      return 1;
    }

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");

    SDL_Window* window = SDL_CreateWindow("CA Engine GUI", SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED, window_w, window_h,
                                          SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window) {
      fmt::println(stderr, "SDL_CreateWindow failed: {}", SDL_GetError());
      SDL_Quit();
      return 1;
    }

    Uint32 renderer_flags = SDL_RENDERER_ACCELERATED;
    if (!no_vsync) renderer_flags |= SDL_RENDERER_PRESENTVSYNC;
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, renderer_flags);
    if (!renderer) {
      fmt::println(stderr, "SDL_CreateRenderer failed: {}", SDL_GetError());
      SDL_DestroyWindow(window);
      SDL_Quit();
      return 1;
    }

    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                             SDL_TEXTUREACCESS_STREAMING, grid_size, grid_size);
    if (!texture) {
      fmt::println(stderr, "SDL_CreateTexture failed: {}", SDL_GetError());
      SDL_DestroyRenderer(renderer);
      SDL_DestroyWindow(window);
      SDL_Quit();
      return 1;
    }

    auto palette = build_palette(static_cast<std::size_t>(cfg.grid.states), palette_scheme);
    std::vector<std::uint32_t> pixels(static_cast<std::size_t>(grid_size) *
                                      static_cast<std::size_t>(grid_size));
    std::vector<double> density_history;
    density_history.reserve(240);
    TextTexture metrics_label_tex;
    TextTexture density_label_tex;
    TextTexture mean_label_tex;
    TextTexture density_value_tex;
    TextTexture mean_value_tex;
    bool use_ttf = true;
    TTF_Font* metrics_font = nullptr;
    if (TTF_Init() != 0) {
      use_ttf = false;
    } else {
      auto font_path = pick_font_path();
      if (font_path.empty()) {
        use_ttf = false;
      } else {
        metrics_font = TTF_OpenFont(font_path.string().c_str(), 14);
        if (!metrics_font) use_ttf = false;
      }
    }

    fmt::println("Controls: space=pause, n/right=step, +/-=speed, m=metrics, esc=quit");

    bool running = true;
    bool paused = false;
    bool step_once = false;
    std::uint64_t steps_done = 0;
    Uint32 last_title = SDL_GetTicks();

    while (running) {
      Uint32 frame_start = SDL_GetTicks();
      SDL_Event event;
      while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
          running = false;
        } else if (event.type == SDL_KEYDOWN) {
          switch (event.key.keysym.sym) {
            case SDLK_ESCAPE:
              running = false;
              break;
            case SDLK_SPACE:
              paused = !paused;
              break;
            case SDLK_RIGHT:
            case SDLK_n:
              paused = true;
              step_once = true;
              break;
            case SDLK_PLUS:
            case SDLK_EQUALS:
            case SDLK_KP_PLUS:
            case SDLK_UP:
              ++steps_per_frame;
              break;
            case SDLK_MINUS:
            case SDLK_KP_MINUS:
            case SDLK_DOWN:
              if (steps_per_frame > 1) --steps_per_frame;
              break;
            case SDLK_m:
              show_metrics = !show_metrics;
              break;
            default:
              break;
          }
        }
      } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
        int mx = event.button.x;
        int my = event.button.y;
        SDL_Rect toggle{12, 12, 110, 24};
        if (mx >= toggle.x && mx <= toggle.x + toggle.w && my >= toggle.y &&
            my <= toggle.y + toggle.h) {
          show_metrics = !show_metrics;
        }
      }

      if (!paused || step_once) {
        for (std::size_t i = 0; i < steps_per_frame; ++i) {
          if (threads > 1) {
            automaton.step_parallel(threads);
          } else {
            automaton.step_sequential();
          }
        }
        steps_done += steps_per_frame;
        step_once = false;
      }

      fill_pixels(pixels, automaton.grid(), palette);
      SDL_UpdateTexture(texture, nullptr, pixels.data(),
                        grid_size * static_cast<int>(sizeof(std::uint32_t)));

      SDL_RenderClear(renderer);
      int w = 0;
      int h = 0;
      SDL_GetWindowSize(window, &w, &h);
      SDL_Rect dst{0, 0, w, h};
      SDL_RenderCopy(renderer, texture, nullptr, &dst);

      auto metrics = compute_metrics(automaton.grid());
      if (show_metrics) {
        density_history.push_back(metrics.density);
        if (density_history.size() > 240) {
          density_history.erase(density_history.begin());
        }
      }
      draw_metrics_overlay(renderer, metrics, density_history,
                           static_cast<std::size_t>(cfg.grid.states),
                           show_metrics, use_ttf, metrics_font, metrics_label_tex,
                           density_label_tex, mean_label_tex, density_value_tex, mean_value_tex);

      SDL_RenderPresent(renderer);

      if (no_vsync) {
        Uint32 frame_time = SDL_GetTicks() - frame_start;
        Uint32 target_ms = 1000u / static_cast<Uint32>(fps);
        if (frame_time < target_ms) SDL_Delay(target_ms - frame_time);
      }

      Uint32 now = SDL_GetTicks();
      if (now - last_title >= 250) {
        auto title = fmt::format("CA Engine GUI | steps {} | {} | spf {} | threads {}", steps_done,
                                 paused ? "paused" : "running", steps_per_frame, threads);
        SDL_SetWindowTitle(window, title.c_str());
        last_title = now;
      }
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    if (use_ttf) {
      if (metrics_label_tex.texture) SDL_DestroyTexture(metrics_label_tex.texture);
      if (density_label_tex.texture) SDL_DestroyTexture(density_label_tex.texture);
      if (mean_label_tex.texture) SDL_DestroyTexture(mean_label_tex.texture);
      if (density_value_tex.texture) SDL_DestroyTexture(density_value_tex.texture);
      if (mean_value_tex.texture) SDL_DestroyTexture(mean_value_tex.texture);
      if (metrics_font) TTF_CloseFont(metrics_font);
      TTF_Quit();
    }
    SDL_Quit();
  } catch (const ca::CaError& e) {
    fmt::println(stderr, "Config error: {}", e.what());
    return 1;
  } catch (const std::exception& e) {
    fmt::println(stderr, "Error: {}", e.what());
    return 1;
  }

  return 0;
}
