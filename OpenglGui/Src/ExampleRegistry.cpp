#include "ExampleRegistry.h"

#include <QHash>
#include <QVector>

namespace
{
// 章节名（编号前缀 -> 名称）
const char *kChapterNames[] = {
    "",                                       // 0 占位
    "第 1 章 入门 Getting Started",            // 1
    "第 2 章 光照 Lighting",                   // 2
    "第 3 章 模型加载 Model Loading",          // 3
    "第 4 章 高级 OpenGL Advanced OpenGL",     // 4
    "第 5 章 高级光照 Advanced Lighting",      // 5
    "第 6 章 基于物理的渲染 PBR",              // 6
    "第 7 章 实战 In Practice",                // 7
};

const QVector<ExampleInfo> &table()
{
    static const QVector<ExampleInfo> t = {
        // ---------------- 第 1 章 入门 ----------------
        {QStringLiteral("pb_HelloTriangle"), QStringLiteral("1.1"),
         QStringLiteral("你好，三角形"), QStringLiteral("HelloTriangle"),
         QStringLiteral("最小可运行的渲染管线：VAO + VBO + 顶点/片元着色器画一个三角形。\n"
                        "三个顶点各自给一种颜色，片元拿到的是插值后的结果。")},

        {QStringLiteral("pb_HelloTriangleIndexed"), QStringLiteral("1.2"),
         QStringLiteral("索引缓冲三角形"), QStringLiteral("HelloTriangleIndexed"),
         QStringLiteral("用 EBO 按索引复用顶点，6 个顶点索引出两个三角形拼成矩形。\n"
                        "对比 1.1：glDrawElements 取代 glDrawArrays，顶点数据不再重复。")},

        {QStringLiteral("pb_HelloTriangleExercise1"), QStringLiteral("1.3"),
         QStringLiteral("练习：线框三角形"), QStringLiteral("HelloTriangleExercise1"),
         QStringLiteral("练习一：glPolygonMode(GL_LINE) 把三角形画成线框。\n"
                        "用来确认图形确实由三条边、三个顶点组成。")},

        {QStringLiteral("pb_HelloTriangleExercise2"), QStringLiteral("1.4"),
         QStringLiteral("练习：两个三角形"), QStringLiteral("HelloTriangleExercise2"),
         QStringLiteral("练习二：两套 VAO/VBO，各画一个三角形。\n"
                        "注意切换绘制对象时要重新绑定对应的 VAO。")},

        {QStringLiteral("pb_HelloTriangleExercise3"), QStringLiteral("1.5"),
         QStringLiteral("练习：两个不同颜色的三角形"), QStringLiteral("HelloTriangleExercise3"),
         QStringLiteral("练习三：同一个场景用两个片元着色器，各输出一种颜色。\n"
                        "示范「顶点数据可以复用，着色器决定外观」。")},

        {QStringLiteral("pb_shaders_interpolation"), QStringLiteral("1.6"),
         QStringLiteral("着色器插值"), QStringLiteral("shaders_interpolation"),
         QStringLiteral("顶点着色器只在三个角上给颜色，片元里读到的是插值结果。\n"
                        "另有一个用 gl_PointSize 画出来的点，用来对比点的绘制方式。")},

        {QStringLiteral("pb_Texture"), QStringLiteral("1.7"),
         QStringLiteral("纹理"), QStringLiteral("Texture"),
         QStringLiteral("两张贴图按 8:2 混合：木箱打底、笑脸叠上去。\n"
                        "重点是纹理坐标、纹理单元与 sampler2D 的一一对应。")},

        {QStringLiteral("pb_TextureWidget"), QStringLiteral("1.8"),
         QStringLiteral("纹理-Qt 封装版"), QStringLiteral("TextureWidget"),
         QStringLiteral("同一张四边形，改用 QOpenGLTexture 加载并绑定纹理单元。\n"
                        "和 1.7 对照，能看出 Qt 帮你封装了哪些 GL 调用。")},

        {QStringLiteral("pb_Texture_exercise2"), QStringLiteral("1.9"),
         QStringLiteral("练习：纹理环绕方式"), QStringLiteral("Texture_exercise2"),
         QStringLiteral("练习二：一张 Repeat、一张 ClampToEdge，UV 依然取满 0~1 之外。\n"
                        "Repeat 会平铺，ClampToEdge 会把边缘那一列像素拉长。")},

        {QStringLiteral("pb_Texture_exercise3"), QStringLiteral("1.10"),
         QStringLiteral("练习：只取贴图中心"), QStringLiteral("Texture_exercise3"),
         QStringLiteral("练习三：UV 只取 0.45~0.55，等于只采样贴图正中间一小块。\n"
                        "用来理解纹理坐标决定「取哪块像素」。")},

        {QStringLiteral("pb_Texture_exercise4"), QStringLiteral("1.11"),
         QStringLiteral("练习：颜色与纹理混合"), QStringLiteral("Texture_exercise4"),
         QStringLiteral("练习四：顶点颜色与贴图按比例混合。\n"
                        "除了两个纹理单元，顶点属性也会参与最终颜色。")},

        {QStringLiteral("pb_Transformations"), QStringLiteral("1.12"),
         QStringLiteral("变换"), QStringLiteral("Transformations"),
         QStringLiteral("用 QMatrix4x4 依次平移、旋转、缩放同一个箱子。\n"
                        "注意矩阵相乘顺序：写在右边的先作用在顶点上。")},

        {QStringLiteral("pb_CoordinateSystems"), QStringLiteral("1.13"),
         QStringLiteral("坐标系统"), QStringLiteral("CoordinateSystems"),
         QStringLiteral("模型 → 世界 → 观察 → 裁剪，四个矩阵串起来贴一张平面。\n"
                        "这是后面所有 3D 场景的骨架。")},

        {QStringLiteral("pb_CoordinateSystemsDepth"), QStringLiteral("1.14"),
         QStringLiteral("坐标系统-深度测试"), QStringLiteral("CoordinateSystemsDepth"),
         QStringLiteral("10 个箱子放在不同深度，开启 GL_DEPTH_TEST 让近的遮住远的。\n"
                        "把深度测试关掉，就能看到「后画的盖住先画的」。")},

        {QStringLiteral("pb_CoordinateSystemsExercise"), QStringLiteral("1.15"),
         QStringLiteral("练习：旋转的箱子堆"), QStringLiteral("CoordinateSystemsExercise"),
         QStringLiteral("练习：一摞箱子边自转边绕场景公转。\n"
                        "每个箱子要有自己的 model 矩阵，复用同一个就会出现整体一起转。")},

        {QStringLiteral("pb_CameraCircle"), QStringLiteral("1.16"),
         QStringLiteral("环绕摄像机"), QStringLiteral("CameraCircle"),
         QStringLiteral("相机沿半径 10 的圆自动绕场景转，lookAt 生成 view 矩阵。\n"
                        "这是「观察矩阵就是反着动的世界」最直观的演示。")},

        {QStringLiteral("pb_CameraInteract"), QStringLiteral("1.17"),
         QStringLiteral("摄像机-键鼠交互"), QStringLiteral("CameraInteract"),
         QStringLiteral("WASD 前后左右、鼠标拖动转视角，位移按帧间隔缩放，快慢与帧率无关。\n"
                        "注意按住鼠标时窗口是否持续收到 move 事件。")},

        {QStringLiteral("pb_CameraClass"), QStringLiteral("1.18"),
         QStringLiteral("摄像机类"), QStringLiteral("CameraClass"),
         QStringLiteral("把 1.17 的相机逻辑抽成 CameraUtil 类，本例只调它的接口。\n"
                        "后面所有示例的相机都来自这个类。")},

        {QStringLiteral("pb_Review_GLSL"), QStringLiteral("1.19"),
         QStringLiteral("复习：GLSL"), QStringLiteral("Review_GLSL"),
         QStringLiteral("复习顶点/片元着色器的输入输出、uniform 传递。\n"
                        "同一次绘制里既画三角形也画点，可对比两种图元。")},

        {QStringLiteral("pb_Review_Camera"), QStringLiteral("1.20"),
         QStringLiteral("复习：摄像机"), QStringLiteral("Review_Camera"),
         QStringLiteral("复习自由飞行相机 + 多个箱子组成的场景。\n"
                        "到这里入门章的所有积木都齐了，可以进入光照。")},

        // ---------------- 第 2 章 光照 ----------------
        {QStringLiteral("pb_colors"), QStringLiteral("2.1"),
         QStringLiteral("颜色"), QStringLiteral("colors"),
         QStringLiteral("物体颜色 = 光源颜色 × 物体反射率，逐分量相乘。\n"
                        "先讲颜色，是为了后面把光照拆成环境/漫反射/镜面三项。")},

        {QStringLiteral("pb_basic_lighting_diffuse"), QStringLiteral("2.2"),
         QStringLiteral("基础光照-漫反射"), QStringLiteral("basic_lighting_diffuse"),
         QStringLiteral("Phong 的漫反射项：法线与光线方向做点积。\n"
                        "背光面变暗，就是点积为负被 clamp 到 0 的结果。")},

        {QStringLiteral("pb_basic_lighting_specular"), QStringLiteral("2.3"),
         QStringLiteral("基础光照-镜面反射"), QStringLiteral("basic_lighting_specular"),
         QStringLiteral("加上镜面高光：反射向量与视线方向点积，再取 shininess 次幂。\n"
                        "shininess 越大，高光越小越锐。")},

        {QStringLiteral("pb_basic_lighting_exercise1"), QStringLiteral("2.4"),
         QStringLiteral("练习：摆动的光源"), QStringLiteral("basic_lighting_exercise1"),
         QStringLiteral("练习一：光源沿 x 轴用 sin 来回摆动，左上角另叠了三个滑块。\n"
                        "可以观察高光怎么跟着光源位置移动。")},

        {QStringLiteral("pb_basic_lighting_exercise3"), QStringLiteral("2.5"),
         QStringLiteral("练习：逐顶点光照"), QStringLiteral("basic_lighting_exercise3"),
         QStringLiteral("练习三：把光照计算挪到顶点着色器（Gouraud 着色）。\n"
                        "和 2.3 对比：低面数模型上高光会被插值糊成一片。")},

        {QStringLiteral("pb_Materials"), QStringLiteral("2.6"),
         QStringLiteral("材质"), QStringLiteral("Materials"),
         QStringLiteral("环境/漫反射/镜面三个分量加 shininess，合起来就是「材质」。\n"
                        "同一盏灯下换材质参数，观感就像换了一种物质。")},

        {QStringLiteral("pb_lighting_maps_diffuse_map"), QStringLiteral("2.7"),
         QStringLiteral("光照贴图-漫反射"), QStringLiteral("lighting_maps_diffuse_map"),
         QStringLiteral("用贴图代替固定的漫反射颜色，木箱纹理直接参与光照。\n"
                        "漫反射贴图属于颜色数据，要注意 sRGB 与线性空间的区别。")},

        {QStringLiteral("pb_lighting_maps_specular_map"), QStringLiteral("2.8"),
         QStringLiteral("光照贴图-镜面"), QStringLiteral("lighting_maps_specular_map"),
         QStringLiteral("再加一张镜面贴图：亮的地方反光强、暗的地方几乎不反光。\n"
                        "木箱金属边框的高光就是这么来的。")},

        {QStringLiteral("pb_lighting_maps_exercise2"), QStringLiteral("2.9"),
         QStringLiteral("练习：反转镜面贴图"), QStringLiteral("lighting_maps_exercise2"),
         QStringLiteral("练习二：镜面贴图取反（1 - 采样值）。\n"
                        "原本不反光的边框变亮，反光的木板反而变暗。")},

        {QStringLiteral("pb_lighting_maps_exercise4"), QStringLiteral("2.10"),
         QStringLiteral("练习：自发光贴图"), QStringLiteral("lighting_maps_exercise4"),
         QStringLiteral("练习四：加一张 emission 贴图，并让它的 UV 缓慢滚动。\n"
                        "看起来像科幻风格的发光边框在流动。")},

        {QStringLiteral("pb_light_casters_directional"), QStringLiteral("2.11"),
         QStringLiteral("平行光"), QStringLiteral("light_casters_directional"),
         QStringLiteral("平行光只有方向、没有位置，相当于太阳。\n"
                        "所有片元算出的光线方向都一样，不需要衰减。")},

        {QStringLiteral("pb_light_casters_point"), QStringLiteral("2.12"),
         QStringLiteral("点光源"), QStringLiteral("light_casters_point"),
         QStringLiteral("点光源带位置和距离衰减：越远越暗。\n"
                        "可调常数/一次/二次三项衰减系数，观察光照范围变化。")},

        {QStringLiteral("pb_light_casters_spot"), QStringLiteral("2.13"),
         QStringLiteral("聚光"), QStringLiteral("light_casters_spot"),
         QStringLiteral("聚光 = 点光源 + 圆锥限制，内外切光角之间做平滑过渡。\n"
                        "内角越小，光斑边缘越硬。")},

        {QStringLiteral("pb_multiple_lights"), QStringLiteral("2.14"),
         QStringLiteral("多光源"), QStringLiteral("multiple_lights"),
         QStringLiteral("平行光 + 4 个点光源 + 1 个聚光同时生效。\n"
                        "实现上就是把每盏灯的光照结果逐个累加。")},

        {QStringLiteral("pb_Basic_Colors"), QStringLiteral("2.15"),
         QStringLiteral("复习：颜色"), QStringLiteral("Basic_Colors"),
         QStringLiteral("复习颜色相乘，并留了可拖动的光源位置控件。\n"
                        "拖动时能看到物体颜色随光色、光位改变。")},

        {QStringLiteral("pb_Light_Materials"), QStringLiteral("2.16"),
         QStringLiteral("复习：材质"), QStringLiteral("Light_Materials"),
         QStringLiteral("复习材质：环境、漫反射、镜面、高光指数四组参数都可调。\n"
                        "适合反复拖参数建立手感。")},

        {QStringLiteral("pb_Light_Multiple"), QStringLiteral("2.17"),
         QStringLiteral("复习：多光源场景"), QStringLiteral("Light_Multiple"),
         QStringLiteral("复习多光源：把前面的光照贴图与多盏灯组合成完整场景。")},

        // ---------------- 第 3 章 模型加载 ----------------
        {QStringLiteral("pb_LoadModel1"), QStringLiteral("3.1"),
         QStringLiteral("加载模型"), QStringLiteral("LoadModel1"),
         QStringLiteral("用 Assimp 读入 obj 模型，递归遍历节点树提取网格与材质。\n"
                        "注意模型自带的贴图路径、坐标系朝向与缩放比例。")},

        // ---------------- 第 4 章 高级 OpenGL ----------------
        {QStringLiteral("pb_Depth_testng"), QStringLiteral("4.1"),
         QStringLiteral("深度测试"), QStringLiteral("Depth_testing"),
         QStringLiteral("两张重叠的平面按深度值决定谁在前，可切换深度比较函数。\n"
                        "关掉深度测试就能看到后画的直接覆盖先画的。")},

        {QStringLiteral("pb_Stencil_testing"), QStringLiteral("4.2"),
         QStringLiteral("模板测试"), QStringLiteral("Stencil_testing"),
         QStringLiteral("用模板缓冲给物体描边：先把物体轮廓写进模板，再放大画一圈。\n"
                        "面板可调边框粗细。")},

        {QStringLiteral("pb_Blending_discard"), QStringLiteral("4.3"),
         QStringLiteral("混合-丢弃片段"), QStringLiteral("Blending_discard"),
         QStringLiteral("草叶贴图用 discard 丢掉透明像素，绕开半透明排序问题。\n"
                        "alpha 阈值调太低，整片草会变成一个方块。")},

        {QStringLiteral("pb_Blending_sort"), QStringLiteral("4.4"),
         QStringLiteral("混合-排序"), QStringLiteral("Blending_sort"),
         QStringLiteral("半透明窗户按到相机的距离从远到近排序后再混合。\n"
                        "排序错了会出现「前面的玻璃被后面的挡住」。")},

        {QStringLiteral("pb_Face_culling"), QStringLiteral("4.5"),
         QStringLiteral("面剔除"), QStringLiteral("Face_culling"),
         QStringLiteral("只画正面、丢弃背面，片元处理量直接减半。\n"
                        "切换剔除正面/背面，能看到箱子内外翻转的样子。")},

        {QStringLiteral("pb_Frame_buffers"), QStringLiteral("4.6"),
         QStringLiteral("帧缓冲"), QStringLiteral("Frame_buffers"),
         QStringLiteral("先把场景画到自定义 FBO 的纹理上，再把这张纹理贴回屏幕。\n"
                        "面板的「像素化程度」就是后处理里对 UV 取整的效果。")},

        {QStringLiteral("pb_Frame_buffers_exercise1"), QStringLiteral("4.7"),
         QStringLiteral("练习：反色后处理"), QStringLiteral("Frame_buffers_exercise1"),
         QStringLiteral("练习：在后处理着色器里把颜色取反。\n"
                        "同一份场景数据，换一段后处理就是另一种观感。")},

        {QStringLiteral("pb_Cubemaps_skybox"), QStringLiteral("4.8"),
         QStringLiteral("立方体贴图-天空盒"), QStringLiteral("Cubemaps_skybox"),
         QStringLiteral("六张面拼成天空盒，用视线方向直接采样立方体贴图。\n"
                        "天空盒要关深度写入、并放在最后画。")},

        {QStringLiteral("pb_Cubemaps_environment_mapping"), QStringLiteral("4.9"),
         QStringLiteral("立方体贴图-环境映射"), QStringLiteral("Cubemaps_environment_mapping"),
         QStringLiteral("用反射/折射方向采样天空盒，做出镜面金属与玻璃球。\n"
                        "面板可调折射率，数值接近 1 时几乎看不出折射。")},

        {QStringLiteral("pb_Advanced_GLSL"), QStringLiteral("4.10"),
         QStringLiteral("高级 GLSL"), QStringLiteral("Advanced_GLSL"),
         QStringLiteral("顶点属性布局限定、接口块与 uniform 缓冲对象（UBO）。\n"
                        "常量数据放进 UBO，多个着色器只上传一次。")},

        {QStringLiteral("pb_Geometry_Shader_houses"), QStringLiteral("4.11"),
         QStringLiteral("几何着色器-房子"), QStringLiteral("Geometry_Shader_houses"),
         QStringLiteral("几何着色器把输入的点直接扩展成房子（多个三角形）。\n"
                        "一次 drawcall 就能画出一整片由点生成的建筑。")},

        {QStringLiteral("pb_Geometry_Shader_exploding"), QStringLiteral("4.12"),
         QStringLiteral("几何着色器-爆裂"), QStringLiteral("Geometry_Shader_exploding"),
         QStringLiteral("沿法线把三角形向外推，做出模型炸开的效果。\n"
                        "位移量随时间往复，能看到炸开再收拢的循环。")},

        {QStringLiteral("pb_Geometry_Shader_normals"), QStringLiteral("4.13"),
         QStringLiteral("几何着色器-法线可视化"), QStringLiteral("Geometry_Shader_normals"),
         QStringLiteral("几何着色器为每个三角形额外画一条法线线段。\n"
                        "用来直观检查法线朝向对不对。")},

        {QStringLiteral("pb_Instancing_quads"), QStringLiteral("4.14"),
         QStringLiteral("实例化-四边形"), QStringLiteral("Instancing_quads"),
         QStringLiteral("一次 drawcall 画出上千个四边形，位置全在着色器里按实例号算。\n"
                        "对比逐物体提交：CPU 侧几乎没有开销。")},

        {QStringLiteral("pb_Asteroids"), QStringLiteral("4.15"),
         QStringLiteral("小行星带"), QStringLiteral("Asteroids"),
         QStringLiteral("2000 颗小行星逐个设置 model 矩阵再绘制。\n"
                        "这是「没用实例化」的对照组，帧率会被 drawcall 数量拖住。")},

        {QStringLiteral("pb_Asteroids_instanced"), QStringLiteral("4.16"),
         QStringLiteral("小行星带-实例化"), QStringLiteral("Asteroids_instanced"),
         QStringLiteral("同样的场景改用 glDrawArraysInstanced + 实例属性。\n"
                        "drawcall 从 2000 降到 1，面板可调小行星数量对比帧率。")},

        {QStringLiteral("pb_Anti_Aliasing_msaa"), QStringLiteral("4.17"),
         QStringLiteral("抗锯齿-MSAA"), QStringLiteral("Anti_Aliasing_msaa"),
         QStringLiteral("请求多重采样帧缓冲，硬件在三角形边缘做多次覆盖采样。\n"
                        "对比开关前后的边缘锯齿与性能。")},

        {QStringLiteral("pb_Anti_aliasing_offscreen"), QStringLiteral("4.18"),
         QStringLiteral("抗锯齿-离屏 MSAA"), QStringLiteral("Anti_aliasing_offscreen"),
         QStringLiteral("多重采样只作用在离屏 FBO 上，最后 blit 到默认帧缓冲。\n"
                        "这是后期处理链路里常用的折中做法。")},

        {QStringLiteral("pb_Advanced_Data"), QStringLiteral("4.19"),
         QStringLiteral("高级数据"), QStringLiteral("Advanced_Data"),
         QStringLiteral("一块大 VBO 装下所有模型的矩阵，用 glBufferSubData 增量更新。\n"
                        "面板可切换「批处理 1 次上传」与「逐物体 N 次上传」，对比 drawcall、上传字节与 CPU 耗时。")},

        // ---------------- 第 5 章 高级光照 ----------------
        {QStringLiteral("pb_Advanced_lighting"), QStringLiteral("5.1"),
         QStringLiteral("高级光照-Blinn-Phong"), QStringLiteral("Advanced_lighting"),
         QStringLiteral("Blinn-Phong 用半程向量代替反射向量，高光更自然、计算更省。\n"
                        "拖动光源位置，和第 2 章的 Phong 结果对比看差别。")},

        {QStringLiteral("pb_Gamma_correction"), QStringLiteral("5.2"),
         QStringLiteral("伽马校正"), QStringLiteral("Gamma_correction"),
         QStringLiteral("在线性空间算光照，最后一次 gamma 编码再输出。\n"
                        "开关校正，中间调亮度差别最明显。")},

        {QStringLiteral("pb_Shadow_mapping_depth"), QStringLiteral("5.3"),
         QStringLiteral("阴影映射-深度图"), QStringLiteral("Shadow_mapping_depth"),
         QStringLiteral("第一步：从光源视角把深度渲染到贴图，再把这张深度图贴到平面上。\n"
                        "先确认深度图正常，再谈采样出阴影。")},

        {QStringLiteral("pb_Shadow_mapping_base"), QStringLiteral("5.4"),
         QStringLiteral("阴影映射-基础"), QStringLiteral("Shadow_mapping_base"),
         QStringLiteral("用深度贴图判断片元是否被遮挡，得到硬边阴影。\n"
                        "偏移不够会出现条状阴影痤疮（shadow acne）。")},

        {QStringLiteral("pb_Shadow_mapping"), QStringLiteral("5.5"),
         QStringLiteral("阴影映射-采样与偏移"), QStringLiteral("Shadow_mapping"),
         QStringLiteral("加 3x3 PCF 让阴影边缘变软，并把偏移量做成可调参数。\n"
                        "偏移调太大，阴影会和物体「脱开」。")},

        {QStringLiteral("pb_Point_shadows"), QStringLiteral("5.6"),
         QStringLiteral("点光源阴影"), QStringLiteral("Point_shadows"),
         QStringLiteral("点光源没有单一视角，改用立方体贴图存六个方向的深度。\n"
                        "采样时按光线方向选出对应的那一面。")},

        {QStringLiteral("pb_Point_shadows_soft"), QStringLiteral("5.7"),
         QStringLiteral("点光源软阴影"), QStringLiteral("Point_shadows_soft"),
         QStringLiteral("点阴影采样改成多点平均，得到柔和的半影。\n"
                        "采样点越多越平滑，也越费填充率。")},

        {QStringLiteral("pb_Normal_mapping"), QStringLiteral("5.8"),
         QStringLiteral("法线贴图"), QStringLiteral("Normal_mapping"),
         QStringLiteral("用切线空间的法线贴图伪造砖缝凹凸，不增加面数。\n"
                        "切到「只看法线」，可以直接看到贴图里的法线方向。")},

        {QStringLiteral("pb_Parallax_mapping"), QStringLiteral("5.9"),
         QStringLiteral("视差贴图"), QStringLiteral("Parallax_mapping"),
         QStringLiteral("按视线方向偏移 UV，让平面看起来有厚度。\n"
                        "高度缩放越大越明显，也越容易在掠射角穿帮。")},

        {QStringLiteral("pb_Steep_parallax_mapping"), QStringLiteral("5.10"),
         QStringLiteral("陡峭视差贴图"), QStringLiteral("Steep_parallax_mapping"),
         QStringLiteral("沿视线方向多层采样找真实交点，比单次偏移准确。\n"
                        "层数越多越准，开销也越高。")},

        {QStringLiteral("pb_Parallax_occlusion_mapping"), QStringLiteral("5.11"),
         QStringLiteral("视差遮蔽贴图"), QStringLiteral("Parallax_occlusion_mapping"),
         QStringLiteral("在相邻两层之间再做一次线性插值，消除分层感。\n"
                        "这就是 POM，视觉上最接近真实置换。")},

        {QStringLiteral("pb_HDR"), QStringLiteral("5.12"),
         QStringLiteral("高动态范围"), QStringLiteral("HDR"),
         QStringLiteral("场景先渲染到浮点帧缓冲，颜色值可以超过 1。\n"
                        "再用色调映射压回显示器范围，面板可调曝光。")},

        {QStringLiteral("pb_Bloom"), QStringLiteral("5.13"),
         QStringLiteral("泛光"), QStringLiteral("Bloom"),
         QStringLiteral("亮部提取 → 高斯模糊 → 与原图相加，做出光晕。\n"
                        "可调亮度阈值与模糊强度，阈值太高就没有光晕。")},

        {QStringLiteral("pb_Deferred_shading"), QStringLiteral("5.14"),
         QStringLiteral("延迟着色"), QStringLiteral("Deferred_shading"),
         QStringLiteral("先把位置/法线/反射率写进 G-Buffer，再一次性算完 32 个光源。\n"
                        "光照 pass 只有一次全屏绘制，开销与光源数量几乎无关。")},

        {QStringLiteral("pb_Deferred_shading_volumes"), QStringLiteral("5.15"),
         QStringLiteral("延迟着色-光源体积"), QStringLiteral("Deferred_shading_volumes"),
         QStringLiteral("每个光源只画它影响范围的球体，配合模板测试避免重复计算。\n"
                        "半径越小，省下的填充率越多。")},

        {QStringLiteral("pb_SSAO"), QStringLiteral("5.16"),
         QStringLiteral("屏幕空间环境光遮蔽"), QStringLiteral("SSAO"),
         QStringLiteral("在半球采样核里比对深度，估算每个像素被遮挡了多少。\n"
                        "采样数/半径/偏移都可调；AO 只压暗环境光，不参与直接光照。")},

        // ---------------- 第 6 章 PBR ----------------
        {QStringLiteral("pb_PBR_Lighting"), QStringLiteral("6.1"),
         QStringLiteral("PBR 光照"), QStringLiteral("PBR_Lighting"),
         QStringLiteral("Cook-Torrance 直接光照：D/G/F 三项 + 能量守恒的 kS/kD。\n"
                        "球阵每行金属度、每列粗糙度，可以直接对比材质参数的影响。")},

        {QStringLiteral("pb_PBR_IBL_Diffuse"), QStringLiteral("6.2"),
         QStringLiteral("漫反射辐照度"), QStringLiteral("PBR_IBL_Diffuse"),
         QStringLiteral("对天空盒做半球卷积，得到环境漫反射（辐照度图）。\n"
                        "材质的漫反射不再依赖一个固定的 ambient 常量。")},

        {QStringLiteral("pb_PBR_IBL_Specular"), QStringLiteral("6.3"),
         QStringLiteral("镜面 IBL"), QStringLiteral("PBR_IBL_Specular"),
         QStringLiteral("预过滤环境贴图（按粗糙度分 mip）+ BRDF 查找表。\n"
                        "这是 split-sum 近似，金属球因此能反射出天空环境。")},

        // ---------------- 第 7 章 实战 ----------------
        {QStringLiteral("pb_DebugOutput"), QStringLiteral("7.1"),
         QStringLiteral("调试输出"), QStringLiteral("DebugOutput"),
         QStringLiteral("打开 debug context，让驱动把内部错误回调给 Qt。\n"
                        "面板可以主动制造 GL_INVALID_ENUM / INVALID_VALUE，观察消息里的来源、类型和 id。")},

        {QStringLiteral("pb_TextRendering"), QStringLiteral("7.2"),
         QStringLiteral("文本渲染"), QStringLiteral("TextRendering"),
         QStringLiteral("用 QFont 把字符烘焙成字形图集，再逐个字符画四边形。\n"
                        "思路与 FreeType 方案一致，只是字形来源换成了 Qt。")},
    };
    return t;
}

const QHash<QString, int> &index()
{
    static const QHash<QString, int> idx = []()
    {
        QHash<QString, int> m;
        const QVector<ExampleInfo> &t = table();
        for (int i = 0; i < t.size(); ++i)
        {
            m.insert(t[i].key, i);
        }
        return m;
    }();
    return idx;
}
} // namespace

namespace ExampleRegistry
{
const ExampleInfo *find(const QString &key)
{
    const auto it = index().constFind(key);
    if (it == index().constEnd())
    {
        return nullptr;
    }
    return &table().at(it.value());
}

QString buttonText(const QString &key, const QString &fallback)
{
    const ExampleInfo *info = find(key);
    if (!info)
    {
        return fallback;
    }
    return info->shortName();
}

QString toolTip(const QString &key, const QString &fallback)
{
    const ExampleInfo *info = find(key);
    if (!info)
    {
        return fallback;
    }
    return QStringLiteral("<b>%1</b><br/>%2").arg(info->fullName(), info->note.toHtmlEscaped());
}

QString chapterTitle(const QString &key)
{
    const ExampleInfo *info = find(key);
    if (!info)
    {
        return QString();
    }
    const int chapter = info->code.section(QLatin1Char('.'), 0, 0).toInt();
    const int count = static_cast<int>(sizeof(kChapterNames) / sizeof(kChapterNames[0]));
    if (chapter <= 0 || chapter >= count)
    {
        return QString();
    }
    return QString::fromUtf8(kChapterNames[chapter]);
}

QString noteText(const QString &key)
{
    const ExampleInfo *info = find(key);
    if (!info)
    {
        return QStringLiteral("该示例还没有登记备注。\n"
                              "备注统一维护在 Src/ExampleRegistry.cpp，按右栏按钮的 objectName 索引。");
    }
    return info->note;
}
} // namespace ExampleRegistry
