// SPDX-License-Identifier: GPL-2.0-or-later
#include "../kdecoration/petgeometry.h"
#include <QCoreApplication>
#include <QDebug>

#define CHECK(test) do { if (!(test)) { qCritical() << #test << __LINE__; return 1; } } while (false)

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    using namespace Darkly::Pet;
    QImage image(argv[1]);
    CHECK(!image.isNull());
    const QRectF bar(100, 5, 48, 24);
    CHECK(frame(bar, .48, false).top() < bar.top());
    CHECK(frame(bar, .48, false).top() >= 0);
    CHECK(frame(bar, .1, false).height() < bar.height());
    CHECK(frame(bar, 1, false) == bar);
    CHECK(!hit(image, bar, bar.topLeft()));
    CHECK(hit(image, bar, bar.center()));
    CHECK(!hit(image, bar, bar.bottomRight()));
    for (int width : {0, 41, 221}) {
        std::shared_ptr<KDecoration3::DecorationShadow> base;
        if (width) {
            base = std::make_shared<KDecoration3::DecorationShadow>();
            QImage original(width, width, QImage::Format_ARGB32_Premultiplied);
            original.fill(Qt::transparent);
            original.setPixelColor(width - 1, width - 1, Qt::red);
            base->setInnerShadowRect(QRect(width / 2, width / 2, 1, 1));
            base->setPadding(QMargins(12, 12, 12, 12));
            base->setShadow(original);
        }
        QRectF rest;
        auto first = compose(base, image, 24, 0, rest);
        CHECK(rest.bottom() == 0 && rest.right() == -8);
        for (int step = 0; step <= 100; ++step) {
            QRectF rect;
            auto result = compose(base, image, 24, step / 100., rect);
            const auto canvas = result->shadow();
            const auto drawn = rect.translated(canvas.width() - result->paddingRight(), result->paddingTop());
            CHECK(drawn.top() >= 0 && drawn.left() > result->innerShadowRect().right());
            CHECK(drawn.bottom() <= result->innerShadowRect().top());
            CHECK(canvas.pixelColor(drawn.center().toPoint()).alpha() > 0);
            if (width)
                CHECK(canvas.pixelColor(canvas.width() - 1, canvas.height() - 1) == Qt::red);
            if (step == 48)
                CHECK(rect.bottom() < -10);
            if (step == 100)
                CHECK(canvas == first->shadow());
        }
    }
}
