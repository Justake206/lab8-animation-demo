#ifndef SPINNER_H
#define SPINNER_H

#include <QColor>
#include <QWidget>

class QPropertyAnimation;
class QGraphicsOpacityEffect;

// Спиннер: вращение через пользовательское свойство angle.
// Q_OBJECT обязателен: Q_PROPERTY регистрирует МОС; без макроса
// QPropertyAnimation не найдёт "angle" и молча не будет работать
// (рантайм-предупреждение, а не ошибка сборки).
class SpinnerWidget : public QWidget
{
    Q_OBJECT
        Q_PROPERTY(int angle READ angle WRITE setAngle)
        Q_PROPERTY(QColor spinColor READ spinColor WRITE setSpinColor)

public:
    explicit SpinnerWidget(QWidget* parent = nullptr);

    int angle() const { return m_angle; }
    void setAngle(int a); // сеттер ОБЯЗАН звать update()

    QColor spinColor() const { return m_spinColor; }
    void setSpinColor(const QColor& c);

    void startSpin();
    void stopSpin();
    bool spinning() const;

    void fadeIn(int ms = 300);  // прозрачность дочернего виджета:
    void fadeOut(int ms = 300); // QGraphicsOpacityEffect, не windowOpacity

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    int m_angle = 0;
    QColor m_spinColor = QColor("#3498db");
    QPropertyAnimation* m_spinAnim = nullptr;   // angle 0..360, бесконечно
    QGraphicsOpacityEffect* m_opacity = nullptr; // fade in/out
};

#endif 