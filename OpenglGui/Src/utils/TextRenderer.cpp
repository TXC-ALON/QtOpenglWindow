#include "TextRenderer.h"

#include <QDebug>
#include <QFontMetricsF>
#include <QImage>
#include <QPainter>
#include <QSet>
#include <QVector2D>
#include <algorithm>
#include <cmath>
#include <vector>

TextRenderer::TextRenderer()
{
}

TextRenderer::~TextRenderer()
{
    // 正常路径由使用方在上下文里调 destroy()，这里只兜底释放 Qt 对象
    if (m_bufferCreated)
    {
        m_vbo.destroy();
        m_vao.destroy();
    }
}

bool TextRenderer::build(QOpenGLFunctions_3_3_Core *gl, const QFont &font, const QString &charset)
{
    if (!gl)
    {
        return false;
    }

    destroy(gl);

    const QFontMetricsF fm(font);
    m_lineHeight = static_cast<float>(fm.height());
    m_ascent = static_cast<float>(fm.ascent());

    struct Item
    {
        QChar c;
        QRectF bounds;
        float advance = 0.0f;
        int w = 0;
        int h = 0;
    };

    // 先去重再量尺寸，顺便估一下图集要多大
    QVector<Item> items;
    QSet<int> seen;
    double area = 0.0;
    for (int i = 0; i < charset.size(); ++i)
    {
        const QChar c = charset.at(i);
        if (seen.contains(c.unicode()))
        {
            continue;
        }
        seen.insert(c.unicode());

        Item item;
        item.c = c;
        item.bounds = fm.boundingRect(c);
        item.advance = static_cast<float>(fm.horizontalAdvance(c));

        if (item.bounds.isEmpty())
        {
            // 空格之类没有可见像素，只留字宽
            item.w = 0;
            item.h = 0;
        }
        else
        {
            item.w = static_cast<int>(std::ceil(item.bounds.width())) + 2;
            item.h = static_cast<int>(std::ceil(item.bounds.height())) + 2;
        }

        area += static_cast<double>(item.w) * item.h;
        items.append(item);
    }

    int atlasSize = 256;
    while (static_cast<double>(atlasSize) * atlasSize < area * 1.45 && atlasSize < 2048)
    {
        atlasSize *= 2;
    }

    QImage image(atlasSize, atlasSize, QImage::Format_RGBA8888);
    image.fill(Qt::transparent);

    QPainter painter(&image);
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    painter.setFont(font);
    painter.setPen(Qt::white);

    // 简单的按行装箱：一行放不下就换行
    int penX = 1;
    int penY = 1;
    int rowHeight = 0;

    for (const Item &item : items)
    {
        Glyph glyph;
        glyph.advance = item.advance;

        if (item.w > 0 && item.h > 0)
        {
            if (penX + item.w + 1 > atlasSize)
            {
                penX = 1;
                penY += rowHeight + 1;
                rowHeight = 0;
            }

            if (penY + item.h + 1 <= atlasSize)
            {
                // boundingRect 的原点在基线上，按左上角对齐到 cell 再画
                const QPointF pos(penX + 1 - item.bounds.left(), penY + 1 - item.bounds.top());
                painter.drawText(pos, QString(item.c));

                glyph.hasBitmap = true;
                glyph.width = static_cast<float>(item.w);
                glyph.height = static_cast<float>(item.h);
                glyph.bearingX = static_cast<float>(item.bounds.left()) - 1.0f;
                glyph.bearingY = static_cast<float>(item.bounds.top()) - 1.0f;
                glyph.u0 = static_cast<float>(penX) / atlasSize;
                glyph.v0 = static_cast<float>(penY) / atlasSize;
                glyph.u1 = static_cast<float>(penX + item.w) / atlasSize;
                glyph.v1 = static_cast<float>(penY + item.h) / atlasSize;

                penX += item.w + 1;
                rowHeight = std::max(rowHeight, item.h);
            }
            else
            {
                qWarning() << "TextRenderer: 图集空间不足，字符被跳过:" << item.c;
            }
        }

        m_glyphs.insert(item.c.unicode(), glyph);
    }

    painter.end();

    m_atlasWidth = atlasSize;
    m_atlasHeight = atlasSize;

    // 直接走裸 GL 上传，图集第 0 行就是 v=0，省得纠结 Qt 的纹理是否翻转
    gl->glGenTextures(1, &m_texture);
    gl->glBindTexture(GL_TEXTURE_2D, m_texture);
    gl->glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    gl->glPixelStorei(GL_UNPACK_ROW_LENGTH, static_cast<GLint>(image.bytesPerLine() / 4));
    gl->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, atlasSize, atlasSize, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, image.constBits());
    gl->glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    gl->glBindTexture(GL_TEXTURE_2D, 0);

    m_vao.create();
    m_vao.bind();

    m_vbo.create();
    m_vbo.bind();
    m_vbo.setUsagePattern(QOpenGLBuffer::DynamicDraw);
    m_vbo.allocate(nullptr, 4 * 4 * sizeof(float) * 64);

    gl->glEnableVertexAttribArray(0);
    gl->glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void *>(0));
    gl->glEnableVertexAttribArray(1);
    gl->glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                              reinterpret_cast<void *>(2 * sizeof(float)));

    m_vao.release();
    m_vbo.release();
    m_bufferCreated = true;

    return m_texture != 0 && !m_glyphs.isEmpty();
}

void TextRenderer::destroy(QOpenGLFunctions_3_3_Core *gl)
{
    if (m_texture != 0)
    {
        if (gl)
        {
            gl->glDeleteTextures(1, &m_texture);
        }
        m_texture = 0;
    }

    if (m_bufferCreated)
    {
        m_vbo.destroy();
        m_vao.destroy();
        m_bufferCreated = false;
    }

    m_glyphs.clear();
    m_atlasWidth = 0;
    m_atlasHeight = 0;
    m_lineHeight = 0.0f;
    m_ascent = 0.0f;
}

void TextRenderer::draw(QOpenGLFunctions_3_3_Core *gl, QOpenGLShaderProgram &shader,
                        const QString &text, float x, float baselineY, float scale,
                        const QVector3D &color, int viewportWidth, int viewportHeight)
{
    if (!gl || m_texture == 0 || text.isEmpty())
    {
        return;
    }

    std::vector<float> vertices;
    vertices.reserve(static_cast<size_t>(text.size()) * 24);

    float penX = x;
    for (int i = 0; i < text.size(); ++i)
    {
        const QChar c = text.at(i);
        const auto it = m_glyphs.constFind(c.unicode());
        if (it == m_glyphs.constEnd())
        {
            penX += 8.0f * scale;
            continue;
        }

        const Glyph &glyph = it.value();
        if (glyph.hasBitmap)
        {
            const float x0 = penX + glyph.bearingX * scale;
            const float y0 = baselineY + glyph.bearingY * scale;
            const float x1 = x0 + glyph.width * scale;
            const float y1 = y0 + glyph.height * scale;

            const float quad[6][4] = {
                {x0, y0, glyph.u0, glyph.v0},
                {x0, y1, glyph.u0, glyph.v1},
                {x1, y1, glyph.u1, glyph.v1},
                {x0, y0, glyph.u0, glyph.v0},
                {x1, y1, glyph.u1, glyph.v1},
                {x1, y0, glyph.u1, glyph.v0}};

            for (int v = 0; v < 6; ++v)
            {
                for (int k = 0; k < 4; ++k)
                {
                    vertices.push_back(quad[v][k]);
                }
            }
        }

        penX += glyph.advance * scale;
    }

    if (vertices.empty())
    {
        return;
    }

    shader.bind();
    shader.setUniformValue("viewport", QVector2D(static_cast<float>(viewportWidth),
                                                static_cast<float>(viewportHeight)));
    shader.setUniformValue("textColor", color);
    shader.setUniformValue("glyphAtlas", 0);

    gl->glActiveTexture(GL_TEXTURE0);
    gl->glBindTexture(GL_TEXTURE_2D, m_texture);

    gl->glEnable(GL_BLEND);
    gl->glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_vao.bind();
    m_vbo.bind();
    m_vbo.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));
    gl->glDrawArrays(GL_TRIANGLES, 0, static_cast<int>(vertices.size() / 4));
    m_vao.release();

    gl->glBindTexture(GL_TEXTURE_2D, 0);
    shader.release();
}

float TextRenderer::textWidth(const QString &text, float scale) const
{
    float width = 0.0f;
    for (int i = 0; i < text.size(); ++i)
    {
        const auto it = m_glyphs.constFind(text.at(i).unicode());
        width += (it == m_glyphs.constEnd() ? 8.0f : it.value().advance) * scale;
    }
    return width;
}
