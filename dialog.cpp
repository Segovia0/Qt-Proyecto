#include "dialog.h"
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QVBoxLayout>

Dialog::Dialog(QWidget *parent)
    : QDialog(parent), passwordOculta(true) // Inicia oculta
{
    configurarInterfaz();

    // Tu lógica original de base de datos
    conexion = QSqlDatabase::addDatabase("QSQLITE");
    conexion.setDatabaseName("Hola.db");

    if(conexion.open()){
        QSqlQuery query;
        query.exec("CREATE TABLE IF NOT EXISTS usuario("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                   "nombre TEXT UNIQUE,"
                   "password TEXT)");

        query.prepare("INSERT OR IGNORE INTO usuario (nombre, password) VALUES (:usuario, :contra)");
        query.bindValue(":usuario", "gregorio");
        query.bindValue(":contra", "1234");
        query.exec();
    }
}

void Dialog::configurarInterfaz()
{
    this->setWindowTitle("Login Estudiantil");
    this->resize(800, 450);

    // Cambiamos el fondo blanco por el Azul Oscuro (#0D1B2A)
    this->setStyleSheet("background-color: #0D1B2A; font-family: 'Segoe UI', Arial, sans-serif;");

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    QVBoxLayout *leftLayout = new QVBoxLayout();

    // Título y Subtítulo estilo login.jpeg
    lblTitulo = new QLabel("Sistema de Control De Estudio", this);
    lblTitulo->setStyleSheet("color: white; font-size: 28px; font-weight: bold; margin-bottom: 2px;");

    QLabel *lblSubtitulo = new QLabel("Ingresa tus datos", this);
    lblSubtitulo->setStyleSheet("color: #8D99AE; font-size: 12px; margin-bottom: 30px;");

    // Inputs con línea inferior blanca
    QString estiloInputs = "QLineEdit {"
                           "    background-color: transparent; "
                           "    border: none; "
                           "    border-bottom: 2px solid #FFFFFF; "
                           "    color: white; "
                           "    padding: 8px 35px 8px 4px; " // Espacio a la derecha para el ojo
                           "    font-size: 14px; "
                           "    margin-bottom: 20px;"
                           "}";

    txtUsuario = new QLineEdit(this);
    txtUsuario->setPlaceholderText("Nombre de usuario");
    txtUsuario->setStyleSheet(estiloInputs);

    // Contenedor para alinear la contraseña y el botón del ojo en la misma línea
    QWidget *passwordContainer = new QWidget(this);
    QHBoxLayout *passwordLayout = new QHBoxLayout(passwordContainer);
    passwordLayout->setContentsMargins(0, 0, 0, 0);
    passwordLayout->setSpacing(0);

    txtPassword = new QLineEdit(passwordContainer);
    txtPassword->setPlaceholderText("Contraseña");
    txtPassword->setEchoMode(QLineEdit::Password);
    txtPassword->setStyleSheet(estiloInputs);

    // CREACIÓN DEL BOTÓN OJO (Usando caracteres de texto en lugar de imágenes)
    // CREACIÓN DEL BOTÓN OJO OPTIMIZADO
        btnOjo = new QPushButton(passwordContainer);
        btnOjo->setCursor(Qt::PointingHandCursor);

        // Le damos un tamaño un poco más amplio al botón para que no asfixie la imagen
        btnOjo->setFixedSize(34, 28);

        // Ajustamos el tamaño interno de la imagen (IconSize) para que quepa COMPLETAMENTE
        // Si tus imágenes son muy grandes, dejarlas en 18x18 o 20x20 evitará que se corten
        btnOjo->setIconSize(QSize(30, 30));
        btnOjo->setIcon(QIcon(":/iconos/ojo_cerrado.png"));

        // ESTILO HOJA DE ESPECIFICACIONES (QSS)
        // Forzamos la transparencia absoluta, eliminamos bordes y centramos los elementos internos
        btnOjo->setStyleSheet(
            "QPushButton {"
            "   background: transparent;" // Quita el fondo blanco de raíz
            "   background-color: transparent;"
            "   border: none;"
            "   padding: 0px;"
            "   margin-bottom: 10 px;" // Alineado exactamente con el margen del QLineEdit
            "}"
            "QPushButton:hover {"
            "   background: transparent;" // Evita que se pinte un recuadro gris al pasar el mouse
            "}"
        );
    // Unimos los dos elementos en el layout horizontal del contenedor
    passwordLayout->addWidget(txtPassword, 1);
    passwordLayout->addWidget(btnOjo);

    // Conectamos el clic directamente a la función de intercambio
    connect(btnOjo, &QPushButton::clicked, this, &Dialog::conmutarVisibilidadPassword);

    // Botón de Login Morado de login.jpeg
    btnLog = new QPushButton("Login", this);
    btnLog->setCursor(Qt::PointingHandCursor);
    btnLog->setStyleSheet(
        "QPushButton {"
        "   background-color: #7C3AED; color: white; border-radius: 20px;"
        "   padding: 12px 35px; font-weight: bold; font-size: 14px; margin-top: 20px;"
        "}"
        "QPushButton:hover { background-color: #9061F9; }"
    );

    connect(btnLog, &QPushButton::clicked, this, &Dialog::on_pushButton_clicked);

    // Organizar layouts izquierdos
    leftLayout->addStretch();
    leftLayout->addWidget(lblTitulo);
    leftLayout->addWidget(lblSubtitulo);
    leftLayout->addWidget(txtUsuario);
    leftLayout->addWidget(passwordContainer); // Insertamos el bloque completo
    leftLayout->addWidget(btnLog, 0, Qt::AlignLeft);
    leftLayout->addStretch();
    leftLayout->setContentsMargins(60, 0, 60, 0);

    // Lado derecho: El panel morado con la curva y el candado de texto nativo 🔒
    lblImagen = new QLabel(this);
    lblImagen->setStyleSheet(
        "background-color: #7C3AED; "
        "border-top-left-radius: 160px; "
        "border-bottom-left-radius: 160px;"
    );
    lblImagen->setMinimumWidth(400);
    lblImagen->setAlignment(Qt::AlignCenter);
    lblImagen->setText("<font color='white' size='40'>🔒</font>"); // Candado de seguridad directo

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addWidget(lblImagen, 1);
}

// FUNCIÓN DE INTERCAMBIO DINÁMICO
void Dialog::conmutarVisibilidadPassword()
{
    if (passwordOculta) {
        txtPassword->setEchoMode(QLineEdit::Normal);
        btnOjo->setIcon(QIcon(":/iconos/ojo_abierto.png"));
        passwordOculta = false;
    } else {
        txtPassword->setEchoMode(QLineEdit::Password);
        btnOjo->setIcon(QIcon(":/iconos/ojo_cerrado.png"));
        passwordOculta = true;
    }
}

Dialog::~Dialog()
{
    if(conexion.isOpen()){
        conexion.close();
    }
}

void Dialog::on_pushButton_clicked()
{
    QString usuarioInput = txtUsuario->text();
    QString passwordInput = txtPassword->text();

    if(usuarioInput.isEmpty() || passwordInput.isEmpty()){
        QMessageBox::warning(this, "Login", "Campos vacíos");
        return;
    }

    if (!conexion.isOpen()) {
        conexion.open();
    }

    QSqlQuery query(conexion);
    query.prepare("SELECT * FROM usuario WHERE nombre = :user AND password = :pass");
    query.bindValue(":user", usuarioInput);
    query.bindValue(":pass", passwordInput);

    if(query.exec()){
        if(query.next()){
            this->accept();
        } else {
            QMessageBox::warning(this, "Error", "Usuario o contraseña incorrectos.");
        }
    } else {
        QMessageBox::critical(this, "Error de DB", query.lastError().text());
    }
}
