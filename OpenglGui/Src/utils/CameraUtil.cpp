#include "CameraUtil.h"

CameraUtil::CameraUtil(QWidget *widget)
    : m_widget(widget),
      m_yaw(-89.5),
      m_pitch(0.0),
      m_moveSpeed(1.8),
      m_sensitivity(0.01),
      m_fov(45.0),
      m_lastFrame(0.0),
      m_deltaTime(0.0),
      m_cameraPos(0.0, 0.0, 3.0),
      m_cameraUp(0.0, 1.0, 0.0),
      m_timerId(0),
      m_isMouseMoveDisabled(false),
      m_isPitchConstrained(true)
{
    calculateCameraDirection();
    m_keyMap[FORWARD] = Qt::Key_W;
    m_keyMap[BACKWARD] = Qt::Key_S;
    m_keyMap[LEFT] = Qt::Key_A;
    m_keyMap[RIGHT] = Qt::Key_D;
    m_keyMap[DISABLE] = Qt::Key_Q;
    m_keyMap[ENABLE] = Qt::Key_E;
    m_keyMap[RESET] = Qt::Key_C;
    m_keyMap[SEE] = Qt::Key_P;
}

void CameraUtil::init()
{
    m_widget->activateWindow();
    m_widget->setFocus();
}

void CameraUtil::reset()
{
    // 重置成员变量为初始值
    m_yaw = -89.5;
    m_pitch = 0.0;
    // m_cameraDirection = QVector3D(cos(-90) * cos(0), sin(0), sin(-90) * cos(0));
    // m_cameraDirection = QVector3D(0 * 1, 0, -1 * 1);

    m_moveSpeed = 1.8;
    m_sensitivity = 0.01;
    m_fov = 45.0;
    // m_lastFrame = 0.0;
    // m_deltaTime = 0.0;
    m_cameraPos = QVector3D(0.0, 0.0, 3.0);
    m_cameraUp = QVector3D(0.0, 1.0, 0.0);
    m_widget->killTimer(m_timerId);
    m_timerId = 0;
    m_isMouseMoveDisabled = false;
    m_isPitchConstrained = true;
    // m_lastMousePos = m_widget->geometry().center();

    calculateCameraDirection();
    printParameters();
    // calculateViewMatrix();
    m_widget->update();
}
void CameraUtil::See_origin()
{
    // 设置相机位置到 (10, 10, 10)
    m_cameraPos = QVector3D(8, 8, 8);

    // 计算从当前位置看向原点 (0, 0, 0) 的方向向量
    QVector3D target = QVector3D(0.0, 0.0, 0.0);
    m_cameraDirection = (target - m_cameraPos).normalized();

    // 更新 yaw 和 pitch 以匹配新的方向向量
    // 注意：这里我们假设你想要保持 up 向量为 (0, 1, 0)，因此我们只根据 xz 平面的角度来计算 yaw，
    // 而 pitch 将是新方向向量与水平面之间的角度。
    // if (qFuzzyCompare(m_cameraDirection.x(), 0.0f) && qFuzzyCompare(m_cameraDirection.z(), 0.0f))
    // {
    //     m_yaw = m_pitch > 0 ? 90.0 : -90.0; // 当 lookAt y 轴时
    // }
    // else
    // {
    //     m_yaw = qRadiansToDegrees(qAtan2(m_cameraDirection.z(), m_cameraDirection.x())) - 90.0;
    // }
    // m_pitch = qRadiansToDegrees(qAsin(m_cameraDirection.y()));

    // // 确保 pitch 在约束范围内
    // if (m_isPitchConstrained)
    // {
    //     if (m_pitch > 89.0f)
    //         m_pitch = 89.0f;
    //     else if (m_pitch < -89.0f)
    //         m_pitch = -89.0f;
    // }

    // 更新视图矩阵
    calculateViewMatrix();

    // 打印参数以便调试
    // printParameters();

    // 强制刷新 widget 以应用更改
    m_widget->update();
}
void CameraUtil::printParameters()
{
    qDebug() << "Camera Parameters:";
    qDebug() << "Yaw:" << m_yaw;
    qDebug() << "Pitch:" << m_pitch;
    qDebug() << "Field of View (FOV):" << m_fov;
    qDebug() << "Camera Position:" << m_cameraPos;
    qDebug() << "Camera Up Vector:" << m_cameraUp;

    // 如果需要打印其他成员变量，可以继续添加类似的调试信息
}
void CameraUtil::handle(QEvent *event)
{
    bool debuginfo = true;
    switch (event->type())
    {
    // 鼠标移动
    case QEvent::MouseMove:
    {
        auto mouseEvent = static_cast<QMouseEvent *>(event);
        handleMouseMoveEvent(mouseEvent);
        break;
    }
    // 定时器
    case QEvent::Timer:
    {
        auto timerEvent = static_cast<QTimerEvent *>(event);
        handleTimerEvent(timerEvent);
        break;
    }
    // 滚轮
    case QEvent::Wheel:
    {
        auto wheelEvent = static_cast<QWheelEvent *>(event);
        handleWheelEvent(wheelEvent);
        break;
    }
    // 按键按下
    case QEvent::KeyPress:
    {
        auto keyPressEvent = static_cast<QKeyEvent *>(event);
        m_pressedKeys.insert(keyPressEvent->key());
        // 启动定时器
        if (!keyPressEvent->isAutoRepeat() && m_timerId == 0)
        {
            m_timerId = m_widget->startTimer(1);
        }
        // printParameters();
        break;
    }
    // 按键松开
    case QEvent::KeyRelease:
    {
        auto keyReleaseEvent = static_cast<QKeyEvent *>(event);
        m_pressedKeys.remove(keyReleaseEvent->key());
        // 当没有按键按下且定时器正在运行，才关闭定时器
        if (!keyReleaseEvent->isAutoRepeat() && m_timerId != 0 && m_pressedKeys.empty())
        {
            m_widget->killTimer(m_timerId);
            m_timerId = 0;
        }
        break;
    }
    // 刷新
    case QEvent::Paint:
    {
        // 这里有个问题,glfw的似乎是一直在刷新的,而openglwidget仅在需要重新绘制时才刷新,
        //  帧时间
        float curTime = QTime::currentTime().msecsSinceStartOfDay() / 1000.0;
        m_deltaTime = curTime - m_lastFrame;
        m_lastFrame = curTime;
        break;
    }
    // 刷新
    case QEvent::FocusIn:
    {
        m_lastMousePos = m_widget->geometry().center();
        QCursor::setPos(m_widget->mapToGlobal(m_lastMousePos)); // 鼠标在中间
        // m_widget->setCursor(Qt::BlankCursor);                   // 鼠标不可见
        m_widget->setMouseTracking(true);
        break;
    }
    default:
    {
        debuginfo = false;
    }
    }
}

//************************************** get set ****************************************************

void CameraUtil::setKeyMap(CameraUtil::CameraMovement key, Qt::Key value)
{
    m_keyMap[key] = value;
}

float CameraUtil::getMoveSpeed() const
{
    return m_moveSpeed;
}

void CameraUtil::setMoveSpeed(float value)
{
    m_moveSpeed = value;
}

float CameraUtil::getSensitivity() const
{
    return m_sensitivity;
}

void CameraUtil::setSensitivity(float value)
{
    m_sensitivity = value;
}

float CameraUtil::getYaw() const
{
    return m_yaw;
}

void CameraUtil::setYaw(float value)
{
    m_yaw = value;
    calculateCameraDirection();
}

float CameraUtil::getPitch() const
{
    return m_pitch;
}

void CameraUtil::setPitch(float value)
{
    m_pitch = value;
    calculateCameraDirection();
}

void CameraUtil::setPitchConstrained(bool flag)
{
    m_isPitchConstrained = flag;
}

float CameraUtil::getFov() const
{
    return m_fov;
}

void CameraUtil::setFov(float value)
{
    m_fov = value;
}

QVector3D CameraUtil::getCameraPos() const
{
    return m_cameraPos;
}

void CameraUtil::setCameraPos(const QVector3D &value)
{
    m_cameraPos = value;
}

QVector3D CameraUtil::getCameraUp() const
{
    return m_cameraUp;
}

void CameraUtil::setCameraUp(const QVector3D &value)
{
    m_cameraUp = value;
}

QVector3D CameraUtil::getCameraDirection() const
{
    return m_cameraDirection;
}

QMatrix4x4 CameraUtil::getViewMatrix()
{
    calculateViewMatrix();
    return m_view;
}

//***************************************** handle event *********************************************

void CameraUtil::handleMouseMoveEvent(QMouseEvent *event)
{
    float offsetX = event->x() - m_lastMousePos.x();
    float offsetY = m_lastMousePos.y() - event->y(); // 注意坐标方向
    offsetX *= m_sensitivity;
    offsetY *= m_sensitivity;
    // 更新lastpos
    m_lastMousePos = event->pos();
    // 如果禁用鼠标移动
    if (m_isMouseMoveDisabled)
        return;
    // 更新欧拉角
    m_yaw += offsetX;
    m_pitch += offsetY;
    // qDebug() << "1 m_yaw = " << m_yaw << ", m_pitch = " << m_pitch;
    // qDebug() << "1 offsetX = " << offsetX << ", offsetY = " << offsetY;

    if (m_isPitchConstrained)
    {
        // 89° ≈ 1.55
        if (m_pitch > 1.55)
        {
            m_pitch = 1.55;
        }
        else if (m_pitch < -1.55)
        {
            m_pitch = -1.55;
        }
    }
    // qDebug() << "2 m_yaw = " << m_yaw << ", m_pitch = " << m_pitch;

    calculateCameraDirection();

    m_widget->update();
}

void CameraUtil::handleWheelEvent(QWheelEvent *event)
{
    m_fov += event->angleDelta().y() / 360.0;
    if (m_fov > 45.0)
    {
        m_fov = 45.0;
    }
    else if (m_fov < 1.0)
    {
        m_fov = 1.0;
    }
    m_widget->update();
}

void CameraUtil::handleTimerEvent(QTimerEvent *event)
{
    // 是否是同一个 timer
    if (event->timerId() != m_timerId)
    {
        return;
    }
    float speed = m_deltaTime * m_moveSpeed;
    if (m_pressedKeys.contains(m_keyMap[FORWARD]))
    {
        m_cameraPos += speed * m_cameraDirection;
    }
    if (m_pressedKeys.contains(m_keyMap[BACKWARD]))
    {
        m_cameraPos -= speed * m_cameraDirection;
    }
    if (m_pressedKeys.contains(m_keyMap[LEFT]))
    {
        auto cameraRight = QVector3D::crossProduct(m_cameraDirection, m_cameraUp);
        cameraRight.normalize();
        m_cameraPos -= speed * cameraRight;
    }
    if (m_pressedKeys.contains(m_keyMap[RIGHT]))
    {
        auto cameraRight = QVector3D::crossProduct(m_cameraDirection, m_cameraUp);
        cameraRight.normalize();
        m_cameraPos += speed * cameraRight;
    }
    // 禁用鼠标监控
    if (m_pressedKeys.contains(m_keyMap[DISABLE]))
    {
        m_isMouseMoveDisabled = true;
        m_widget->setCursor(Qt::ArrowCursor);
    }
    // 启用鼠标监控
    if (m_pressedKeys.contains(m_keyMap[ENABLE]))
    {
        m_isMouseMoveDisabled = false;
        m_widget->setCursor(Qt::BlankCursor); // 鼠标不可见
    }
    // 重置摄像机
    if (m_pressedKeys.contains(m_keyMap[RESET]))
    {
        qDebug() << "Camera reset";
        this->reset();
    }
    if (m_pressedKeys.contains(m_keyMap[SEE]))
    {
        // qDebug() << "Camera See_origin";
        this->See_origin();
    }

    m_widget->update();
}

//**************************************** calculate method ********************************************
/*!
 * \brief CameraUtil::calculateCameraDirection 更新摄像机坐标系
 */
void CameraUtil::calculateCameraDirection()
{
    m_cameraDirection = QVector3D(cos(m_yaw) * cos(m_pitch), sin(m_pitch), sin(m_yaw) * cos(m_pitch));
    m_cameraDirection.normalize();
}

/*!
 * \brief CameraUtil::calculateViewMatrix 更新 view 矩阵
 */
void CameraUtil::calculateViewMatrix()
{
    m_view.setToIdentity();
    m_view.lookAt(m_cameraPos, m_cameraPos + m_cameraDirection, m_cameraUp);
    // 如下设置,则相机一直凝视着原点
    //    m_view.lookAt(m_cameraPos, QVector3D(0, 0, 0), m_cameraUp);
}
