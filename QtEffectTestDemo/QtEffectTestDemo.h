#pragma once

#include <QtWidgets/QMainWindow>
#include <QParallelAnimationGroup>

class QPushButton;
class QGraphicsOpacityEffect;

class QtEffectTestDemo : public QMainWindow
{
    Q_OBJECT

public:
    QtEffectTestDemo(QWidget *parent = nullptr);
    ~QtEffectTestDemo();

private slots:
    void onMinimizeClicked();
    void onAnimationFinished();

private:
    void setupUi();
    void playGenieEffect();

    QPushButton*             m_btnMinimize;
    QGraphicsOpacityEffect*  m_opacityEffect;
    QParallelAnimationGroup* m_animGroup;
    QRect                    m_originalGeometry;
};

