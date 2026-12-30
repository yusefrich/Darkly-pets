// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <KDecoration3/DecorationShadow>
#include <QPainter>
#include <algorithm>
#include <cmath>
#include <memory>

namespace Darkly::Pet
{
inline bool hit(const QImage &image, const QRectF &rect, QPointF point)
{
    if (rect.isEmpty() || !rect.contains(point))
        return false;
    const QPointF p = point - rect.topLeft();
    const QPoint pixel(int(p.x() * image.width() / rect.width()), int(p.y() * image.height() / rect.height()));
    return image.valid(pixel) && qAlpha(image.pixel(pixel)) >= 48;
}

inline QRectF frame(QRectF target, qreal t, bool outside)
{
    const qreal flight = std::clamp((t - .12) / .72, 0., 1.);
    const qreal hop = 4 * flight * (1 - flight);
    const qreal squash = std::max(0., 1 - std::abs(t - .10) / .10)
                       + .65 * std::max(0., 1 - std::abs(t - .88) / .12);
    const qreal h = target.height();
    target.setTop(target.top() + .2 * h * squash);
    target.translate(0, -h * hop * (outside ? .42 : .13));
    return target;
}

inline std::shared_ptr<KDecoration3::DecorationShadow> compose(
    const std::shared_ptr<KDecoration3::DecorationShadow> &base, const QImage &image,
    int caption, qreal progress, QRectF &rect)
{
    QImage original = base ? base->shadow() : QImage(3, 3, QImage::Format_ARGB32_Premultiplied);
    if (!base)
        original.fill(Qt::transparent);
    const QRect inner = base ? base->innerShadowRect().toRect() : QRect(1, 1, 1, 1);
    QMarginsF padding = base ? base->padding() : QMarginsF(1, 1, 1, 1);
    const int h = std::clamp(caption + 4, 18, 48);
    const QSizeF extent = QSizeF(image.size()).scaled(2 * h, h, Qt::KeepAspectRatio);
    const int inset = 8;
    const int cut = inner.right() + 1;
    const int dx = std::max(0, qCeil(extent.width() + inset + padding.right() + 2) - (original.width() - cut));
    const int dy = std::max(0, qCeil(1.5 * h + 2 - padding.top()));
    padding.setTop(padding.top() + dy);
    QImage canvas(original.width() + dx, original.height() + dy, QImage::Format_ARGB32_Premultiplied);
    canvas.fill(Qt::transparent);
    QPainter painter(&canvas);
    painter.drawImage(0, dy, original, 0, 0, cut, original.height());
    if (dx)
        painter.drawImage(QRect(cut, dy, dx, original.height()), original, QRect(cut - 1, 0, 1, original.height()));
    painter.drawImage(cut + dx, dy, original, cut, 0, original.width() - cut, original.height());
    rect = frame(QRectF(-inset - extent.width(), -extent.height(), extent.width(), extent.height()), progress, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawImage(rect.translated(canvas.width() - padding.right(), padding.top()), image);
    painter.end();
    auto result = std::make_shared<KDecoration3::DecorationShadow>();
    result->setPadding(padding);
    result->setInnerShadowRect(inner.translated(0, dy));
    result->setShadow(canvas);
    return result;
}
} // namespace Darkly::Pet
