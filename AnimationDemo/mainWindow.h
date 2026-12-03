#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>

class QComboBox;
class QFrame;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QVBoxLayout;
class QHBoxLayout;
class SpinnerWidget;
class NotificationWidget;
class FadeDialog;

class MainWindow : public QWidget
{
    Q_OBJECT // слоты панели управления

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    void resizeEvent(QResizeEvent* event) override; // центрируем спиннер на сцене

private slots:
    void toggleSpinner();    // старт/стоп вращения + fade in/out
    void animateSpinColor(); // анимация кастомного свойства spinColor
    void animateGeometry();  // geometry демо-бокса с выбранной кривой
    void runGroupDemo();     // sequential(parallel(pos+size), pause, parallel(обратно))
    void showDialog();       // FadeDialog: windowOpacity
    void showNotification(); // NotificationWidget: slide -> pause -> fade

private:
    void setupUi();
    void log(const QString& line);
    QEasingCurve selectedEasing() const;

    QFrame* m_stage;
    QWidget* m_demoBox;
    SpinnerWidget* m_spinner;
    NotificationWidget* m_note;
    FadeDialog* m_dialog;

    QComboBox* m_easingCombo;
    QLineEdit* m_probeEdit;
    QPlainTextEdit* m_log;
    QLabel* m_status;

    QPushButton* m_spinBtn;
    QPushButton* m_colorBtn;
    QPushButton* m_geomBtn;
    QPushButton* m_groupBtn;
    QPushButton* m_dialogBtn;
    QPushButton* m_noteBtn;

    QVBoxLayout* m_rootLayout;
    QHBoxLayout* m_ctrlRow1;
    QHBoxLayout* m_ctrlRow2;

    bool m_geomAlt = false; // переключение пресетов геометрии
    bool m_colorAlt = false; // переключение целевого цвета спиннера
};

#endif 