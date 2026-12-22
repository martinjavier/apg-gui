// SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria <martinjavierd@gmail.com>
// SPDX-License-Identifier: Apache-2.0

#include "MainWindow.hpp"

#include <QApplication>
#include <QButtonGroup>
#include <QColor>
#include <QCheckBox>
#include <QClipboard>
#include <QEvent>
#include <QFont>
#include <QFontDatabase>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QLibraryInfo>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPixmap>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QSettings>
#include <QSlider>
#include <QStyle>
#include <QStyleOptionButton>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <array>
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

/* --- Selector de idioma --- */
QToolButton {
    background: transparent;
    border: 2px solid transparent;
    border-radius: 5px;
    padding: 2px;
}
QToolButton:hover   { background: @SURFACE@; }
QToolButton:focus   { border-color: @MUTED@; }
QToolButton:checked { border-color: @ACCENT@; }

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
        if (bits < 60.0)  return {QStringLiteral("#ff7b72"), MainWindow::tr("Débil")};
        if (bits < 80.0)  return {QStringLiteral("#d29922"), MainWindow::tr("Aceptable")};
        if (bits < 128.0) return {QStringLiteral("#3fb950"), MainWindow::tr("Fuerte")};
        return {QStringLiteral("#56d4dd"), MainWindow::tr("Excelente")};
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

    // ---------------------------------------------------------------------------
    // Idiomas. El español es el idioma del código fuente: no necesita catálogo.
    // ---------------------------------------------------------------------------
    struct Language {
        const char* code;
        const char* name;  // nombre en el propio idioma: no se traduce
    };

    constexpr std::array<Language, 4> kLanguages = {{
        {"es", "Español"},
        {"en", "English"},
        {"de", "Deutsch"},
        {"fr", "Français"},
    }};

    const QString kLanguageKey = QStringLiteral("language");
    const QSize   kFlagSize(24, 16);

    /// Dibuja la bandera en un lienzo lógico de 24x16.
    void paintFlag(QPainter& p, const QString& code) {
        if (code == QLatin1String("es")) {
            p.fillRect(QRectF(0, 0, 24, 16), QColor("#aa151b"));
            p.fillRect(QRectF(0, 4, 24, 8), QColor("#f1bf00"));
        } else if (code == QLatin1String("de")) {
            p.fillRect(QRectF(0, 0, 24, 16), QColor("#000000"));
            p.fillRect(QRectF(0, 16.0 / 3, 24, 32.0 / 3), QColor("#dd0000"));
            p.fillRect(QRectF(0, 32.0 / 3, 24, 16.0 / 3), QColor("#ffce00"));
        } else if (code == QLatin1String("fr")) {
            p.fillRect(QRectF(0, 0, 8, 16), QColor("#0055a4"));
            p.fillRect(QRectF(8, 0, 8, 16), QColor("#ffffff"));
            p.fillRect(QRectF(16, 0, 8, 16), QColor("#ef4135"));
        } else if (code == QLatin1String("en")) {
            // Union Jack simplificada para tamaño de icono.
            const QColor red("#c8102e");
            p.fillRect(QRectF(0, 0, 24, 16), QColor("#012169"));
            for (const QPen& pen : {QPen(Qt::white, 3.2), QPen(red, 1.2)}) {
                p.setPen(pen);
                p.drawLine(QPointF(-3, -2), QPointF(27, 18));
                p.drawLine(QPointF(-3, 18), QPointF(27, -2));
            }
            p.fillRect(QRectF(9.4, 0, 5.2, 16), Qt::white);
            p.fillRect(QRectF(0, 5.4, 24, 5.2), Qt::white);
            p.fillRect(QRectF(10.5, 0, 3, 16), red);
            p.fillRect(QRectF(0, 6.5, 24, 3), red);
        }
    }

    QIcon flagIcon(const QString& code) {
        QIcon icon;
        for (const int scale : {1, 2, 3}) {  // nítida también en pantallas HiDPI
            QPixmap pixmap(kFlagSize * scale);
            pixmap.setDevicePixelRatio(scale);
            pixmap.fill(Qt::transparent);
            QPainter p(&pixmap);
            p.setRenderHint(QPainter::Antialiasing);
            QPainterPath clip;
            clip.addRoundedRect(QRectF(0, 0, 24, 16), 2, 2);
            p.setClipPath(clip);
            paintFlag(p, code);
            p.end();
            icon.addPixmap(pixmap);
        }
        return icon;
    }

}  // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    buildUi();
    setStyleSheet(buildStyleSheet());
    fixWidthForAllLanguages();
    setLanguage(QSettings().value(kLanguageKey).toString());
    retranslateUi();
}

void MainWindow::buildUi() {
    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);
    root->setSpacing(14);

    // ---------------- Idioma ----------------
    languageGroup_ = new QButtonGroup(this);
    auto* languageRow = new QHBoxLayout();
    languageRow->setSpacing(4);
    languageRow->addStretch();
    for (std::size_t i = 0; i < kLanguages.size(); ++i) {
        const QString code = QString::fromLatin1(kLanguages[i].code);
        const QString name = QString::fromUtf8(kLanguages[i].name);
        auto* button = new QToolButton(this);
        button->setIcon(flagIcon(code));
        button->setIconSize(kFlagSize);
        button->setCheckable(true);
        button->setToolTip(name);
        button->setAccessibleName(name);
        button->setCursor(Qt::PointingHandCursor);
        languageGroup_->addButton(button, static_cast<int>(i));
        languageRow->addWidget(button);
        connect(button, &QToolButton::clicked, this, [this, code] {
            setLanguage(code);
            QSettings().setValue(kLanguageKey, code);
        });
    }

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
    auto makeGroup = [this](const QString& prop) {
        auto* box = new TickCheckBox(this);
        box->setProperty("group", prop);
        box->setChecked(true);
        return box;
    };
    upper_   = makeGroup(QStringLiteral("upper"));
    lower_   = makeGroup(QStringLiteral("lower"));
    digits_  = makeGroup(QStringLiteral("digits"));
    symbols_ = makeGroup(QStringLiteral("symbols"));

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

    lengthCaption_   = new QLabel(this);
    groupsCaption_   = new QLabel(this);
    countCaption_    = new QLabel(this);
    strengthCaption_ = new QLabel(this);
    entropyCaption_  = new QLabel(this);

    // Las etiquetas serán más anchas que su texto (véase fixWidthForAllLanguages):
    // se alinean dentro de ellas igual que lo haría el formulario.
    for (QLabel* caption : {lengthCaption_, groupsCaption_, countCaption_,
                            strengthCaption_, entropyCaption_}) {
        caption->setAlignment(form->labelAlignment() | Qt::AlignVCenter);
    }

    form->addRow(lengthCaption_, sliderWidget);
    form->addRow(groupsCaption_, groupWidget);
    form->addRow(countCaption_, countWidget);
#ifdef Q_OS_MACOS
    // El estilo de macOS deja los campos en su ancho mínimo: aquí ocupan todo el
    // ancho. La barra empieza y termina donde los sliders, así que reserva su
    // mismo margen y el hueco del valor.
    constexpr int kRowMargin = 9;
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    for (QHBoxLayout* row : {sliderRow, groupRow, countRow}) {
        row->setContentsMargins(kRowMargin, kRowMargin, kRowMargin, kRowMargin);
    }
    auto* strengthRow = new QHBoxLayout();
    strengthRow->setContentsMargins(kRowMargin, 0, kRowMargin, 0);
    strengthRow->setSpacing(0);
    strengthRow->addWidget(strengthBar_, 1);
    strengthRow->addSpacing(sliderRow->spacing() + lengthValue_->minimumWidth());
    form->addRow(strengthCaption_, strengthRow);
#else
    form->addRow(strengthCaption_, strengthBar_);
#endif
    form->addRow(QString(),                                        strengthLabel_);
    form->addRow(entropyCaption_, entropyLabel_);

    // ---------------- Acciones ----------------
    auto* buttons = new QHBoxLayout();

    generateBtn_ = new QPushButton(this);
    generateBtn_->setDefault(true);

    copyBtn_ = new QPushButton(this);
    copyBtn_->setObjectName(QStringLiteral("secondary"));

    clearBtn_ = new QPushButton(this);
    clearBtn_->setObjectName(QStringLiteral("secondary"));

    auto* autoCopy = new TickCheckBox(this);
    autoCopy->setChecked(true);
    autoCopy_ = autoCopy;

    buttons->addWidget(generateBtn_);
    buttons->addWidget(copyBtn_);
    buttons->addWidget(clearBtn_);
    buttons->addStretch();
    buttons->addWidget(autoCopy_);

    // ---------------- Salida ----------------
    output_ = new QPlainTextEdit(this);
    output_->setReadOnly(true);
    output_->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    output_->setLineWrapMode(QPlainTextEdit::NoWrap);

    statusLabel_ = new QLabel(this);
    statusLabel_->setObjectName(QStringLiteral("muted"));

    root->addLayout(languageRow);
    root->addWidget(params);
    root->addLayout(buttons);
    root->addWidget(output_, 1);
    root->addWidget(statusLabel_);
    setCentralWidget(central);
    lengthSlider_->setFocus();  // que el foco inicial no caiga en las banderas

    // ---------------- Conexiones ----------------
    connect(generateBtn_, &QPushButton::clicked, this, &MainWindow::onGenerate);
    connect(copyBtn_,     &QPushButton::clicked, this, &MainWindow::onCopy);
    connect(clearBtn_,    &QPushButton::clicked, this, &MainWindow::onClear);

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

void MainWindow::setLanguage(const QString& requested) {
    // Un código vacío o desconocido equivale al idioma por defecto (español).
    int index = 0;
    for (std::size_t i = 0; i < kLanguages.size(); ++i) {
        if (requested == QLatin1String(kLanguages[i].code)) {
            index = static_cast<int>(i);
        }
    }
    const QString code = QString::fromLatin1(kLanguages[static_cast<std::size_t>(index)].code);
    languageGroup_->button(index)->setChecked(true);

    // Instalar o quitar un traductor emite LanguageChange (véase changeEvent).
    qApp->removeTranslator(&qtTranslator_);
    qApp->removeTranslator(&appTranslator_);

    // Textos propios de Qt, como los botones de los diálogos.
    if (qtTranslator_.load(QStringLiteral("qtbase_") + code,
                           QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
        qApp->installTranslator(&qtTranslator_);
    }
    if (index != 0 && appTranslator_.load(QStringLiteral(":/i18n/apg-gui_") + code)) {
        qApp->installTranslator(&appTranslator_);
    }
}

/// Reserva para cada texto el ancho de su traducción más larga, de modo que ni
/// los controles ni la ventana se muevan al cambiar de idioma. Se mide en vez de fijar un número porque
/// depende de la fuente y la escala de cada sistema.
void MainWindow::fixWidthForAllLanguages() {
    // Sin esto, los widgets aún no mostrados se medirían sin la hoja de estilos.
    const auto widgets = findChildren<QWidget*>();
    for (QWidget* widget : widgets) {
        widget->ensurePolished();
    }

    // Widgets cuyo ancho depende del texto y desplaza a los demás.
    const std::array<QWidget*, 13> texts = {
        lengthCaption_, groupsCaption_, countCaption_, strengthCaption_, entropyCaption_,
        upper_, lower_, digits_, symbols_,
        generateBtn_, copyBtn_, clearBtn_, autoCopy_,
    };
    for (const Language& language : kLanguages) {
        setLanguage(QString::fromLatin1(language.code));
        retranslateUi();
        for (QWidget* widget : texts) {
            widget->setMinimumWidth(std::max(widget->minimumWidth(), widget->sizeHint().width()));
        }
    }

    int width = 0;
    for (const Language& language : kLanguages) {
        setLanguage(QString::fromLatin1(language.code));
        retranslateUi();
        // Con la ventana aún oculta, los layouts anidados conservarían las
        // medidas del idioma anterior.
        for (QWidget* widget : widgets) {
            widget->updateGeometry();
        }
        width = std::max(width, minimumSizeHint().width());
    }
    setMinimumWidth(width);
}

void MainWindow::changeEvent(QEvent* event) {
    if (event->type() == QEvent::LanguageChange) {
        retranslateUi();
    }
    QMainWindow::changeEvent(event);
}

void MainWindow::retranslateUi() {
    const QString title = tr("Generador Avanzado de Contraseñas");
    QApplication::setApplicationDisplayName(title);
    setWindowTitle(title);

    lengthCaption_->setText(tr("Longitud:"));
    groupsCaption_->setText(tr("Grupos:"));
    countCaption_->setText(tr("Cantidad:"));
    strengthCaption_->setText(tr("Fuerza:"));
    entropyCaption_->setText(tr("Entropía estimada:"));

    upper_->setText(tr("Mayúsculas (A-Z)"));
    lower_->setText(tr("Minúsculas (a-z)"));
    digits_->setText(tr("Dígitos (0-9)"));
    symbols_->setText(tr("Símbolos"));

    generateBtn_->setText(tr("Generar"));
    copyBtn_->setText(tr("Copiar"));
    clearBtn_->setText(tr("Vaciar"));
    autoCopy_->setText(tr("Copiar al portapapeles al generar"));

    output_->setPlaceholderText(
        tr("Pulsa «Generar». Se garantiza al menos un carácter "
           "de cada grupo seleccionado."));

    updateSummary();
    updateStatus();
}

void MainWindow::setStatus(Status status) {
    status_ = status;
    updateStatus();
}

void MainWindow::updateStatus() {
    switch (status_) {
        case Status::None:
            statusLabel_->clear();
            break;
        case Status::Generated:
            statusLabel_->setText(tr("Generadas %1 contraseña(s).").arg(generatedCount_));
            break;
        case Status::NothingToCopy:
            statusLabel_->setText(tr("Nada que copiar."));
            break;
        case Status::Cleared:
            statusLabel_->setText(tr("Campo vaciado."));
            break;
        case Status::Copied:
            statusLabel_->setText(tr("Copiado al portapapeles."));
            break;
    }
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
        strengthLabel_->setText(tr("Selecciona al menos un grupo."));
        strengthLabel_->setStyleSheet(QString());
        strengthBar_->setValue(0);
        strengthBar_->setStyleSheet(QString());
        return;
    }

    const double perChar = std::log2(static_cast<double>(poolSize(groups)));
    const double total   = perChar * static_cast<double>(lengthSlider_->value());
    const auto   level   = strengthFor(total);

    entropyLabel_->setText(tr("%1 bits por carácter · %2 en total")
    .arg(perChar, 0, 'f', 2)
    .arg(total, 0, 'f', 0));

    strengthLabel_->setText(tr("%1 · %2 bits")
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
        QMessageBox::warning(this, tr("Sin grupos"),
                             tr("Selecciona al menos un grupo de caracteres."));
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
            QMessageBox::warning(this, tr("Parámetros inválidos"),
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
        generatedCount_ = static_cast<int>(result.config.count);
        setStatus(Status::Generated);
    }
}

void MainWindow::onCopy() {
    if (passwords_.isEmpty()) {
        setStatus(Status::NothingToCopy);
        return;
    }
    copyToClipboard();
}

void MainWindow::onClear() {
    passwords_.clear();
    output_->clear();
    setStatus(Status::Cleared);
}

void MainWindow::copyToClipboard() {
    QApplication::clipboard()->setText(passwords_);
    setStatus(Status::Copied);
}
