#include <QApplication>
#include <QFont>
#include "DashboardWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Application metadata
    app.setApplicationName("Employee Management System");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("EMS Pro");

    // Default application font
    QFont font("Segoe UI", 10);
    font.setStyleHint(QFont::SansSerif);
    app.setFont(font);

    // Launch main window
    DashboardWindow window;
    window.show();

    return app.exec();
}
