#include "mainwindow.h"
#include <QApplication>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QStackedWidget>
#include <QLabel>
#include <QLineEdit>
#include <QFormLayout>
#include <QTableView>
#include <QTreeView>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QComboBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlTableModel>
#include <QMessageBox>
#include <QIntValidator>
#include <QSqlError>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(1100, 650);
    QWidget *central = new QWidget();
    setCentralWidget(central);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);

    // ================= STACK & DB (Primero para evitar errores de puntero) ==========
    QStackedWidget *stack = new QStackedWidget();

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("estudio.db");

    if (!db.open()) {
        QMessageBox::critical(this, "Error", "No se pudo abrir la base de datos");
    } else {
        QSqlQuery q;
        q.exec("PRAGMA foreign_keys = ON;");
        q.exec("CREATE TABLE IF NOT EXISTS estudiantes (id INTEGER PRIMARY KEY AUTOINCREMENT, nombre TEXT, apellido TEXT, edad TEXT, cedula TEXT UNIQUE, anio TEXT, seccion TEXT)");
        q.exec("CREATE TABLE IF NOT EXISTS materias (id INTEGER PRIMARY KEY AUTOINCREMENT, nombre TEXT, anio TEXT, profesor TEXT)");
        q.exec("CREATE TABLE IF NOT EXISTS notas (id INTEGER PRIMARY KEY AUTOINCREMENT, estudiante_id INTEGER, materia_id INTEGER, lapso1 INTEGER DEFAULT 0, lapso2 INTEGER DEFAULT 0, lapso3 INTEGER DEFAULT 0, FOREIGN KEY(estudiante_id) REFERENCES estudiantes(id) ON DELETE CASCADE, FOREIGN KEY(materia_id) REFERENCES materias(id) ON DELETE CASCADE)");
    }

    // ================= SIDEBAR ==========
    QWidget *sidebar = new QWidget();
    sidebar->setFixedWidth(200);
    sidebar->setStyleSheet("background:#1E2A38;");
    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);

    QPushButton *btnInicio = new QPushButton("Inicio");
    QPushButton *btnEst = new QPushButton("Estudiantes");
    QPushButton *btnMat = new QPushButton("Materias");
    QPushButton *btnNotas = new QPushButton("Notas");
    QPushButton *btnSalir = new QPushButton("Salir");

    QList<QPushButton*> botones = {btnInicio, btnEst, btnMat, btnNotas};
    for(auto b: botones){
        b->setStyleSheet("QPushButton {background:#2C3E50;color:white;padding:10px;border-radius:10px;} "
                         "QPushButton:hover{background:#8E44AD;}");
        sideLayout->addWidget(b);
    }
    btnSalir->setStyleSheet("QPushButton {background:#E74C3C;color:white;padding:10px;border-radius:10px;}");
    sideLayout->addStretch();
    sideLayout->addWidget(btnSalir);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(stack);

    // ================= PÁGINA INICIO ==========
    QWidget *inicio = new QWidget();
    QVBoxLayout *layoutInicio = new QVBoxLayout(inicio);
    totalEst = new QLabel();
    totalMat = new QLabel();
    topEst = new QLabel();
    totalEst->setStyleSheet("font-size: 18px; font-weight: bold; color: #2C3E50;");
    totalMat->setStyleSheet("font-size: 18px; font-weight: bold; color: #2C3E50;");
    layoutInicio->addWidget(totalEst);
    layoutInicio->addWidget(totalMat);
    layoutInicio->addWidget(topEst);
    stack->addWidget(inicio);

    // ================= PÁGINA ESTUDIANTES ==========
    QWidget *paginaEst = new QWidget();
    QVBoxLayout *layoutEst = new QVBoxLayout(paginaEst);

    // Buscador
    QLineEdit *buscador = new QLineEdit();
    buscador->setPlaceholderText("Buscar por cédula...");
    layoutEst->addWidget(new QLabel("Buscador Rápido:"));
    layoutEst->addWidget(buscador);

    // Árbol
    arbolEstudiantes = new QTreeView();
    modeloArbol = new QStandardItemModel(this);
    modeloArbol->setHorizontalHeaderLabels({"Estructura Académica / Nombre", "Cédula"});
    arbolEstudiantes->setModel(modeloArbol);
    arbolEstudiantes->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layoutEst->addWidget(arbolEstudiantes);

    // Formulario
    nombre = new QLineEdit();
    apellido = new QLineEdit();
    edad = new QLineEdit();
    cedula = new QLineEdit();
    anio = new QComboBox();
    anio->addItems({"1er Año","2do Año", "3er Año", "4to Año","5to Año"});
    seccion = new QComboBox();
    seccion->addItems({"A","B","C"});

    QFormLayout *form = new QFormLayout();
    form->addRow("Nombre:", nombre);
    form->addRow("Apellido:", apellido);
    form->addRow("Edad:", edad);
    form->addRow("Cédula:", cedula);
    form->addRow("Año:", anio);
    form->addRow("Sección:", seccion);
    layoutEst->addLayout(form);

    QHBoxLayout *botonesEst = new QHBoxLayout();
    QPushButton *guardar = new QPushButton("Guardar Estudiante");
    QPushButton *eliminar = new QPushButton("Eliminar Seleccionado");
    guardar->setStyleSheet("background: #27AE60; color: white; padding: 8px;");
    eliminar->setStyleSheet("background: #C0392B; color: white; padding: 8px;");
    botonesEst->addWidget(guardar);
    botonesEst->addWidget(eliminar);
    layoutEst->addLayout(botonesEst);

    // Lógica Buscador
    connect(buscador, &QLineEdit::textChanged, [=](const QString &text){
        if(text.isEmpty()) {
            cargarArbolEstudiantes();
            return;
        }
        modeloArbol->removeRows(0, modeloArbol->rowCount());
        QSqlQuery q;
        q.prepare("SELECT nombre, apellido, cedula, anio, seccion FROM estudiantes WHERE cedula LIKE ?");
        q.addBindValue("%" + text + "%");
        q.exec();
        while(q.next()){
            QStandardItem *itemNom = new QStandardItem(q.value(0).toString() + " " + q.value(1).toString());
            QStandardItem *itemCI = new QStandardItem(q.value(2).toString());
            modeloArbol->appendRow({itemNom, itemCI});
        }
    });

    // Lógica Guardar con Validaciones
    connect(guardar, &QPushButton::clicked, [=](){
        if(nombre->text().isEmpty() || cedula->text().isEmpty()){
            QMessageBox::warning(this, "Validación", "Nombre y Cédula son obligatorios.");
            return;
        }

        QSqlQuery q;
        q.prepare("INSERT INTO estudiantes (nombre, apellido, edad, cedula, anio, seccion) VALUES(?,?,?,?,?,?)");
        q.addBindValue(nombre->text());
        q.addBindValue(apellido->text());
        q.addBindValue(edad->text());
        q.addBindValue(cedula->text());
        q.addBindValue(anio->currentText());
        q.addBindValue(seccion->currentText());

        if(q.exec()) {
            cargarArbolEstudiantes();
            actualizarDashboard();
            nombre->clear(); apellido->clear(); edad->clear(); cedula->clear();
        } else {
            QMessageBox::critical(this, "Error", "La cédula ya existe o hubo un error en la base de datos.");
        }
    });

    // Lógica Eliminar
    connect(eliminar, &QPushButton::clicked, [=](){
        QModelIndex index = arbolEstudiantes->currentIndex();
        if(!index.isValid()) return;

        QString ci = modeloArbol->data(modeloArbol->index(index.row(), 1, index.parent())).toString();
        if(ci.isEmpty()){
            QMessageBox::information(this, "Aviso", "Seleccione un estudiante (no una categoría).");
            return;
        }

        if(QMessageBox::question(this, "Confirmar", "¿Eliminar a este estudiante?") == QMessageBox::Yes){
            QSqlQuery q;
            q.prepare("DELETE FROM estudiantes WHERE cedula = ?");
            q.addBindValue(ci);
            q.exec();
            cargarArbolEstudiantes();
            actualizarDashboard();
        }
    });

    stack->addWidget(paginaEst);

    // ================= PÁGINA MATERIAS ==========
    QWidget *paginaMat = new QWidget();
    QVBoxLayout *layoutMat = new QVBoxLayout(paginaMat);
    nombreMat = new QLineEdit();
    profesor = new QLineEdit();
    anioMat = new QComboBox();
    anioMat->addItems({"1er Año","2do Año","3er Año","4to Año","5to Año"});

    QFormLayout *fMat = new QFormLayout();
    fMat->addRow("Nombre Materia:", nombreMat);
    fMat->addRow("Profesor:", profesor);
    fMat->addRow("Año:", anioMat);
    layoutMat->addLayout(fMat);

    QPushButton *guardarMat = new QPushButton("Guardar Materia");
    layoutMat->addWidget(guardarMat);

    connect(guardarMat, &QPushButton::clicked, [=](){
        if(nombreMat->text().isEmpty()) return;
        QSqlQuery q;
        q.prepare("INSERT INTO materias (nombre, anio, profesor) VALUES(?,?,?)");
        q.addBindValue(nombreMat->text());
        q.addBindValue(anioMat->currentText());
        q.addBindValue(profesor->text());
        q.exec();
        actualizarDashboard();
        nombreMat->clear(); profesor->clear();
    });
    stack->addWidget(paginaMat);

    // ================= PÁGINA NOTAS ==========
    QWidget *paginaNotas = new QWidget();
    QVBoxLayout *layoutNotas = new QVBoxLayout(paginaNotas);
    comboEst = new QComboBox();
    comboMat = new QComboBox();
    l1 = new QLineEdit();
    l1->setValidator(new QIntValidator(0, 20));

    QFormLayout *fNotas = new QFormLayout();
    fNotas->addRow("Estudiante:", comboEst);
    fNotas->addRow("Materia:", comboMat);
    fNotas->addRow("Nota Lapso 1:", l1);
    layoutNotas->addLayout(fNotas);

    QPushButton *guardarNota = new QPushButton("Registrar Nota");
    layoutNotas->addWidget(guardarNota);

    connect(guardarNota, &QPushButton::clicked, [=](){
        if(l1->text().isEmpty()) return;
        QSqlQuery q;
        q.prepare("INSERT INTO notas(estudiante_id, materia_id, lapso1) VALUES(?,?,?)");
        q.addBindValue(comboEst->currentData());
        q.addBindValue(comboMat->currentData());
        q.addBindValue(l1->text().toInt());
        if(q.exec()) {
            QMessageBox::information(this, "Éxito", "Nota registrada.");
            l1->clear();
            actualizarDashboard();
        }
    });
    stack->addWidget(paginaNotas);

    // ================= NAVEGACIÓN ==========
    connect(btnInicio, &QPushButton::clicked, [=](){ stack->setCurrentIndex(0); actualizarDashboard(); });
    connect(btnEst, &QPushButton::clicked, [=](){ stack->setCurrentIndex(1); cargarArbolEstudiantes(); });
    connect(btnMat, &QPushButton::clicked, [=](){ stack->setCurrentIndex(2); });
    connect(btnNotas, &QPushButton::clicked, [=](){
        comboEst->clear();
        QSqlQuery qE("SELECT id, nombre || ' ' || apellido FROM estudiantes");
        while(qE.next()) comboEst->addItem(qE.value(1).toString(), qE.value(0));

        comboMat->clear();
        QSqlQuery qM("SELECT id, nombre FROM materias");
        while(qM.next()) comboMat->addItem(qM.value(1).toString(), qM.value(0));

        stack->setCurrentIndex(3);
    });

    connect(btnSalir, &QPushButton::clicked, this, &QWidget::close);

    actualizarDashboard();
    cargarArbolEstudiantes();
}

MainWindow::~MainWindow() {}

void MainWindow::actualizarDashboard() {
    QSqlQuery q1("SELECT COUNT(*) FROM estudiantes");
    if(q1.next()) totalEst->setText("Total Estudiantes: " + q1.value(0).toString());

    QSqlQuery q2("SELECT COUNT(*) FROM materias");
    if(q2.next()) totalMat->setText("Total Materias: " + q2.value(0).toString());

    QSqlQuery q3("SELECT e.nombre, e.apellido, AVG(n.lapso1) as prom "
                 "FROM notas n JOIN estudiantes e ON e.id=n.estudiante_id "
                 "GROUP BY e.id ORDER BY prom DESC LIMIT 1");
    if(q3.next()) {
        topEst->setText("Estudiante Top: " + q3.value(0).toString() + " (" + q3.value(2).toString() + " pts)");
    } else {
        topEst->setText("Estudiante Top: N/A");
    }
}

void MainWindow::cargarArbolEstudiantes() {
    modeloArbol->removeRows(0, modeloArbol->rowCount());

    QSqlQuery qAnios("SELECT DISTINCT anio FROM estudiantes ORDER BY anio ASC");
    while(qAnios.next()) {
        QString anioStr = qAnios.value(0).toString();
        QStandardItem *nodoAnio = new QStandardItem(anioStr);
        modeloArbol->appendRow(nodoAnio);

        QSqlQuery qSecciones;
        qSecciones.prepare("SELECT DISTINCT seccion FROM estudiantes WHERE anio = ? ORDER BY seccion ASC");
        qSecciones.addBindValue(anioStr);
        qSecciones.exec();

        while(qSecciones.next()) {
            QString seccionStr = qSecciones.value(0).toString();
            QStandardItem *nodoSeccion = new QStandardItem("Sección " + seccionStr);
            nodoAnio->appendRow(nodoSeccion);

            QSqlQuery qEst;
            qEst.prepare("SELECT nombre, apellido, cedula FROM estudiantes WHERE anio = ? AND seccion = ?");
            qEst.addBindValue(anioStr);
            qEst.addBindValue(seccionStr);
            qEst.exec();

            while(qEst.next()) {
                QStandardItem *itemNombre = new QStandardItem(qEst.value(0).toString() + " " + qEst.value(1).toString());
                QStandardItem *itemCedula = new QStandardItem(qEst.value(2).toString());
                nodoSeccion->appendRow({itemNombre, itemCedula});
            }
        }
    }
}
