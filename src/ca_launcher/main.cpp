#include <SDL.h>
#include <SDL_ttf.h>

#include <fmt/core.h>

#include <atomic>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

#if defined(_WIN32)
#include <Windows.h>
#endif

namespace fs = std::filesystem;

namespace {
struct Glyph {
  unsigned char rows[7];
};

Glyph glyph_for(char c) {
  // 5x7 bitmap font (MSB -> LSB), only A-Z, 0-9, space.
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

fs::path pick_font_path() {
  std::vector<fs::path> candidates = {
      "C:/Windows/Fonts/segoeui.ttf",
      "C:/Windows/Fonts/consola.ttf",
      "C:/Windows/Fonts/arial.ttf",
      "C:/Windows/Fonts/calibri.ttf",
  };
  for (const auto& path : candidates) {
    if (fs::exists(path)) return path;
  }
  return {};
}

void draw_text_tex(SDL_Renderer* renderer, int x, int y, const TextTexture& tex) {
  if (!tex.texture) return;
  SDL_Rect dst{x, y, tex.w, tex.h};
  SDL_RenderCopy(renderer, tex.texture, nullptr, &dst);
}

struct Button {
  std::string label;
  SDL_Rect rect;
};

fs::path find_repo_root() {
  fs::path current = fs::current_path();
  for (int i = 0; i < 6; ++i) {
    if (fs::exists(current / "CMakeLists.txt") && fs::exists(current / "configs")) {
      return current;
    }
    current = current.parent_path();
  }
  return fs::current_path();
}

fs::path find_exe(const fs::path& root, const std::vector<fs::path>& candidates) {
  for (const auto& rel : candidates) {
    fs::path full = root / rel;
    if (fs::exists(full)) return full;
  }
  return {};
}

void launch_process(const std::string& command) {
#if defined(_WIN32)
  STARTUPINFOA si{};
  PROCESS_INFORMATION pi{};
  si.cb = sizeof(si);
  std::string cmd = command;
  if (CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
  } else {
    fmt::println(stderr, "Failed to start: {}", command);
  }
#else
  std::system(command.c_str());
#endif
}

void open_file(const fs::path& path) {
#if defined(_WIN32)
  ShellExecuteA(nullptr, "open", path.string().c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
  std::string cmd = "xdg-open \"" + path.string() + "\"";
  std::system(cmd.c_str());
#endif
}
}  // namespace

int main() {
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    fmt::println(stderr, "SDL_Init failed: {}", SDL_GetError());
    return 1;
  }

  constexpr int base_w = 640;
  constexpr int base_h = 360;

  SDL_Window* window = SDL_CreateWindow(" CA Engine Launcher ", SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED, base_w, base_h,
                                        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
  if (!window) {
    fmt::println(stderr, "SDL_CreateWindow failed: {}", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer) {
    fmt::println(stderr, "SDL_CreateRenderer failed: {}", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  SDL_RenderSetLogicalSize(renderer, base_w, base_h);

  bool use_ttf = true;
  TTF_Font* font_title = nullptr;
  TTF_Font* font_status = nullptr;
  TTF_Font* font_button = nullptr;
  if (TTF_Init() != 0) {
    use_ttf = false;
  } else {
    fs::path font_path = pick_font_path();
    if (font_path.empty()) {
      use_ttf = false;
    } else {
      font_title = TTF_OpenFont(font_path.string().c_str(), 28);
      font_status = TTF_OpenFont(font_path.string().c_str(), 18);
      font_button = TTF_OpenFont(font_path.string().c_str(), 18);
      if (!font_title || !font_status || !font_button) {
        use_ttf = false;
      }
    }
  }

  fs::path repo_root = find_repo_root();
  std::atomic<bool> busy{false};
  std::string status = "READY";
  TextTexture title_tex;
  TextTexture status_tex;

  auto run_tests = [&]() {
    if (busy.exchange(true)) return;
    status = "RUNNING TESTS...";
    std::thread([&, root = repo_root]() {
      fs::path script = root / "tools" / "test_ui" / "run_report.ps1";
      std::string cmd = "powershell -ExecutionPolicy Bypass -File \"" + script.string() + "\" -Open";
      std::system(cmd.c_str());
      status = "READY";
      busy = false;
    }).detach();
  };

  auto open_gui = [&]() {
    std::vector<fs::path> candidates = {
        "build/vs2019-debug/src/ca_gui/Debug/ca_gui.exe",
        "build/vs2022-debug/src/ca_gui/Debug/ca_gui.exe",
        "build/debug/src/ca_gui/Debug/ca_gui.exe",
        "build/vs2019-release/src/ca_gui/Release/ca_gui.exe",
        "build/vs2022-release/src/ca_gui/Release/ca_gui.exe",
        "build/release/src/ca_gui/Release/ca_gui.exe",
    };
    fs::path exe = find_exe(repo_root, candidates);
    if (exe.empty()) {
      status = "GUI EXE NOT FOUND";
      return;
    }
    std::string cmd = "\"" + exe.string() + "\" --config \"" +
                      (repo_root / "configs" / "life_classic.json").string() +
                      "\" --cell 10 --palette classic";
    launch_process(cmd);
  };

  auto open_report = [&]() {
    fs::path report = repo_root / "reports" / "test-report.html";
    if (!fs::exists(report)) {
      status = "REPORT NOT FOUND";
      return;
    }
    open_file(report);
  };

  std::vector<Button> buttons = {
      {"RUN TESTS", {0, 0, 0, 0}},
      {"OPEN GUI", {0, 0, 0, 0}},
      {"OPEN REPORT", {0, 0, 0, 0}},
      {"QUIT", {0, 0, 0, 0}},
  };
  std::vector<TextTexture> button_tex(buttons.size());

  if (use_ttf) {
    update_text(renderer, font_title, "CA ENGINE LAUNCHER", SDL_Color{245, 245, 245, 255},
                title_tex);
  }

  bool running = true;
  while (running) {
    int center_x = base_w / 2;
    int button_w = 240;
    int button_h = 44;
    int start_y = base_h / 2 - 110;
    for (std::size_t i = 0; i < buttons.size(); ++i) {
      buttons[i].rect = {center_x - button_w / 2, start_y + static_cast<int>(i) * 60,
                         button_w, button_h};
    }

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
        int mx = event.button.x;
        int my = event.button.y;
        for (const auto& btn : buttons) {
          if (mx >= btn.rect.x && mx <= btn.rect.x + btn.rect.w && my >= btn.rect.y &&
              my <= btn.rect.y + btn.rect.h) {
            if (btn.label == "RUN TESTS") {
              run_tests();
            } else if (btn.label == "OPEN GUI") {
              open_gui();
            } else if (btn.label == "OPEN REPORT") {
              open_report();
            } else if (btn.label == "QUIT") {
              running = false;
            }
          }
        }
      }
    }

    SDL_SetRenderDrawColor(renderer, 16, 20, 30, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 32, 40, 60, 255);
    SDL_Rect header{0, 0, base_w, 72};
    SDL_RenderFillRect(renderer, &header);

    const int left_padding = 20;
    if (use_ttf) {
      update_text(renderer, font_status, status, SDL_Color{140, 160, 180, 255}, status_tex);
      draw_text_tex(renderer, left_padding, 16, title_tex);
      draw_text_tex(renderer, left_padding, 44, status_tex);
    } else {
      draw_text(renderer, left_padding, 18, 3, SDL_Color{245, 245, 245, 255},
                "CA ENGINE LAUNCHER");
      draw_text(renderer, left_padding, 48, 2, SDL_Color{140, 160, 180, 255}, status);
    }

    int mx = 0;
    int my = 0;
    SDL_GetMouseState(&mx, &my);
    for (const auto& btn : buttons) {
      bool hover = mx >= btn.rect.x && mx <= btn.rect.x + btn.rect.w && my >= btn.rect.y &&
                   my <= btn.rect.y + btn.rect.h;
      SDL_Color fill = hover ? SDL_Color{46, 120, 130, 255} : SDL_Color{38, 56, 72, 255};
      SDL_SetRenderDrawColor(renderer, fill.r, fill.g, fill.b, fill.a);
      SDL_RenderFillRect(renderer, &btn.rect);

      SDL_SetRenderDrawColor(renderer, 12, 16, 24, 255);
      SDL_Rect border = btn.rect;
      SDL_RenderDrawRect(renderer, &border);

      if (use_ttf) {
        std::size_t index = static_cast<std::size_t>(&btn - &buttons[0]);
        update_text(renderer, font_button, btn.label, SDL_Color{230, 235, 240, 255},
                    button_tex[index]);
        const auto& tex = button_tex[index];
        int text_x = btn.rect.x + (btn.rect.w - tex.w) / 2;
        int text_y = btn.rect.y + (btn.rect.h - tex.h) / 2;
        draw_text_tex(renderer, text_x, text_y, tex);
      } else {
        int text_scale = 2;
        int text_w = static_cast<int>(btn.label.size()) * 6 * text_scale;
        int text_x = btn.rect.x + (btn.rect.w - text_w) / 2 + 2;
        int text_y = btn.rect.y + (btn.rect.h - 7 * text_scale) / 2;
        draw_text(renderer, text_x, text_y, text_scale, SDL_Color{230, 235, 240, 255},
                  btn.label);
      }
    }

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  if (use_ttf) {
    for (auto& tex : button_tex) {
      if (tex.texture) SDL_DestroyTexture(tex.texture);
    }
    if (title_tex.texture) SDL_DestroyTexture(title_tex.texture);
    if (status_tex.texture) SDL_DestroyTexture(status_tex.texture);
    if (font_title) TTF_CloseFont(font_title);
    if (font_status) TTF_CloseFont(font_status);
    if (font_button) TTF_CloseFont(font_button);
    TTF_Quit();
  }
  SDL_Quit();
  return 0;
}
