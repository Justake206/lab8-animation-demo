#ifndef OVERLAYS_H
#define OVERLAYS_H

#include <QDialog>
#include <QWidget>

class QLabel;
class QGraphicsOpacityEffect;
class QSequentialAnimationGroup;

// Всплывающее уведомление-оверлей: выезд сбоку (geometry) -> пауза ->
// fade (opacity эффекта) -> hide. Собственных сигналов/свойств нет,
// поэтому Q_OBJECT не нужен (граница из ЛР4/ЛР5): только методы и лямбды.
class NotificationWidget : public QWidget
{
public:
    explicit NotificationWidget(QWidget* parent = nullptr);
    void showAnimated(const QString& text, int slideMs = 400, int holdMs = 1500, int fadeMs = 350);

protected:
    void paintEvent(QPaintEvent* event) override; // скруглённая плашка

private:
    QLabel* m_label = nullptr;
    QGraphicsOpacityEffect* m_opacity = nullptr;
    QSequentialAnimationGroup* m_group = nullptr; // slide -> pause -> fade
};

// Диалог с плавным появлением/исчезновением через windowOpacity
// (стандартное свойство QWidget, работает ТОЛЬКО у окон верхнего уровня).
class FadeDialog : public QDialog
{
public:
    explicit FadeDialog(QWidget* parent = nullptr);
    void showAnimated();
    void fadeOutAndClose();
};

#endif 