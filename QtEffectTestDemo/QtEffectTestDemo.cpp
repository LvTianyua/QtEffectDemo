#include "QtEffectTestDemo.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QScreen>
#include <QApplication>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QVariantAnimation>
#include <QParallelAnimationGroup>
#include <QEasingCurve>
#include <QtMath>

QtEffectTestDemo::QtEffectTestDemo(QWidget* parent)
	: QMainWindow(parent)
	, m_btnMinimize(nullptr)
	, m_opacityEffect(nullptr)
	, m_animGroup(nullptr)
{
	setupUi();
}

QtEffectTestDemo::~QtEffectTestDemo()
{
}

void QtEffectTestDemo::setupUi()
{
	setWindowTitle("Genie Effect Demo");
	resize(1240, 840);

	QWidget* central = new QWidget(this);
	setCentralWidget(central);

	QVBoxLayout* layout = new QVBoxLayout(central);
	layout->setAlignment(Qt::AlignCenter);

	m_btnMinimize = new QPushButton(u8"缩小到托盘", central);
	m_btnMinimize->setFixedSize(160, 48);
	m_btnMinimize->setStyleSheet(
		"QPushButton {"
		"  background: #1d6fa4;"
		"  color: white;"
		"  border-radius: 24px;"
		"  font-size: 14px;"
		"}"
		"QPushButton:hover  { background: #2589c4; }"
		"QPushButton:pressed { background: #155580; }"
	);
	layout->addWidget(m_btnMinimize);

	m_opacityEffect = new QGraphicsOpacityEffect(central);
	m_opacityEffect->setOpacity(1.0);
	central->setGraphicsEffect(m_opacityEffect);

	connect(m_btnMinimize, &QPushButton::clicked, this, &QtEffectTestDemo::onMinimizeClicked);
}

void QtEffectTestDemo::onMinimizeClicked()
{
	m_originalGeometry = geometry();
	m_btnMinimize->setEnabled(false);
	playGenieEffect();
}

void QtEffectTestDemo::playGenieEffect()
{
	QScreen* screen     = QApplication::primaryScreen();
	QRect    screenRect = screen->availableGeometry();

	// 起点：窗口中心
	QPointF p0(m_originalGeometry.center());
	// 终点：托盘区域落点
	QPointF p2(screenRect.right() - 404, screenRect.bottom() - 4);
	// 控制点：向右凸出（x 取两点最右侧再往右偏，y 取中间高度）
	QPointF p1(qMax(p0.x(), p2.x()) + 200, (p0.y() + p2.y()) / 2.0);

	QSize startSize = m_originalGeometry.size();

	if (m_animGroup)
	{
		m_animGroup->stop();
		delete m_animGroup;
	}
	m_animGroup = new QParallelAnimationGroup(this);

	// 1. 贝塞尔轨迹动画：用 t∈[0,1] 驱动，valueChanged 里计算二次贝塞尔位置和尺寸
	QVariantAnimation* pathAnim = new QVariantAnimation(m_animGroup);
	pathAnim->setStartValue(0.0);
	pathAnim->setEndValue(1.0);
	pathAnim->setDuration(650);
	pathAnim->setEasingCurve(QEasingCurve::InCubic); // 先慢后快

	connect(pathAnim, &QVariantAnimation::valueChanged, [=](const QVariant& val)
	{
		double t = val.toDouble();
		double u = 1.0 - t;

		// 二次贝塞尔：B(t) = u²·P0 + 2·u·t·P1 + t²·P2
		double cx = u * u * p0.x() + 2 * u * t * p1.x() + t * t * p2.x();
		double cy = u * u * p0.y() + 2 * u * t * p1.y() + t * t * p2.y();

		// t^(1/4) 曲线：前段收缩极猛，t=0.1 时尺寸已缩掉一半以上
		const int kEndSize = 16;
		double shrink = 1.0 - qSqrt(qSqrt(t));
		int w = qMax(qRound(startSize.width()  * shrink + kEndSize * (1.0 - shrink)), kEndSize);
		int h = qMax(qRound(startSize.height() * shrink + kEndSize * (1.0 - shrink)), kEndSize);

		// cx/cy 是窗口中心，转换为左上角坐标
		setGeometry(qRound(cx - w / 2.0), qRound(cy - h / 2.0), w, h);
	});

	m_animGroup->addAnimation(pathAnim);

	// 2. 透明度动画：淡出
	QPropertyAnimation* opacityAnim = new QPropertyAnimation(m_opacityEffect, "opacity", m_animGroup);
	opacityAnim->setDuration(550);
	opacityAnim->setStartValue(1.0);
	opacityAnim->setEndValue(0.0);
	opacityAnim->setEasingCurve(QEasingCurve::InQuad);
	m_animGroup->addAnimation(opacityAnim);

	connect(m_animGroup, &QParallelAnimationGroup::finished,
		this, &QtEffectTestDemo::onAnimationFinished);

	m_animGroup->start();
}

void QtEffectTestDemo::onAnimationFinished()
{
	hide();
	setGeometry(m_originalGeometry);
	m_opacityEffect->setOpacity(1.0);
	m_btnMinimize->setEnabled(true);
}