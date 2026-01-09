#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Output.H>

Fl_Input* input;
Fl_Output* output;

void on_button_click(Fl_Widget* w, void*) {
    output->value(input->value());
}

int main() {
    Fl_Window* window = new Fl_Window(300, 200, "Simple C++ GUI");

    input = new Fl_Input(100, 40, 160, 30, "Enter:");
    Fl_Button* button = new Fl_Button(100, 90, 100, 30, "Submit");
    output = new Fl_Output(100, 140, 160, 30, "Output:");

    button->callback(on_button_click);

    window->end();
    window->show();
    return Fl::run();
}
