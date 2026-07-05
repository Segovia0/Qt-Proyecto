from PyQt5.QtWidgets import (
    QApplication, QWidget, QHBoxLayout, QVBoxLayout,
    QPushButton, QLabel, QFrame, QStackedWidget
)
from PyQt5.QtCore import Qt
import sys


class MainWindow(QWidget):
    def init(self):
        super().init()
        self.setWindowTitle("Sistema de Control de Estudio")
        self.resize(900, 500)

        # Layout principal
        main_layout = QHBoxLayout()
        self.setLayout(main_layout)

        # =====================
        # SIDEBAR
        # =====================
        sidebar = QFrame()
        sidebar.setFixedWidth(200)
        sidebar.setStyleSheet("""
            QFrame {
                background-color: #0f172a;
            }
            QPushButton {
                color: white;
                text-align: left;
                padding: 10px;
                border: none;
            }
            QPushButton:hover {
                background-color: #1e293b;
            }
        """)

        sidebar_layout = QVBoxLayout()
        sidebar.setLayout(sidebar_layout)

        # Usuario
        user_label = QLabel("👤 Heliberth Rondón")
        user_label.setStyleSheet("color: white; padding: 15px;")
        sidebar_layout.addWidget(user_label)

        # Botones (como tu imagen)
        self.btn_inicio = QPushButton("🏠 Inicio")
        self.btn_registrar = QPushButton("➕ Registrar estudiante")
        self.btn_lista = QPushButton("📋 Listado general")
        self.btn_boletin = QPushButton("📝 Gestionar boletín")
        self.btn_buscar = QPushButton("🔍 Buscar estudiante")
        self.btn_modificar = QPushButton("✏️ Modificar datos")
        self.btn_eliminar = QPushButton("🗑️ Eliminar estudiante")
        self.btn_salir = QPushButton("🚪 Salir")

        for btn in [
            self.btn_inicio, self.btn_registrar, self.btn_lista,
            self.btn_boletin, self.btn_buscar, self.btn_modificar,
            self.btn_eliminar, self.btn_salir
        ]:
            sidebar_layout.addWidget(btn)

        sidebar_layout.addStretch()

        # =====================
        # CONTENIDO
        # =====================
        self.stack = QStackedWidget()

        # Pantallas
        self.page_inicio = QLabel("🏠 Inicio")
        self.page_registrar = QLabel("➕ Registrar estudiante")
        self.page_lista = QLabel("📋 Listado general")
        self.page_boletin = QLabel("📝 Boletín")
        self.page_buscar = QLabel("🔍 Buscar")
        self.page_modificar = QLabel("✏️ Modificar")
        self.page_eliminar = QLabel("🗑️ Eliminar")

        # Agregar al stack
        self.stack.addWidget(self.page_inicio)
        self.stack.addWidget(self.page_registrar)
        self.stack.addWidget(self.page_lista)
        self.stack.addWidget(self.page_boletin)
        self.stack.addWidget(self.page_buscar)
        self.stack.addWidget(self.page_modificar)
        self.stack.addWidget(self.page_eliminar)

        # =====================
        # EVENTOS (NAVEGACIÓN)
        # =====================
        self.btn_inicio.clicked.connect(lambda: self.stack.setCurrentWidget(self.page_inicio))
        self.btn_registrar.clicked.connect(lambda: self.stack.setCurrentWidget(self.page_registrar))
        self.btn_lista.clicked.connect(lambda: self.stack.setCurrentWidget(self.page_lista))
        self.btn_boletin.clicked.connect(lambda: self.stack.setCurrentWidget(self.page_boletin))
        self.btn_buscar.clicked.connect(lambda: self.stack.setCurrentWidget(self.page_buscar))
        self.btn_modificar.clicked.connect(lambda: self.stack.setCurrentWidget(self.page_modificar))
        self.btn_eliminar.clicked.connect(lambda: self.stack.setCurrentWidget(self.page_eliminar))

        # =====================
        # AGREGAR AL LAYOUT
        # =====================
        main_layout.addWidget(sidebar)
        main_layout.addWidget(self.stack)


if name == "main":
    app = QApplication(sys.argv)
    window = MainWindow()
    window.show()
    sys.exit(app.exec_())
