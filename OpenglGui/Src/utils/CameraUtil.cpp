#include "CameraUtil.h"
#include "Manager.h"
CameraUtil::CameraUtil(QWidget *widget)
    : QObject(nullptr),
      m_widget(widget),
      m_yaw(-1.56),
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
    QWidget *camera_widget = create_camera_panel(widget);
    Manager::get_instance()->UpdateCameraDockWidget(camera_widget);
}

CameraUtil::~CameraUtil()
{
    // if (camera_panel != nullptr)
    // {
    //     delete camera_panel;
    //     camera_panel = nullptr;
    // }
    // qDebug( ) << "CameraUtil destroyed";
}

void CameraUtil::init()
{
    m_widget->activateWindow();
    m_widget->setFocus();
}

void CameraUtil::reset()
{
    // 重置成员变量为初始值
    m_yaw = -1.56; // −89.5× 180/3.141592653589793 ≈−1.5607966406573186
    m_pitch = 0.0;
    // m_cameraDirection = QVector3D(cos(-90) * cos(0), sin(0), sin(-90) * cos(0));
    // m_cameraDirection = QVector3D(0 * 1, 0, -1 * 1) = (0,0,-1);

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
    QVector3D camera_params = QVector3D(getYaw(), getPitch(), getFov());
    if (camera_params_spinbox)
    {
        camera_params_spinbox->setValue(camera_params);
    }
    else
    {
        // qDebug( ) << "reset ! camera_params_spinbox is nullptr";
    }
    calculateCameraDirection();
    printParameters();
    // calculateViewMatrix();
    m_widget->update();
}
void CameraUtil::See_origin()
{
    m_widget->killTimer(m_timerId);
    m_timerId = 0;
    // 计算从当前位置看向原点 (0, 0, 0) 的方向向量
    QVector3D target = QVector3D(0.0, 0.0, 0.0);
    m_cameraDirection = (target - m_cameraPos).normalized();

    std::pair<float, float> pair = calculatePitchAndYaw(m_cameraPos);
    float pitch = pair.first;
    float yaw = pair.second;
    m_pitch = pitch;
    m_yaw = yaw;
    m_fov = 45;
    qDebug() << "See_origin Yaw:" << yaw;
    qDebug() << "See_origin Pitch:" << pitch;
    calculateCameraDirection();
    qDebug() << "See_origin m_cameraDirection:" << m_cameraDirection;
    // 更新视图矩阵
    m_cameraDirection = -m_cameraPos;
    calculateViewMatrix();
    if (camera_params_spinbox)
    {
        QVector3D camera_params = QVector3D(getYaw(), getPitch(), getFov());
        camera_params_spinbox->setValue(camera_params);
    }
    // 打印参数以便调试
    // printParameters();

    // 强制刷新 widget 以应用更改
    m_widget->update();
}
void CameraUtil::printParameters()
{
    // qDebug( ) << "Camera Parameters:";
    // qDebug( ) << "Yaw:" << m_yaw;
    // qDebug( ) << "Pitch:" << m_pitch;
    // qDebug( ) << "Field of View (FOV):" << m_fov;
    // qDebug( ) << "Camera Position:" << m_cameraPos;
    // qDebug( ) << "Camera Up Vector:" << m_cameraUp;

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

QWidget *CameraUtil::create_camera_panel(QWidget *parent)
{
    if (camera_panel != nullptr)
    {
        delete camera_panel;
        camera_panel = nullptr;
    }
    camera_panel = new QWidget(parent);
    QVBoxLayout *layout = new QVBoxLayout(camera_panel);
    layout->setContentsMargins(2, 2, 2, 2);
    layout->setSpacing(1);
    QLabel *camera_Label = new QLabel("相机设置:", parent);
    layout->addWidget(camera_Label);
    QPushButton *camera_see_origin = new QPushButton("看向原点:", parent);
    layout->addWidget(camera_see_origin);
    connect(camera_see_origin, &QPushButton::clicked, this, &CameraUtil::See_origin);
    {
        QStringList position_label = {"X", "Y", "Z"};
        QStringList direction_label = {"X", "Y", "Z"};
        QStringList params_label = {"yaw", "pitch", "fov"};

        camera_position_spinbox = new PositionSpinbox(-1000, 1000, 0.1, 0.0, "摄像机位置", camera_panel, position_label);
        // camera_direction_spinbox = new PositionSpinbox(-100, 100, 0.1, 0.0, "摄像机视点", camera_panel, direction_label);
        camera_params_spinbox = new PositionSpinbox(-100, 100, 0.1, 0.0, "摄像机参数", camera_panel, params_label);

        layout->addWidget(camera_position_spinbox);
        // layout->addWidget(camera_direction_spinbox);
        layout->addWidget(camera_params_spinbox);
    }

    QVector3D camera_position = getCameraPos();
    QVector3D camera_diretion = getCameraDirection();
    QVector3D camera_params = QVector3D(getYaw(), getPitch(), getFov());
    // qDebug( ) << "init current camera_params  is " << camera_params;
    {
        camera_position_spinbox->setValue(camera_position);
        // camera_direction_spinbox->setValue(camera_diretion);
        camera_params_spinbox->setValue(camera_params);
    }
    connect(camera_position_spinbox, &PositionSpinbox::spinbox_valueChanged, this, &CameraUtil::onPositionChanged);
    connect(camera_params_spinbox, &PositionSpinbox::spinbox_valueChanged, this, &CameraUtil::onParamsChanged);

    QSpacerItem *camera_verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(camera_verticalSpacer);
    return camera_panel;
}

//***************************************** handle event *********************************************

void CameraUtil::onPositionChanged()
{
    if (!camera_position_spinbox)
    {
        return;
    }
    double pos_x = camera_position_spinbox->getValueX();
    double pos_y = camera_position_spinbox->getValueY();
    double pos_z = camera_position_spinbox->getValueZ();
    QVector3D camera_position = QVector3D(pos_x, pos_y, pos_z);
    setCameraPos(camera_position);
    // qDebug() << "current camera_position  is " << camera_position;
    if (Manager::get_instance()->mainWindow->ui->openGLWidget != nullptr)
    {
        Manager::get_instance()->mainWindow->ui->openGLWidget->update();
    }
}

void CameraUtil::onParamsChanged()
{
    if (!m_isMouseMoveDisabled)
    {
        return;
    }
    if (!camera_params_spinbox)
    {
        return;
    }
    double yaw = camera_params_spinbox->getValueX();
    double pitch = camera_params_spinbox->getValueY();
    double fov = camera_params_spinbox->getValueZ();
    QVector3D camera_params0 = QVector3D(yaw, pitch, fov);
    // qDebug( ) << "current camera_params0  is " << camera_params0;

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
    // if (m_fov > 45.0)
    // {
    //     m_fov = 45.0;
    // }
    if (m_fov < 1.0)
    {
        m_fov = 1.0;
    }
    setYaw(yaw);
    setPitch(pitch);
    setFov(fov);
    QVector3D camera_params = QVector3D(yaw, pitch, fov);
    calculateCameraDirection();
    qDebug() << "current camera_params  is " << camera_params;
    if (Manager::get_instance()->mainWindow->ui->openGLWidget != nullptr)
    {
        Manager::get_instance()->mainWindow->ui->openGLWidget->update();
    }
}

std::pair<float, float> CameraUtil::calculatePitchAndYaw(const QVector3D &cameraPosition)
{
    // 计算相机位置向原点的向量
    QVector3D direction = {-cameraPosition.x(), -cameraPosition.y(), -cameraPosition.z()};
    direction = direction.normalized();
    // 计算pitch角度（绕x轴的旋转）
    float pitch = std::asin(direction.y());
    // 计算yaw角度（绕y轴的旋转）
    float yaw = std::atan2(direction.x(), direction.z());
    return {pitch, yaw};
}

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
    if (camera_params_spinbox)
    {
        QVector3D camera_params = QVector3D(getYaw(), getPitch(), getFov());
        // qDebug( ) << "handleMouseMoveEvent" << camera_params;
        camera_params_spinbox->setValue(camera_params);
    }
    else
    {
        // qDebug( ) << "camera_params_spinbox is nullpter";
    }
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
    if (camera_params_spinbox)
    {
        QVector3D camera_params = QVector3D(getYaw(), getPitch(), getFov());
        camera_params_spinbox->setValue(camera_params);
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
        move_position_enabled = true;
        m_widget->setCursor(Qt::ArrowCursor);
    }
    // 启用鼠标监控
    if (m_pressedKeys.contains(m_keyMap[ENABLE]))
    {
        m_isMouseMoveDisabled = false;
        move_position_enabled = false;
        m_widget->setCursor(Qt::BlankCursor); // 鼠标不可见
    }
    // 重置摄像机
    if (m_pressedKeys.contains(m_keyMap[RESET]))
    {
        qDebug() << "Camera reset";
        move_position_enabled = false;
        this->reset();
    }
    if (m_pressedKeys.contains(m_keyMap[SEE]))
    {
        qDebug() << "Camera See_origin";
        m_cameraPos = QVector3D(8, 8, 8);
        this->See_origin();
    }
    if (camera_position_spinbox)
    {
        QVector3D camera_position = getCameraPos();
        camera_position_spinbox->setValue(camera_position);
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
    QVector3D camera_params = QVector3D(m_yaw, m_pitch, m_fov);
    qDebug() << "1 current camera_params  is " << camera_params;
    qDebug() << "2 m_cameraDirection is " << m_cameraDirection;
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
