#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <iostream>
int main() {
  using namespace ftxui;
  auto doc = window(text(" WOW FTXUI DASHBOARD ") | bold | color(Color::Yellow),
    vbox({
      hbox({ text("CPU: ") | bold, gauge(0.42f) | color(Color::Green), text(" 42%") }),
      hbox({ text("RAM: ") | bold, gauge(0.68f) | color(Color::Cyan), text(" 68%") }),
      separator(),
      text("Docker + C++17 + FTXUI | Timur") | center | color(Color::Magenta),
    })
  );
  auto screen = Screen::Create(Dimension::Fixed(52), Dimension::Fit(doc));
  Render(screen, doc);
  screen.Print();
  std::cout << std::endl;
  return 0;
}
