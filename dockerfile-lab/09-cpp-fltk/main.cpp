#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <iostream>
int main() {
  Fl_Window win(400, 160, "FLTK in Docker - Timur");
  Fl_Box box(20, 40, 360, 80, "Hello from FLTK + Docker!");
  box.box(FL_UP_BOX);
  box.labelsize(18);
  win.end();
  std::cout << "FLTK window initialized: 400x160 (API " << Fl::api_version() << ")" << std::endl;
  return 0;
}
