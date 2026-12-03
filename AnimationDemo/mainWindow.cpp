#include "mainwindow.h"
#include "overlays.h"
#include "spinner.h"

#include <QComboBox>
#include <QDebug>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QParallelAnimationGroup>
#include <QPauseAnimation>
#include <QPlainTextEdit>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QResizeEvent>
#include <QSequentialAnimationGroup>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent)
    : QWidget(parent)
    , m_stage(nullptr)
    , m_demoBox(nullptr)
    , m_spinner(nullptr)
    , m_note(nullptr)
    , m_dialog(nullptr)
    , m_easingCombo(nullptr)
    , m_probeEdit(nullptr)
    , m_log(nullptr)
    , m_status(nullptr)
    , m_spinBtn(nullptr)
    , m_colorBtn(nullptr)
    , m_geomBtn(nullptr)
    , m_groupBtn(nullptr)
    , m_dialogBtn(nullptr)
    , m_noteBtn(nullptr)
    , m_rootLayout(nullptr)
    , m_ctrlRow1(nullptr)
    , m_ctrlRow2(nullptr)
{
    setupUi();
    log(QStringLiteral("Готово. Нажмите кнопки панели; поле-проба доказывает отзывчивость GUI."));
}

MainWindow::~MainWindow()
{
    qDebug() << "[DESTROY] MainWindow";
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("AnimationDemo: QPropertyAnimation + спиннер"));
    resize(820, 620);

    m_rootLayout = new QVBoxLayout(this);
    m_rootLayout->setContentsMargins(12, 12, 12, 12);
    m_rootLayout->setSpacing(8);

    // «Сцена» с демо-боксом и спиннером.
    m_stage = new QFrame(this);
    m_stage->setFrameShape(QFrame::StyledPanel);
    m_stage->setMinimumHeight(260);
    m_stage->setStyleSheet(QStringLiteral("QFrame { background: #f7f9fb; }"));
    m_rootLayout->addWidget(m_stage, 1);

    m_demoBox = new QWidget(m_stage);
    m_demoBox->setStyleSheet(QStringLiteral("background: #3498db; border-radius: 6px;"));
    m_demoBox->setGeometry(20, 20, 90, 90);

    m_spinner = new SpinnerWidget(m_stage);
    m_spinner->move((m_stage->width() - m_spinner->width()) / 2,
        (m_stage->height() - m_spinner->height()) / 2);

    // Панель 1: кривые + кнопки анимаций.
    m_ctrlRow1 = new QHBoxLayout();
    m_easingCombo = new QComboBox(this);
    m_easingCombo->addItems({ "Linear", "InOutQuad", "OutBounce", "OutElastic", "OutCubic" });

    m_spinBtn = new QPushButton(QStringLiteral("Спиннер старт/стоп"), this);
    m_colorBtn = new QPushButton(QStringLiteral("Цвет спиннера"), this);
    m_geomBtn = new QPushButton(QStringLiteral("Геометрия бокса"), this);
    m_groupBtn = new QPushButton(QStringLiteral("Группа демо"), this);

    m_ctrlRow1->addWidget(new QLabel(QStringLiteral("Easing:"), this));
    m_ctrlRow1->addWidget(m_easingCombo);
    m_ctrlRow1->addWidget(m_spinBtn);
    m_ctrlRow1->addWidget(m_colorBtn);
    m_ctrlRow1->addWidget(m_geomBtn);
    m_ctrlRow1->addWidget(m_groupBtn);
    m_rootLayout->addLayout(m_ctrlRow1);

    // Панель 2: диалог, уведомление, поле-проба.
    m_ctrlRow2 = new QHBoxLayout();
    m_dialogBtn = new QPushButton(QStringLiteral("Fade-диалог"), this);
    m_noteBtn = new QPushButton(QStringLiteral("Уведомление"), this);
    m_probeEdit = new QLineEdit(this);
    m_probeEdit->setPlaceholderText(QStringLiteral("поле-проба (печатайте во время анимаций)"));

    m_ctrlRow2->addWidget(m_dialogBtn);
    m_ctrlRow2->addWidget(m_noteBtn);
    m_ctrlRow2->addWidget(m_probeEdit, 1);
    m_rootLayout->addLayout(m_ctrlRow2);

    // Лог + статус.
    m_log = new QPlainTextEdit(this);
    m_log->setReadOnly(true);
    m_log->setMaximumHeight(120);
    m_rootLayout->addWidget(m_log);

    m_status = new QLabel(this);
    m_rootLayout->addWidget(m_status);

    // Соединения.
    connect(m_spinBtn, &QPushButton::clicked, this, &MainWindow::toggleSpinner);
    connect(m_colorBtn, &QPushButton::clicked, this, &MainWindow::animateSpinColor);
    connect(m_geomBtn, &QPushButton::clicked, this, &MainWindow::animateGeometry);
    connect(m_groupBtn, &QPushButton::clicked, this, &MainWindow::runGroupDemo);
    connect(m_dialogBtn, &QPushButton::clicked, this, &MainWindow::showDialog);
    connect(m_noteBtn, &QPushButton::clicked, this, &MainWindow::showNotification);

    // Уведомление и диалог создаём заранее.
    m_note = new NotificationWidget(this);
    m_note->hide();
    m_dialog = new FadeDialog(this);
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    if (m_spinner && m_stage) {
        m_spinner->move((m_stage->width() - m_spinner->width()) / 2,
            (m_stage->height() - m_spinner->height()) / 2);
    }
}

QEasingCurve MainWindow::selectedEasing() const
{
    const QString name = m_easingCombo->currentText();
    if (name == "Linear")      return QEasingCurve(QEasingCurve::Linear);
    if (name == "InOutQuad")   return QEasingCurve(QEasingCurve::InOutQuad);
    if (name == "OutBounce")   return QEasingCurve(QEasingCurve::OutBounce);
    if (name == "OutElastic")  return QEasingCurve(QEasingCurve::OutElastic);
    if (name == "OutCubic")    return QEasingCurve(QEasingCurve::OutCubic);
    return QEasingCurve(QEasingCurve::Linear);
}

void MainWindow::toggleSpinner()
{
    if (m_spinner->spinning()) {
        m_spinner->stopSpin();
        m_spinner->fadeOut(250);
        log(QStringLiteral("[SPIN] остановлен + fade out"));
    }
    else {
        m_spinner->fadeIn(250);
        m_spinner->startSpin();
        log(QStringLiteral("[SPIN] запущен + fade in"));
    }
}

void MainWindow::animateSpinColor()
{
    m_colorAlt = !m_colorAlt;
    const QColor target = m_colorAlt ? QColor("#e74c3c") : QColor("#3498db");

    auto* a = new QPropertyAnimation(m_spinner, "spinColor", this);
    a->setDuration(600);
    a->setStartValue(m_spinner->spinColor());
    a->setEndValue(target);
    a->setEasingCurve(QEasingCurve::InOutQuad);
    a->start(QAbstractAnimation::DeleteWhenStopped);

    log(QStringLiteral("[COLOR] spinColor -> %1").arg(target.name()));
}

void MainWindow::animateGeometry()
{
    m_geomAlt = !m_geomAlt;

    const QRect from = m_demoBox->geometry();
    const QRect to = m_geomAlt
        ? QRect(m_stage->width() - 180, m_stage->height() - 180, 140, 140)
        : QRect(20, 20, 90, 90);

    auto* a = new QPropertyAnimation(m_demoBox, "geometry", this);
    a->setDuration(900);
    a->setStartValue(from);
    a->setEndValue(to);
    a->setEasingCurve(selectedEasing());
    a->start(QAbstractAnimation::DeleteWhenStopped);

    log(QStringLiteral("[GEOM] %1 -> %2, easing: %3")
        .arg(m_geomAlt ? "туда" : "обратно")
        .arg(m_easingCombo->currentText()));
}

void MainWindow::runGroupDemo()
{
    // sequential( parallel(pos + size), pause, parallel(обратно) )
    auto* seq = new QSequentialAnimationGroup(this);

    auto* parForward = new QParallelAnimationGroup(seq);
    auto* posFwd = new QPropertyAnimation(m_demoBox, "pos");
    posFwd->setDuration(500);
    posFwd->setStartValue(QPoint(20, 20));
    posFwd->setEndValue(QPoint(300, 120));
    posFwd->setEasingCurve(QEasingCurve::InOutQuad);

    auto* sizeFwd = new QPropertyAnimation(m_demoBox, "size");
    sizeFwd->setDuration(500);
    sizeFwd->setStartValue(QSize(90, 90));
    sizeFwd->setEndValue(QSize(140, 140));
    sizeFwd->setEasingCurve(QEasingCurve::InOutQuad);

    parForward->addAnimation(posFwd);
    parForward->addAnimation(sizeFwd);

    auto* pause = new QPauseAnimation(400);

    auto* parBack = new QParallelAnimationGroup(seq);
    auto* posBack = new QPropertyAnimation(m_demoBox, "pos");
    posBack->setDuration(500);
    posBack->setStartValue(QPoint(300, 120));
    posBack->setEndValue(QPoint(20, 20));

    auto* sizeBack = new QPropertyAnimation(m_demoBox, "size");
    sizeBack->setDuration(500);
    sizeBack->setStartValue(QSize(140, 140));
    sizeBack->setEndValue(QSize(90, 90));

    parBack->addAnimation(posBack);
    parBack->addAnimation(sizeBack);

    seq->addAnimation(parForward);
    seq->addAnimation(pause);
    seq->addAnimation(parBack);

    connect(seq, &QSequentialAnimationGroup::finished, seq, &QObject::deleteLater);
    seq->start();

    log(QStringLiteral("[GROUP] parallel(pos+size) -> pause 400 -> parallel(обратно)"));
}

void MainWindow::showDialog()
{
    m_dialog->showAnimated();
    log(QStringLiteral("[DIALOG] показан (windowOpacity 0->1)"));
}

void MainWindow::showNotification()
{
    m_note->showAnimated(QStringLiteral("Сохранено: 3 задачи\nСинхронизация завершена."));
    log(QStringLiteral("[NOTIFY] slide -> pause -> fade"));
}

void MainWindow::log(const QString& line)
{
    m_log->appendPlainText(line);
    qDebug().noquote() << line;
}