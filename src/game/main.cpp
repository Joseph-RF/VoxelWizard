#include "app.hpp"

int main() {

    int window_width  = 1800;
    int window_height = 1000;

    App app(window_width, window_height);
    app.run();

    return 0;
}
