#pragma once

#include <QString>

// 一个示例的展示信息
// 编号规则：<章节号>.<章内序号>，章内序号按右栏列表从上到下从 1 开始
struct ExampleInfo
{
    QString key;     // 右栏示例按钮的 objectName，用作查询键（内部字段）
    QString code;    // 章节编号，如 "5.16"
    QString title;   // 中文标题
    QString english; // 英文名，对齐 LearnOpenGL 原文小节名
    QString note;    // 示例备注：演示什么 / 怎么操作 / 容易踩的坑

    // "5.16 屏幕空间环境光遮蔽"
    QString shortName() const { return QStringLiteral("%1 %2").arg(code, title); }
    // "5.16 屏幕空间环境光遮蔽 SSAO"
    QString fullName() const
    {
        return english.isEmpty() ? shortName() : QStringLiteral("%1 %2").arg(shortName(), english);
    }
};

// 全局示例登记表。所有示例的编号、标题、备注都集中在这里维护，
// 右栏（glDockWidget）只按 objectName 查询，不再各自硬编码文字。
namespace ExampleRegistry
{
// 查找示例信息，未登记返回 nullptr
const ExampleInfo *find(const QString &key);
// 右栏列表示例按钮的文本（编号 + 中文标题），未登记时退回 fallback
QString buttonText(const QString &key, const QString &fallback);
// 按钮提示：完整标题 + 备注首行
QString toolTip(const QString &key, const QString &fallback);
// 由编号前缀推出的章节名，如 "第 5 章 高级光照 Advanced Lighting"
QString chapterTitle(const QString &key);
// 示例备注，未登记时返回通用提示
QString noteText(const QString &key);
} // namespace ExampleRegistry
