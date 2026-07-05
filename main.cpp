#include "mainwindow.h"
#include "dialog.h" // Incluimos tu login
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Dialog login; // Creamos la ventana de login

    // Ejecutamos el login y esperamos el resultado
    if (login.exec() == QDialog::Accepted) {
        // Si el login fue exitoso (se llamó a this->accept())
        MainWindow w;
        w.show(); // Mostramos la interfaz de Control de Estudio
        return a.exec();
    }

    // Si el usuario cerró el login o falló, el programa termina aquí
    return 0;
}
