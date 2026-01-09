#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Multiline_Output.H>
#include <string>
#include <cctype>
#include <FL/Fl_Box.H>

Fl_Box* progress_bar;


Fl_Input* input;
Fl_Multiline_Output* output;

bool has_upper(const std::string& s) {
    for (char c : s)
        if (std::isupper(c)) return true;
    return false;
}

bool has_digit(const std::string& s) {
    for (char c : s)
        if (std::isdigit(c)) return true;
    return false;
}

bool has_special(const std::string& s) {
    std::string punct = R"(!"#$%&'()*+,-./:;<=>?@[\]^_`{|}~)";
    for (char c : s)
        if (punct.find(c) != std::string::npos) return true;
    return false;
}
void reset_bar() {
    progress_bar->color(FL_RED);
    progress_bar->resize(60, 270, 100, 20);  // small red bar
    progress_bar->label("");
    progress_bar->redraw();
}


void on_check(Fl_Widget*, void*) {
    reset_bar();
    std::string password = input->value();
    int length = password.length();
    int score = length;
    bool upper = has_upper(password);
    bool digit = has_digit(password);
    bool special = has_special(password);
    bool valid_length = (length >= 7 && length <= 14);

    std::string messages;

    if (!upper) messages += "Missing Uppercase Letter\n";
    if (!special) messages += "Missing Special Character\n";
    if (!digit) messages += "Missing Number\n";
    if (!valid_length) messages += "Length must be between 7 and 14\n";

    Fl_Color bar_color;
    int bar_width;

    if (!messages.empty()) {
        messages = "Invalid Password\nScore: " + std::to_string(score) + "\n" + messages;
        bar_color = FL_RED;
        bar_width = 100;
    } else {
        std::string strength;
        if (score > 14){
            strength = "Invalid Password";
            bar_color = FL_RED;
            bar_width = 100;
        }
        else if (score >= 13){
            strength = "Very Strong";
            bar_color = FL_GREEN;
            bar_width = 280;
        }
        else if (score >= 10){
            strength = "Strong";
            bar_color = FL_YELLOW;
            bar_width = 220;
        }
        else if (score >= 7){
            strength = "Moderate";
            bar_color = FL_DARK_YELLOW;
            bar_width = 150;
        }
        else{
            strength = "Invalid Password";
            bar_color = FL_RED;
            bar_width = 100;
        }
        messages = "Strength: " + strength + "\nScore: " + std::to_string(score);
    }
    // Set progress bar size and color
    progress_bar->color(bar_color);
    progress_bar->resize(60, 270, bar_width, 20);
    progress_bar->label("");
    progress_bar->redraw();

    output->value(messages.c_str());
}

int main() {
    Fl_Window* window = new Fl_Window(1512, 982, "Password Strength Checker");

    progress_bar = new Fl_Box(FL_FLAT_BOX, 60, 270, 100, 20, "");
    progress_bar->color(FL_RED);

    input = new Fl_Input(150, 40, 200, 30, "Enter Password:");
    Fl_Button* button = new Fl_Button(150, 90, 100, 30, "Check Strength");
    output = new Fl_Multiline_Output(50, 140, 300, 120, "");

    button->callback(on_check);

    window->end();
    window->show();
    window->fullscreen();
    return Fl::run();
}
