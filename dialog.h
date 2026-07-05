#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QtSql/QSqlDatabase>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private slots:
    void on_pushButton_clicked();
    void conmutarVisibilidadPassword(); // Controla el cambio de texto y el símbolo

private:
    QSqlDatabase conexion;

    QLabel *lblTitulo;
    QLineEdit *txtUsuario;
    QLineEdit *txtPassword;
    QPushButton *btnLog;
    QLabel *lblImagen;

    QPushButton *btnOjo; // El botón que simulará el ojo con texto
    bool passwordOculta;

    void configurarInterfaz();
};
#endif // DIALOG_H
