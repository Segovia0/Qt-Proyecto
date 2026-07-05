Sistema de Control de Estudio e Historial Académico

Un sistema de escritorio moderno, rápido y modular desarrollado en C++ y Qt Framework para la gestión integral de instituciones educativas. La aplicación implementa una arquitectura limpia que separa la interfaz de usuario de la lógica de persistencia de datos, utilizando una base de datos embebida SQLite para un rendimiento óptimo en entornos locales y equipos de bajos recursos.
🚀 Características Clave

    Panel de Control Central (Dashboard): Métricas en tiempo real que reflejan el total de estudiantes inscritos, materias registradas y el rendimiento académico más destacado de forma automatizada.

    Gestión de Estudiantes (CRUD Completo): Módulo para registrar, buscar (con filtros dinámicos en tiempo real por cédula), modificar y eliminar la información de la matrícula estudiantil ordenada por año y sección.

    Control de Materias: Catálogo independiente de asignaturas con asignación de docentes y carga académica distribuida por años de estudio.

    Evaluación por Lapsos: Registro y cálculo preciso de calificaciones estructuradas en tres lapsos académicos, vinculando dinámicamente a los estudiantes con sus respectivas materias mediante llaves foráneas.

    Interfaz Fluida e Intuitiva: Diseño optimizado mediante una barra de navegación izquierda (Sidebar) y un contenedor dinámico (QStackedWidget) que evita ventanas emergentes innecesarias, ofreciendo una experiencia limpia y centralizada.

🛠️ Stack Tecnológico

    Lenguaje de Programación: C++11 / C++14

    Framework de UI: Qt (QtWidgets, QFormLayout, QStackedWidget)

    Gestor de Base de Datos: SQLite 3 (a través del módulo QSqlDatabase de Qt)

    Mapeo de Datos: QSqlTableModel y QSqlQueryModel para la sincronización nativa y reactiva entre las tablas de la interfaz (QTableView) y la base de datos.

    Nota de desarrollo: Este sistema fue diseñado pensando en la eficiencia de recursos y el procesamiento ágil de consultas SQL complejas (como el cálculo automatizado de promedios ponderados y agrupaciones para el top académico), asegurando tiempos de respuesta instantáneos.

Integrantes

-Giovanny Segovia C.I 31.588.187
-Wilfredo Alvarez C.I 30.654.549
-Carlos Colmenares C.I 30.494.200
-Jhon Santiago C.I 31725822
-Magdiel Daboin C.I 32.038.518
-Maria Parra C.I 31.772.006
