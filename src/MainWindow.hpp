// SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria <martinjavierd@gmail.com>
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <QMainWindow>
#include <QString>
#include <vector>

#include "apg.hpp"

class QCheckBox;
class QLabel;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QSlider;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onGenerate();
    void onCopy();
    void onClear();

private:
    void buildUi();
    void updateSummary();
    void copyToClipboard();
    std::vector<apg::Group> selectedGroups() const;

    QSlider*        lengthSlider_ = nullptr;
    QLabel*         lengthValue_  = nullptr;
    QSlider*        countSlider_  = nullptr;
    QLabel*         countValue_   = nullptr;
    QCheckBox*      upper_        = nullptr;
    QCheckBox*      lower_        = nullptr;
    QCheckBox*      digits_       = nullptr;
    QCheckBox*      symbols_      = nullptr;
    QCheckBox*      autoCopy_     = nullptr;
    QPlainTextEdit* output_       = nullptr;
    QProgressBar*   strengthBar_  = nullptr;
    QLabel*         entropyLabel_ = nullptr;
    QLabel*         strengthLabel_ = nullptr;
    QLabel*         statusLabel_   = nullptr;

    QString passwords_;
};
