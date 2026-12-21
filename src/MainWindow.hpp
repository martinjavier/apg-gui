// SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria <martinjavierd@gmail.com>
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <QMainWindow>
#include <QString>
#include <QTranslator>
#include <vector>

#include "apg.hpp"

class QButtonGroup;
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

protected:
    void changeEvent(QEvent* event) override;

private slots:
    void onGenerate();
    void onCopy();
    void onClear();

private:
    /// Se guarda el estado, no el texto, para poder retraducirlo.
    enum class Status { None, Generated, NothingToCopy, Cleared, Copied };

    void buildUi();
    void setLanguage(const QString& requested);
    void fixWidthForAllLanguages();
    void retranslateUi();
    void setStatus(Status status);
    void updateStatus();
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

    QLabel*         lengthCaption_   = nullptr;
    QLabel*         groupsCaption_   = nullptr;
    QLabel*         countCaption_    = nullptr;
    QLabel*         strengthCaption_ = nullptr;
    QLabel*         entropyCaption_  = nullptr;
    QPushButton*    generateBtn_     = nullptr;
    QPushButton*    copyBtn_         = nullptr;
    QPushButton*    clearBtn_        = nullptr;
    QButtonGroup*   languageGroup_   = nullptr;

    QTranslator appTranslator_;
    QTranslator qtTranslator_;

    Status  status_         = Status::None;
    int     generatedCount_ = 0;
    QString passwords_;
};
