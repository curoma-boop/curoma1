#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <iostream>
int main() {
  using namespace ftxui;
  auto doc = vbox({
    text("FTXUI + C++ in Docker") | bold | center | color(Color::Cyan),
    separator(),
    text("Author: Timur") | center | color(Color::Green),
  }) | border;
  auto screen = Screen::Create(Dimension::Fixed(46), Dimension::Fit(doc));
  Render(screen, doc);
  screen.Print();
  std::cout << std::endl;
  return 0;
}
