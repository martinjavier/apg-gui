// SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria <martinjavierd@gmail.com>
// SPDX-License-Identifier: Apache-2.0

#include <QApplication>
#include <QFont>

#include "MainWindow.hpp"
#include "apg.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationVersion(QString::fromStdString(apg::VERSION));
    app.setOrganizationName(QStringLiteral("apg"));
    app.setApplicationName(QStringLiteral("generador-avanzado-contrasenas"));
    app.setApplicationDisplayName(QStringLiteral("Generador Avanzado de Contraseñas"));

    MainWindow window;
    window.resize(620, 480);
    window.show();

    return app.exec();
}
