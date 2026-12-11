#include "app/BowserOSApp.h"
#include "app/ModoPrueba.h"

int main(int argc, char* argv[]) {
    if (argc > 1) {
        ejecutarModoPrueba(argc, argv);
        return 0;
    }

    BowserOSApp app;
    app.ejecutar();
    return 0;
}