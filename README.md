# Лабораторная работа №8. Анимированный индикатор загрузки (QPropertyAnimation)

**Дисциплина:** Основы кроссплатформенного программирования  
**Тема:** QPropertyAnimation, Q_PROPERTY, QEasingCurve, группы анимаций, кастомный спиннер  
**Вариант:** AnimationDemo — спиннер, анимации геометрии/цвета, fade-диалог, уведомление

**Выполнил:** Красненькин Р. А.  
**Группа:** ПИЖ-б-о-24-1  
**Направление:** 09.03.04 «Программная инженерия»

**Год:** 2026

---

## Цель работы

Освоить механизм анимации свойств в Qt через `QPropertyAnimation`: научиться анимировать свойства виджетов (размер, положение, прозрачность, цвет), использовать `QEasingCurve` для плавности, объединять анимации в группы (`QParallelAnimationGroup`, `QSequentialAnimationGroup`) и создавать кастомный виджет-индикатор загрузки (спиннер). Понять, как анимации связаны с системой свойств Qt (`Q_PROPERTY`) и почему они не блокируют GUI-поток.

---

## Постановка задачи

Разработать GUI-приложение `AnimationDemo`, демонстрирующее:

- кастомный спиннер `SpinnerWidget` с пользовательскими свойствами `angle` и `spinColor` (`Q_PROPERTY` + `Q_OBJECT`);
- бесконечное вращение через `QPropertyAnimation` (0→360, `Linear`, `loopCount(-1)`);
- анимацию цвета (`spinColor`) с `QEasingCurve::InOutQuad`;
- анимацию `geometry` демо-бокса с разными кривыми (`Linear`, `InOutQuad`, `OutBounce`, `OutElastic`, `OutCubic`);
- группы анимаций: `QSequentialAnimationGroup` из `QParallelAnimationGroup` (pos + size), `QPauseAnimation`, снова `parallel` обратно;
- fade-диалог через `windowOpacity` (свойство окна верхнего уровня);
- всплывающее уведомление: `geometry` (slide) → `QPauseAnimation` (hold) → `opacity` (fade) → `hide`;
- fade in/out спиннера через `QGraphicsOpacityEffect` (у дочерних виджетов `windowOpacity` не работает);
- поле-пробу, доказывающее отзывчивость GUI во время анимаций;
- логирование через `qDebug()`: `[CREATE]`, `[SPIN]`, `[COLOR]`, `[GEOM]`, `[GROUP]`, `[DIALOG]`, `[NOTIFY]`.

---

## Теоретическое обоснование

**1. Каркас анимаций: QAbstractAnimation и QPropertyAnimation.** Все анимации Qt — наследники `QAbstractAnimation`: машина состояний (`Stopped` / `Paused` / `Running`) с `duration()`, `loopCount()` (`-1` = бесконечно), `start()` / `stop()` / `pause()` и сигналом `finished()`. `QPropertyAnimation` — специализация: интерполирует значение **именованного свойства** объекта от `startValue` до `endValue` и на каждом тике вызывает сеттер. Интерполяция работает для любых типов, которые `QVariant` умеет смешивать: `int`, `double`, `QRect`, `QPoint`, `QSize`, `QColor` — поэтому одним механизмом анимируются и геометрия, и цвет, и прозрачность.

**2. Q_PROPERTY и метаобъектная система.** `QPropertyAnimation(target, "имя")` ищет свойство через метаобъект: `target->metaObject()->property(...)`. Свойство существует для метаобъекта только если объявлено макросом `Q_PROPERTY` (стандартные свойства виджетов объявлены так в самом Qt), а макросы обрабатывает moc — отсюда жёсткая связка: `Q_OBJECT` + `Q_PROPERTY`. Требования к анимируемому свойству: наличие `READ` и `WRITE` (анимация пишет значение на каждом тике); `NOTIFY` опционален. Если имени свойства нет в метаобъекте (опечатка, забытый `Q_PROPERTY` или `Q_OBJECT`), `QPropertyAnimation` в рантайме напишет предупреждение «QPropertyAnimation: You're trying to animate a non-existing property» и **молча** не будет делать ничего — это **рантайм-симптом**, а не ошибка сборки. Ключевая деталь кастомного свойства: сеттер **обязан** вызывать `update()`, иначе значение меняется, а виджет не перерисовывается — спиннер «вращается в невидимом состоянии». Рисование по-прежнему живёт в `paintEvent()` (связка с ЛР6): анимация меняет данные (`m_angle`), `paintEvent()` воспроизводит картину.

**3. Стандартные свойства и прозрачность.** У `QWidget` есть готовые к анимации свойства: `geometry`, `pos`, `size`, `minimumSize`, `maximumSize`, `windowOpacity`. Важная тонкость: `windowOpacity` работает **только для окон верхнего уровня** (`QDialog`, `QWindow`, топ-левел `QWidget`). Для дочернего виджета (спиннер внутри окна, уведомление-оверлей) прозрачность делается через `QGraphicsOpacityEffect`:



Структура проекта
AnimationDemo/
├── .gitignore
├── README.md
├── AnimationDemo.sln
├── AnimationDemo.vcxproj (+ .filters)
├── main.cpp
├── mainwindow.h / .cpp        ← MainWindow (Q_OBJECT): панель управления, слоты
├── spinner.h / .cpp           ← SpinnerWidget (Q_OBJECT + Q_PROPERTY): angle, spinColor
├── overlays.h / .cpp          ← NotificationWidget, FadeDialog (без Q_OBJECT)
└── screenshots/
    ├── 01-window.png

Элементы интерфейса
Элемент	Назначение	Лог
Сцена (QFrame)	фон для демо-бокса и спиннера	—
Демо-бокс (QWidget)	объект анимаций geometry/pos/size	[GEOM], [GROUP]
Спиннер (SpinnerWidget)	вращение + fade in/out	[SPIN], [CREATE]
Combo «Easing»	выбор кривой для geometry	—
«Спиннер старт/стоп»	запуск/остановка вращения + fade	[SPIN]
«Цвет спиннера»	анимация spinColor (синий↔красный)	[COLOR]
«Геометрия бокса»	geometry туда/обратно с выбранной кривой	[GEOM]
«Группа демо»	sequential(parallel, pause, parallel)	[GROUP]
«Fade-диалог»	windowOpacity 0→1, затем fade out	[DIALOG]
«Уведомление»	slide → pause → fade → hide	[NOTIFY]
Поле-проба	проверка отзывчивости GUI	—
Лог + статус	экранный журнал	—
Пример работы программы

Скриншот 1. Главное окно
![Главное окно](screenshots/01-window.png)

Вывод
В ходе лабораторной работы освоен механизм анимации свойств Qt. Реализован кастомный SpinnerWidget с пользовательскими свойствами angle и spinColor (Q_PROPERTY + Q_OBJECT), сеттеры которых вызывают update(); бесконечное вращение — QPropertyAnimation (0→360, Linear, loopCount(-1)). Продемонстрированы анимации стандартных свойств (geometry, pos, size) и кастомного (spinColor), разные QEasingCurve (Linear, InOutQuad, OutBounce, OutElastic, OutCubic), группы QParallelAnimationGroup и QSequentialAnimationGroup с QPauseAnimation. Реализованы fade-диалог через windowOpacity (верхний уровень) и уведомление с цепочкой slide→pause→fade через QGraphicsOpacityEffect (дочерний виджет). Показано, что анимации не блокируют GUI-поток: поле-проба принимает ввод во время вращения спиннера и групповых анимаций (работа через QUnifiedTimer в цикле событий, а не блокирующий while/sleep). Логи [CREATE], [SPIN], [COLOR], [GEOM], [GROUP], [DIALOG], [NOTIFY] подтверждают работу механизма.

## Контрольные вопросы

### 1. Как анимировать стандартное свойство виджета, например положение?
Создать QPropertyAnimation с указанием объекта и имени стандартного свойства строкой, задать startValue/endValue, duration, easingCurve, вызвать start(). Для перемещения: auto *a = new QPropertyAnimation(m_demoBox, "pos", this); a->setDuration(500); a->setStartValue(QPoint(20, 20)); a->setEndValue(QPoint(300, 120)); a->setEasingCurve(QEasingCurve::InOutQuad); a->start(QAbstractAnimation::DeleteWhenStopped). Стандартные свойства QWidget (geometry, pos, size, minimumSize, maximumSize, windowOpacity) уже объявлены через Q_PROPERTY в самом Qt, поэтому анимация находит их без дополнительного кода.

### 2. Как анимировать собственное свойство, например угол спиннера?
Объявить его макросом Q_PROPERTY внутри класса с Q_OBJECT, обеспечить READ (геттер) и WRITE (сеттер), причём сеттер обязан звать update(). В нашем коде класс SpinnerWidget: Q_OBJECT, Q_PROPERTY(int angle READ angle WRITE setAngle). Анимация: auto *anim = new QPropertyAnimation(this, "angle", this); anim->setStartValue(0); anim->setEndValue(360); anim->setDuration(1200); anim->setLoopCount(-1); anim->setEasingCurve(QEasingCurve::Linear); anim->start(). Анимация на каждом тике вызывает setAngle(int), который меняет m_angle и планирует перерисовку через update().

### 3. Зачем для анимации свойства нужен Q_OBJECT и можно ли без него?
QPropertyAnimation ищет свойство через метаобъект: target->metaObject()->property("имя"). Метаобъект генерирует moc только для классов с Q_OBJECT. Q_PROPERTY без Q_OBJECT не регистрируется в метаобъекте. Без Q_OBJECT анимация в рантайме напишет «QPropertyAnimation: You're trying to animate a non-existing property» и молча ничего не сделает. То есть без Q_OBJECT анимировать кастомное свойство нельзя. Для стандартных свойств (geometry, pos) Q_OBJECT уже есть у QWidget, поэтому их можно анимировать у любого виджета.

### 4. Как сделать вращение равномерным и бесконечным?
Два параметра: setEasingCurve(QEasingCurve::Linear) — равномерно (без разгона/торможения); setLoopCount(-1) — бесконечно. Плюс setStartValue(0), setEndValue(360), setDuration(1200), start(). В нашем коде — в конструкторе SpinnerWidget.

### 5. Как плавно показать/скрыть дочерний виджет, не окно?
Через QGraphicsOpacityEffect и анимацию его свойства "opacity" (0.0…1.0): auto *fx = new QGraphicsOpacityEffect(widget); widget->setGraphicsEffect(fx); fx->setOpacity(0.0); auto *a = new QPropertyAnimation(fx, "opacity", widget); a->setDuration(300); a->setStartValue(0.0); a->setEndValue(1.0); a->setEasingCurve(QEasingCurve::OutQuad); a->start(QAbstractAnimation::DeleteWhenStopped). windowOpacity здесь не работает — он только у окон верхнего уровня. В нашем коде так сделаны SpinnerWidget::fadeIn/fadeOut и NotificationWidget.

### 6. Как плавно показать и закрыть диалог?
У QDialog (окно верхнего уровня) работает windowOpacity: при показе setWindowOpacity(0.0); show(); → анимация "windowOpacity" 0→1; при закрытии анимация "windowOpacity" текущий→0; по finished — hide(); setWindowOpacity(1.0); (вернуть к следующему показу). В нашем коде — FadeDialog::showAnimated() и fadeOutAndClose().

### 7. Как сделать выезд уведомления из-за края экрана?
Анимировать geometry (или pos) от позиции за правой границей родителя к целевой: const QRect target(parentWidget()->width() - width() - 12, 12, width(), h); const QRect offscreen(parentWidget()->width(), 12, width(), h); setGeometry(offscreen); auto *slide = new QPropertyAnimation(this, "geometry"); slide->setStartValue(offscreen); slide->setEndValue(target); slide->setEasingCurve(QEasingCurve::OutCubic). OutCubic даёт ощущение «выскочило и мягко остановилось». В нашем коде — NotificationWidget::showAnimated().

### 8. Как собрать цепочку «выезд → пауза → исчезновение»?
QSequentialAnimationGroup + QPauseAnimation: auto *seq = new QSequentialAnimationGroup(this); seq->addAnimation(slide); seq->addAnimation(new QPauseAnimation(holdMs)); seq->addAnimation(fade); connect(seq, &QSequentialAnimationGroup::finished, this, [this]{ hide(); }); seq->start(). По finished группы виджет скрывается. Перед повторной сборкой — seq->clear() (группа владеет детьми). В нашем коде — NotificationWidget.

### 9. Как запустить две анимации одновременно?
QParallelAnimationGroup — дети идут параллельно: auto *par = new QParallelAnimationGroup(this); par->addAnimation(posAnim); par->addAnimation(sizeAnim); par->start(). Обе анимации стартуют одновременно и завершаются, когда закончится самая длинная. В нашем коде — runGroupDemo() (параллель pos+size, затем pause, затем параллель обратно).

### 10. Как задать движение с отскоком или «пружиной»?
Через QEasingCurve: QEasingCurve::OutBounce — «падение с отскоком» в конце; QEasingCurve::OutElastic — упругое перерегулирование («пружина»); QEasingCurve::OutBack — лёгкий «перелёт» с возвратом. Пример: a->setEasingCurve(QEasingCurve::OutBounce). Кривая влияет на форму интерполяции, не на длительность. В нашем коде выбор curves — в Combo «Easing» и selectedEasing().

### 11. Как убедиться, что анимация не блокирует интерфейс?
Запустить длинную/бесконечную анимацию (спиннер + группу) и взаимодействовать с GUI: печатать в поле-пробу, перетаскивать окно, нажимать кнопки. Если всё отзывается без задержек — анимация идёт через цикл событий (QUnifiedTimer), а не блокирует поток. Контраст-антипаттерн — for (a = 0; a <= 360; ++a) { spin->setAngle(a); QThread::msleep(16); } — замораживает интерфейс.

### 12. Как сделать, чтобы geometry виджета действительно анимировался, а не подавлялся?
Причины, по которым geometry «не анимируется»: layout управляет виджетом и перезаписывает геометрию на каждом relayout — анимация подавляется (решение: анимировать виджет вне layout, как наш m_demoBox внутри QFrame без layout, или анимировать pos/size у виджета, который не в layout); setFixedSize/setFixedGeometry — фиксирует размеры, geometry не меняется; нет Q_OBJECT у кастомного виджета (для стандартных свойств QWidget он уже есть); переопределён resizeEvent и вручную ставит геометрию — перезаписывает анимацию (в нашем коде resizeEvent двигает только спиннер, а m_demoBox не трогает); setMinimumSize/setMaximumSize слишком узкие — не дают геометрии меняться. Проверка: логи [GEOM] + визуально. Если [GEOM] есть, а бокс не двигается — его перезаписывает layout/resizeEvent/фикс-размер.

### 13. Как не затопить лог покадровыми сообщениями?
Не логировать в «горячем пути»: paintEvent(), сеттеры анимируемых свойств (setAngle, setSpinColor), mouseMoveEvent. Эти методы вызываются каждый кадр (~60 Гц). Логировать — в слотах панели: toggleSpinner, animateGeometry, runGroupDemo, showDialog, showNotification (события по клику, а не по кадру). В нашем коде в paintEvent и setAngle нет qDebug — сознательно.

### 14. Как отличить «анимация не работает» (рантайм) от сборочной ошибки?
Сборочная — компилятор/линкер: программа не запускается. Симптомы: 'X' was not declared, undefined reference, multiple definition, too many include files. Чинится в коде/проекте. Рантайм — программа запустилась, но анимация «не работает». Симптомы: qDebug-предупреждение QPropertyAnimation: You're trying to animate a non-existing property; логи [SPIN]/[GEOM] есть, а визуально ничего не меняется. Частые причины: забыт Q_PROPERTY/Q_OBJECT, нет update() в сеттере, windowOpacity у дочернего виджета, геометрию перезаписывает layout/resizeEvent. Диагностика — по логам и предупреждениям.
