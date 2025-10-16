#include <QApplication>
#include "interface.h"


int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    TInterface polynom = TInterface("polynom");
    polynom.show();
    return a.exec();
}