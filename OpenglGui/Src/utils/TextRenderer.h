#ifndef TEXTRENDERER_H
#define TEXTRENDERER_H

#include <QFont>
#include <QHash>
#include <QOpenGLBuffer>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QString>
#include <QVector3D>

// 文本渲染工具：用 QFont + QPainter 在内存里画一张字形图集，
// 再按教程里「每个字符两个三角形」的方式画到屏幕上。
// 这样不用引入 FreeType，也能保留比例字宽、字形偏移和抗锯齿。
class TextRenderer
{
public:
    struct Glyph
    {
        float u0 = 0.0f, v0 = 0.0f, u1 = 0.0f, v1 = 0.0f;
        float width = 0.0f, height = 0.0f; // 图集里占的像素大小
        float bearingX = 0.0f;             // 相对笔位置的左偏移
        float bearingY = 0.0f;             // 相对基线的上偏移（向下为正）
        float advance = 0.0f;              // 画完这个字符后笔前进多少
        bool hasBitmap = false;
    };

    TextRenderer();
    ~TextRenderer();

    // 重建图集；charset 里的字符会全部预烘焙进去
    bool build(QOpenGLFunctions_3_3_Core *gl, const QFont &font, const QString &charset);
    void destroy(QOpenGLFunctions_3_3_Core *gl);

    // x / baselineY / 坐标都是屏幕像素，左上角为原点；scale 是相对图集像素的缩放
    void draw(QOpenGLFunctions_3_3_Core *gl, QOpenGLShaderProgram &shader,
              const QString &text, float x, float baselineY, float scale,
              const QVector3D &color, int viewportWidth, int viewportHeight);

    float textWidth(const QString &text, float scale) const;
    float lineHeight() const { return m_lineHeight; }
    float ascent() const { return m_ascent; }
    int glyphCount() const { return m_glyphs.size(); }
    int atlasWidth() const { return m_atlasWidth; }
    int atlasHeight() const { return m_atlasHeight; }
    bool isValid() const { return m_texture != 0; }

private:
    QHash<int, Glyph> m_glyphs; // key = QChar::unicode()
    GLuint m_texture = 0;

    QOpenGLVertexArrayObject m_vao;
    QOpenGLBuffer m_vbo;
    bool m_bufferCreated = false;

    int m_atlasWidth = 0;
    int m_atlasHeight = 0;
    float m_lineHeight = 0.0f;
    float m_ascent = 0.0f;
};

#endif // TEXTRENDERER_H
