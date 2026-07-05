#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QComboBox>
#include <QTreeView>
#include <QStandardItemModel>
#include <QLabel>      // <--- ESTA ES LA QUE TE FALTA Y CAUSA EL ERROR
#include <QStackedWidget>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void cargarArbolEstudiantes();
    void actualizarDashboard();

    // Interfaz de Estudiantes
    QTreeView *arbolEstudiantes;
    QStandardItemModel *modeloArbol;
    QLineEdit *nombre, *apellido, *edad, *cedula;
    QComboBox *anio, *seccion;

    // Interfaz de Materias
    QLineEdit *nombreMat, *profesor;
    QComboBox *anioMat;

    // Interfaz de Notas
    QComboBox *comboEst, *comboMat;
    QLineEdit *l1;

    // Etiquetas del Dashboard (Ahora el .h sí sabrá qué es QLabel)
    QLabel *totalEst;
    QLabel *totalMat;
    QLabel *topEst;
};

#endif
