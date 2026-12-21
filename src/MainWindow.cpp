// SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria <martinjavierd@gmail.com>
// SPDX-License-Identifier: Apache-2.0

#include "MainWindow.hpp"

#include <QApplication>
#include <QColor>
#include <QCheckBox>
#include <QClipboard>
#include <QFont>
#include <QFontDatabase>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QSlider>
#include <QStyle>
#include <QStyleOptionButton>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <sstream>

namespace {

    // ---------------------------------------------------------------------------
    // Paleta: cambia solo estos valores para retematizar la aplicación.
    // ---------------------------------------------------------------------------
    const QString kBg       = QStringLiteral("#1e222a");
    const QString kSurface  = QStringLiteral("#262c36");
    const QString kBorder   = QStringLiteral("#39414f");
    const QString kFg       = QStringLiteral("#e6edf3");
    const QString kMuted    = QStringLiteral("#8b949e");
    const QString kAccent   = QStringLiteral("#3fb950");
    const QString kOutputBg = QStringLiteral("#0d1117");
    const QString kTextDark = QStringLiteral("#0d1117");
    const QString kUpper    = QStringLiteral("#79c0ff");
    const QString kLower    = QStringLiteral("#d2a8ff");
    const QString kDigits   = QStringLiteral("#ffa657");
    const QString kSymbols  = QStringLiteral("#ff7b72");

    /// Máximo de cantidad permitido por la GUI (independiente de apg::MAX_COUNT).
    constexpr int kCountMaxUi = 15;
    constexpr int kIndicatorSize = 16;

    QString buildStyleSheet() {
        QString qss = QStringLiteral(R"QSS(
QWidget {
    background-color: @BG@;
    color: @FG@;
    font-size: 13px;
}

QGroupBox {
    background-color: @SURFACE@;
    border: 1px solid @BORDER@;
    border-radius: 8px;
    margin-top: 0px;                    /* era 12px: espacio reservado para el título */
    padding: 14px 12px 12px 12px;       /* era 16px arriba */
}

QLabel { background: transparent; }
QLabel#muted       { color: @MUTED@; }
QLabel#valueLabel  { font-weight: 700; }

/* --- Sliders --- */
QSlider { background: transparent; }
QSlider::groove:horizontal {
    height: 6px;
    background: @BORDER@;
    border-radius: 3px;
}
QSlider::sub-page:horizontal {
    background: @ACCENT@;
    border-radius: 3px;
}
QSlider::handle:horizontal {
    width: 18px;
    height: 18px;
    margin: -7px 0px;
    border-radius: 9px;
    background: @FG@;
    border: 2px solid @ACCENT@;
}
QSlider::handle:horizontal:hover { background: #ffffff; }

/* --- Checkboxes: cubo vacío y cubo relleno --- */
QCheckBox { spacing: 8px; background: transparent; }
QCheckBox::indicator {
    width: @INDICATOR@px;
    height: @INDICATOR@px;
    border-radius: 4px;
    border: 1px solid @BORDER@;
    background: @BG@;
}
QCheckBox::indicator:checked {
    background: @ACCENT@;
    border-color: @ACCENT@;
}
QCheckBox[group="upper"]   { color: @UPPER@; }
QCheckBox[group="lower"]   { color: @LOWER@; }
QCheckBox[group="digits"]  { color: @DIGITS@; }
QCheckBox[group="symbols"] { color: @SYMBOLS@; }

QCheckBox[group="upper"]::indicator:checked   { background: @UPPER@;   border-color: @UPPER@; }
QCheckBox[group="lower"]::indicator:checked   { background: @LOWER@;   border-color: @LOWER@; }
QCheckBox[group="digits"]::indicator:checked  { background: @DIGITS@;  border-color: @DIGITS@; }
QCheckBox[group="symbols"]::indicator:checked { background: @SYMBOLS@; border-color: @SYMBOLS@; }

/* --- Botones --- */
QPushButton {
    background: @ACCENT@;
    color: @TEXTDARK@;
    border: none;
    border-radius: 6px;
    padding: 8px 16px;
    font-weight: 600;
}
QPushButton:hover    { background: #2ea043; }
QPushButton:pressed  { background: #238636; }
QPushButton:disabled { background: @BORDER@; color: @MUTED@; }

QPushButton#secondary {
    background: @SURFACE@;
    color: @FG@;
    border: 1px solid @BORDER@;
}
QPushButton#secondary:hover { background: #30363d; }

/* --- Salida --- */
QPlainTextEdit {
    background: @OUTPUTBG@;
    border: 1px solid @BORDER@;
    border-radius: 8px;
    padding: 8px;
    selection-background-color: #388bfd;
    selection-color: #ffffff;
}

/* --- Barra de fuerza --- */
QProgressBar {
    background: @OUTPUTBG@;
    border: 1px solid @BORDER@;
    border-radius: 6px;
    height: 10px;
}
QProgressBar::chunk { border-radius: 5px; }
        )QSS");

        qss.replace("@BG@",       kBg);
        qss.replace("@SURFACE@",  kSurface);
        qss.replace("@BORDER@",   kBorder);
        qss.replace("@FG@",       kFg);
        qss.replace("@MUTED@",    kMuted);
        qss.replace("@ACCENT@",   kAccent);
        qss.replace("@OUTPUTBG@", kOutputBg);
        qss.replace("@TEXTDARK@", kTextDark);
        qss.replace("@UPPER@",    kUpper);
        qss.replace("@LOWER@",    kLower);
        qss.replace("@DIGITS@",   kDigits);
        qss.replace("@SYMBOLS@",  kSymbols);
        qss.replace("@INDICATOR@", QString::number(kIndicatorSize));

        return qss;
    }

    struct StrengthLevel {
        QString color;
        QString label;
    };

    StrengthLevel strengthFor(double bits) {
        if (bits < 60.0)  return {QStringLiteral("#ff7b72"), QStringLiteral("Débil")};
        if (bits < 80.0)  return {QStringLiteral("#d29922"), QStringLiteral("Aceptable")};
        if (bits < 128.0) return {QStringLiteral("#3fb950"), QStringLiteral("Fuerte")};
        return {QStringLiteral("#56d4dd"), QStringLiteral("Excelente")};
    }

    std::size_t poolSize(const std::vector<apg::Group>& groups) {
        std::size_t total = 0;
        for (const apg::Group g : groups) {
            total += apg::group_chars(g).size();
        }
        return total;
    }

    /**
     * Checkbox con indicador propio: el QSS pinta el cubo (vacío o relleno) y aquí
     * se superpone la tilde. Se dibuja con QPainterPath en vez de un glyph "✓"
     * para no depender de que la fuente del sistema tenga ese carácter.
     *
     * Sin Q_OBJECT a propósito: no añade señales ni slots, así que no necesita moc.
     */
    class TickCheckBox : public QCheckBox {
    public:
        explicit TickCheckBox(QWidget* parent = nullptr) : QCheckBox(parent) {}

    protected:
        void paintEvent(QPaintEvent* event) override {
            QCheckBox::paintEvent(event);

            if (!isChecked()) {
                return;  // el cubo vacío ya lo dibuja el QSS
            }

            const QRect r = indicatorRect();
            if (r.width() < 2 || r.height() < 2) {
                return;  // no se pudo resolver: se deja el indicador nativo
            }

            QPainter p(this);
            p.setRenderHint(QPainter::Antialiasing);

            const qreal w = r.width();
            const qreal h = r.height();

            QPainterPath tick;
            tick.moveTo(r.left() + 0.24 * w, r.center().y() + 0.02 * h);
            tick.lineTo(r.left() + 0.43 * w, r.bottom() - 0.28 * h);
            tick.lineTo(r.right() - 0.22 * w, r.top() + 0.30 * h);

            p.setPen(QPen(QColor(kTextDark), qMax(2.0, 0.15 * w),
                          Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawPath(tick);
        }

    private:
        /// Devuelve el rectángulo del indicador en coordenadas del widget.
        QRect indicatorRect() const {
            QStyleOptionButton opt;
            opt.initFrom(this);
            opt.rect = rect();

            // Vía correcta: el indicador es un SubElement, no un SimpleControl.
            QRect r = style()->subElementRect(QStyle::SE_CheckBoxIndicator, &opt, this);
            if (r.width() >= 2 && r.height() >= 2) {
                return r;
            }

            // Respaldo determinista: a la izquierda, centrado verticalmente.
            // kIndicatorSize coincide con el valor inyectado en el QSS.
            return QRect(0, (height() - kIndicatorSize) / 2, kIndicatorSize, kIndicatorSize);
        }
    };

    constexpr int kMaxBarBits = 256;

}  // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("Generador Avanzado de Contraseñas"));

    buildUi();
    setStyleSheet(buildStyleSheet());
    updateSummary();
}

void MainWindow::buildUi() {
    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);
    root->setSpacing(14);

    // ---------------- Parámetros ----------------
    auto* params = new QGroupBox(this);
    auto* form = new QFormLayout(params);
    form->setSpacing(12);

    // --- Longitud ---
    lengthSlider_ = new QSlider(Qt::Horizontal, this);
    lengthSlider_->setRange(static_cast<int>(apg::MIN_LEN),
                            static_cast<int>(apg::MAX_LEN));
    lengthSlider_->setValue(std::clamp(20,
                                       static_cast<int>(apg::MIN_LEN),
                                       static_cast<int>(apg::MAX_LEN)));
    lengthSlider_->setTracking(true);
    lengthSlider_->setTickPosition(QSlider::TicksBelow);
    lengthSlider_->setTickInterval(10);
    lengthSlider_->setPageStep(1);
    lengthSlider_->setFocusPolicy(Qt::StrongFocus);

    lengthValue_ = new QLabel(QString::number(lengthSlider_->value()), this);
    lengthValue_->setObjectName(QStringLiteral("valueLabel"));
    lengthValue_->setMinimumWidth(36);
    lengthValue_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto* sliderRow = new QHBoxLayout();
    sliderRow->setSpacing(10);
    sliderRow->addWidget(lengthSlider_, 1);
    sliderRow->addWidget(lengthValue_);
    auto* sliderWidget = new QWidget(this);
    sliderWidget->setLayout(sliderRow);

    // --- Cantidad: 1..15 ---
    // Se recorta contra apg::MAX_COUNT por si la clase aceptara menos, para que
    // el validador nunca rechace lo que la GUI ofrece.
    int countMin = std::max(1, static_cast<int>(apg::MIN_COUNT));
    int countMax = std::min(kCountMaxUi, static_cast<int>(apg::MAX_COUNT));
    if (countMin > countMax) {
        countMax = countMin;
    }

    countSlider_ = new QSlider(Qt::Horizontal, this);
    countSlider_->setRange(countMin, countMax);
    countSlider_->setValue(countMin);
    countSlider_->setTracking(true);
    countSlider_->setTickPosition(QSlider::TicksBelow);
    countSlider_->setTickInterval(2);
    countSlider_->setPageStep(1);
    countSlider_->setFocusPolicy(Qt::StrongFocus);

    countValue_ = new QLabel(QString::number(countSlider_->value()), this);
    countValue_->setObjectName(QStringLiteral("valueLabel"));
    countValue_->setMinimumWidth(36);
    countValue_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto* countRow = new QHBoxLayout();
    countRow->setSpacing(10);
    countRow->addWidget(countSlider_, 1);
    countRow->addWidget(countValue_);
    auto* countWidget = new QWidget(this);
    countWidget->setLayout(countRow);

    // --- Grupos ---
    auto makeGroup = [this](const QString& text, const QString& prop) {
        auto* box = new TickCheckBox(this);
        box->setText(text);
        box->setProperty("group", prop);
        box->setChecked(true);
        return box;
    };
    upper_   = makeGroup(QStringLiteral("Mayúsculas (A-Z)"), QStringLiteral("upper"));
    lower_   = makeGroup(QStringLiteral("Minúsculas (a-z)"), QStringLiteral("lower"));
    digits_  = makeGroup(QStringLiteral("Digitos (0-9)"),    QStringLiteral("digits"));
    symbols_ = makeGroup(QStringLiteral("Símbolos"),         QStringLiteral("symbols"));

    auto* groupRow = new QHBoxLayout();
    groupRow->setSpacing(14);
    groupRow->addWidget(upper_);
    groupRow->addWidget(lower_);
    groupRow->addWidget(digits_);
    groupRow->addWidget(symbols_);
    groupRow->addStretch();
    auto* groupWidget = new QWidget(this);
    groupWidget->setLayout(groupRow);

    // --- Fuerza y entropía ---
    strengthBar_ = new QProgressBar(this);
    strengthBar_->setRange(0, kMaxBarBits);
    strengthBar_->setTextVisible(false);
    strengthBar_->setFixedHeight(10);

    entropyLabel_  = new QLabel(this);
    entropyLabel_->setObjectName(QStringLiteral("muted"));
    strengthLabel_ = new QLabel(this);

    form->addRow(new QLabel(QStringLiteral("Longitud:")),          sliderWidget);
    form->addRow(new QLabel(QStringLiteral("Grupos:")),            groupWidget);
    form->addRow(new QLabel(QStringLiteral("Cantidad:")),          countWidget);
    form->addRow(new QLabel(QStringLiteral("Fuerza:")),            strengthBar_);
    form->addRow(QString(),                                        strengthLabel_);
    form->addRow(new QLabel(QStringLiteral("Entropía estimada:")), entropyLabel_);

    // ---------------- Acciones ----------------
    auto* buttons = new QHBoxLayout();

    auto* generateBtn = new QPushButton(QStringLiteral("Generar"), this);
    generateBtn->setDefault(true);

    auto* copyBtn = new QPushButton(QStringLiteral("Copiar"), this);
    copyBtn->setObjectName(QStringLiteral("secondary"));

    auto* clearBtn = new QPushButton(QStringLiteral("Vaciar"), this);
    clearBtn->setObjectName(QStringLiteral("secondary"));

    auto* autoCopy = new TickCheckBox(this);
    autoCopy->setText(QStringLiteral("Copiar al portapapeles al generar"));
    autoCopy->setChecked(true);
    autoCopy_ = autoCopy;

    buttons->addWidget(generateBtn);
    buttons->addWidget(copyBtn);
    buttons->addWidget(clearBtn);
    buttons->addStretch();
    buttons->addWidget(autoCopy_);

    // ---------------- Salida ----------------
    output_ = new QPlainTextEdit(this);
    output_->setReadOnly(true);
    output_->setPlaceholderText(
        QStringLiteral("Pulsa «Generar». Se garantiza al menos un carácter "
        "de cada grupo seleccionado."));
    output_->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    output_->setLineWrapMode(QPlainTextEdit::NoWrap);

    statusLabel_ = new QLabel(this);
    statusLabel_->setObjectName(QStringLiteral("muted"));

    root->addWidget(params);
    root->addLayout(buttons);
    root->addWidget(output_, 1);
    root->addWidget(statusLabel_);
    setCentralWidget(central);

    // ---------------- Conexiones ----------------
    connect(generateBtn, &QPushButton::clicked, this, &MainWindow::onGenerate);
    connect(copyBtn,     &QPushButton::clicked, this, &MainWindow::onCopy);
    connect(clearBtn,    &QPushButton::clicked, this, &MainWindow::onClear);

    connect(lengthSlider_, &QSlider::valueChanged, this, [this](int value) {
        lengthValue_->setText(QString::number(value));
        updateSummary();
    });

    connect(countSlider_, &QSlider::valueChanged, this, [this](int value) {
        countValue_->setText(QString::number(value));
    });

    auto refresh = [this] { updateSummary(); };
    connect(upper_,    &QCheckBox::toggled, this, refresh);
    connect(lower_,    &QCheckBox::toggled, this, refresh);
    connect(digits_,   &QCheckBox::toggled, this, refresh);
    connect(symbols_,  &QCheckBox::toggled, this, refresh);
}

std::vector<apg::Group> MainWindow::selectedGroups() const {
    std::vector<apg::Group> groups;
    if (upper_->isChecked())   groups.push_back(apg::Group::Upper);
    if (lower_->isChecked())   groups.push_back(apg::Group::Lower);
    if (digits_->isChecked())  groups.push_back(apg::Group::Digits);
    if (symbols_->isChecked()) groups.push_back(apg::Group::Symbols);
    return groups;
}

void MainWindow::updateSummary() {
    const auto groups = selectedGroups();

    if (groups.empty()) {
        entropyLabel_->setText(QStringLiteral("—"));
        strengthLabel_->setText(QStringLiteral("Selecciona al menos un grupo."));
        strengthLabel_->setStyleSheet(QString());
        strengthBar_->setValue(0);
        strengthBar_->setStyleSheet(QString());
        return;
    }

    const double perChar = std::log2(static_cast<double>(poolSize(groups)));
    const double total   = perChar * static_cast<double>(lengthSlider_->value());
    const auto   level   = strengthFor(total);

    entropyLabel_->setText(QStringLiteral("%1 bits por carácter · %2 en total")
    .arg(perChar, 0, 'f', 2)
    .arg(total, 0, 'f', 0));

    strengthLabel_->setText(QStringLiteral("%1 · %2 bits")
    .arg(level.label)
    .arg(total, 0, 'f', 0));

    // setStyleSheet directo porque el color cambia en ejecución: las propiedades
    // dinámicas en QSS exigen unpolish/polish para refrescarse.
    strengthLabel_->setStyleSheet(QStringLiteral("color: %1; font-weight: 700;")
    .arg(level.color));

    strengthBar_->setValue(static_cast<int>(std::min(total, double(kMaxBarBits))));
    strengthBar_->setStyleSheet(QStringLiteral(
        "QProgressBar::chunk { background-color: %1; border-radius: 5px; }")
    .arg(level.color));
}

void MainWindow::onGenerate() {
    const auto groups = selectedGroups();

    // En la CLI, no pasar grupos equivale a "all". En la GUI, desmarcar todo
    // debe ser un error, no "usar todos", así que se filtra aquí.
    if (groups.empty()) {
        QMessageBox::warning(this, QStringLiteral("Sin grupos"),
                             QStringLiteral("Selecciona al menos un grupo de caracteres."));
        return;
    }

    // Se reconstruyen los argumentos como si fueran de CLI y se reutiliza el
    // validador existente: no se duplican reglas de negocio.
    std::vector<std::string> args;
    args.push_back(std::to_string(lengthSlider_->value()));
    args.push_back(QStringLiteral("-c").toStdString());
    args.push_back(std::to_string(countSlider_->value()));

    QString letters;
    if (upper_->isChecked())   letters += QLatin1Char('U');
    if (lower_->isChecked())   letters += QLatin1Char('L');
    if (digits_->isChecked())  letters += QLatin1Char('N');
    if (symbols_->isChecked()) letters += QLatin1Char('S');
    args.push_back(letters.toStdString());

    const apg::ParseResult result = apg::parse_args(args);

    switch (result.kind) {
        case apg::ParseResult::Kind::Error:
            QMessageBox::warning(this, QStringLiteral("Parámetros inválidos"),
                                 QString::fromStdString(result.error));
            return;
        case apg::ParseResult::Kind::Help:
        case apg::ParseResult::Kind::Version:
            return;
        case apg::ParseResult::Kind::Generate:
            break;
    }

    std::ostringstream buffer;
    for (std::size_t i = 0; i < result.config.count; ++i) {
        buffer << apg::generate(result.config.length, result.config.groups) << '\n';
    }

    passwords_ = QString::fromStdString(buffer.str()).trimmed();
    output_->setPlainText(passwords_);

    if (autoCopy_->isChecked()) {
        copyToClipboard();
    } else {
        statusLabel_->setText(QStringLiteral("Generadas %1 contraseña(s).")
        .arg(countSlider_->value()));
    }
}

void MainWindow::onCopy() {
    if (passwords_.isEmpty()) {
        statusLabel_->setText(QStringLiteral("Nada que copiar."));
        return;
    }
    copyToClipboard();
}

void MainWindow::onClear() {
    passwords_.clear();
    output_->clear();
    statusLabel_->setText(QStringLiteral("Campo vaciado."));
}

void MainWindow::copyToClipboard() {
    QApplication::clipboard()->setText(passwords_);
    statusLabel_->setText(QStringLiteral("Copiado al portapapeles."));
}
